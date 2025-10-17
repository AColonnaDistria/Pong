#include "main.h"

#include <SDL2/SDL.h>
#include <SDL2/SDL_ttf.h>
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <math.h>
#include <time.h>

#define WINDOW_WIDTH  800
#define WINDOW_HEIGHT 800

#define LEFT_AI true
#define RIGHT_AI false

#define FPS 30
#define FRAME_TARGET_TIME (1000 / FPS)

static GameState gameState = {
    .isGameRunning = false,
    .window = NULL,
    .renderer = NULL
};

static void report_error(const char* message) {
    fprintf(stderr, "%s", message);
}

static InitializeWindowResult initialize_window() {
    if (SDL_Init(SDL_INIT_EVERYTHING) != 0) {
        report_error(SDL_GetError());
        return INITIALIZE_WINDOW_ERORR;
    }

    if (TTF_Init() != 0) {
        report_error(TTF_GetError());
        return INITIALIZE_WINDOW_ERORR;
    }

    gameState.window = SDL_CreateWindow(
        "",
        SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED,
        WINDOW_WIDTH, WINDOW_HEIGHT,
        SDL_WINDOW_SHOWN
    );

    if (gameState.window == NULL) {
        report_error(SDL_GetError());
        return INITIALIZE_WINDOW_ERORR;
    }

    gameState.renderer = SDL_CreateRenderer(gameState.window, -1, 0);
    if (gameState.renderer == NULL) {
        report_error(SDL_GetError());
        return INITIALIZE_WINDOW_ERORR;
    }
    char path[256];
    realpath("./digital7.ttf", path);
    printf("%s\n", path);
    gameState.font = TTF_OpenFont(path, 150);

    if (gameState.font == NULL) {
        report_error(TTF_GetError());
        return INITIALIZE_WINDOW_ERORR;
    }

    return INITIALIZE_WINDOW_OK;
}

static void destroy_window() {
    SDL_DestroyRenderer(gameState.renderer);
    SDL_DestroyWindow(gameState.window);
    SDL_Quit();
}

PongAI_Mode aiLeftMode = PONG_AI_OK;
PongAI_Mode aiRightMode = PONG_AI_OK;
static PongAI_Mode random_ai_mode() {
    if (rand() % 4 == 0) {
        if (rand() % 2 == 0)
            return PONG_AI_OFF_LEFT;
        return PONG_AI_OFF_RIGHT;
    }
    return PONG_AI_OK;
}
static void pong_ai_left(double deltaTime) {
    // controls right paddle
    // choose either UP, DOWN or STAY
    
    if (gameState.ball.speedX < 0) { // goes towards ai 
        double time = ((gameState.leftPaddle.x + gameState.ball.width + random_double(-100.0, 100.0)) - gameState.ball.x) / gameState.ball.speedX;
        double intersection_y = (gameState.ball.y + time * gameState.ball.speedY)
                              + ((aiLeftMode == PONG_AI_OFF_LEFT) ? (gameState.rightPaddle.height / 2.0) + 24.0 : 0.0)
                              + ((aiLeftMode == PONG_AI_OFF_RIGHT) ? -(gameState.rightPaddle.height / 2.0) - 24.0 : 0.0);

        if (intersection_y < gameState.leftPaddle.y + gameState.leftPaddle.height / 2 + 15.0) {
            if (gameState.leftPaddle.y >= 500.0 * deltaTime) // UP
                gameState.leftPaddle.y -= 500.0 * deltaTime;
        }
        else if (intersection_y > gameState.leftPaddle.y + gameState.leftPaddle.height / 2 - 15.0) {
            if (gameState.leftPaddle.y <= WINDOW_HEIGHT - gameState.leftPaddle.height - 500.0 * deltaTime) // DOWN
                gameState.leftPaddle.y += 500.0 * deltaTime;
        }
    }
    else { // then it goes towards center
        if (WINDOW_HEIGHT - gameState.ball.y < gameState.leftPaddle.y) {
            if (gameState.leftPaddle.y >= 500.0 * deltaTime) // UP
                gameState.leftPaddle.y -= 500.0 * deltaTime;
        }
        else if (WINDOW_HEIGHT - gameState.ball.y > gameState.leftPaddle.y + gameState.leftPaddle.height) {
            if (gameState.leftPaddle.y <= WINDOW_HEIGHT - gameState.leftPaddle.height - 500.0 * deltaTime) // DOWN
                gameState.leftPaddle.y += 500.0 * deltaTime;
        }
    }
}

static void pong_ai_right(double deltaTime) {
    // controls right paddle
    // choose either UP, DOWN or STAY

    if (gameState.ball.speedX >= 0) { // goes towards ai 
        double time = ((gameState.rightPaddle.x - gameState.ball.width) - gameState.ball.x) / gameState.ball.speedX;
        double intersection_y = (gameState.ball.y + time * gameState.ball.speedY)
                              + ((aiRightMode == PONG_AI_OFF_LEFT) ? (gameState.rightPaddle.height / 2.0) + 24.0 : 0.0)
                              + ((aiRightMode == PONG_AI_OFF_RIGHT) ? -(gameState.rightPaddle.height / 2.0) - 24.0 : 0.0);
        printf("%lf\n", intersection_y);
        
        if (intersection_y < gameState.rightPaddle.y + gameState.rightPaddle.height / 2 + 15.0) {
            if (gameState.rightPaddle.y >= 500.0 * deltaTime) // UP
                gameState.rightPaddle.y -= 500.0 * deltaTime;
        }
        if (intersection_y > gameState.rightPaddle.y + gameState.rightPaddle.height / 2 - 15.0) {
            if (gameState.rightPaddle.y <= WINDOW_HEIGHT - gameState.rightPaddle.height - 500.0 * deltaTime) // DOWN
                gameState.rightPaddle.y += 500.0 * deltaTime;
        }
    }
    else { // then it goes towards inverse of ball
        if (WINDOW_HEIGHT - gameState.ball.y < gameState.rightPaddle.y) {
            if (gameState.rightPaddle.y >= 500.0 * deltaTime) // UP
                gameState.rightPaddle.y -= 500.0 * deltaTime;
        }
        if (WINDOW_HEIGHT - gameState.ball.y > gameState.rightPaddle.y + gameState.rightPaddle.height) {
            if (gameState.rightPaddle.y <= WINDOW_HEIGHT - gameState.rightPaddle.height - 500.0 * deltaTime) // DOWN
                gameState.rightPaddle.y += 500.0 * deltaTime;
        }
    }
}

static void setup() {
    double speed_parameter = 1.0;
    // Ball init
    gameState.ball.x = 25.0;
    gameState.ball.y = 50.0;

    gameState.ball.width = 15.0;
    gameState.ball.height = 15.0;
    gameState.ball.speedX = speed_parameter * 150.0;
    gameState.ball.speedY = speed_parameter * 200.0;

    // Left Paddle init
    gameState.leftPaddle.width = 15.0;
    gameState.leftPaddle.height = 150.0;

    gameState.leftPaddle.x = 15.0;
    gameState.leftPaddle.y = (double)WINDOW_HEIGHT / 2.0 - gameState.leftPaddle.height / 2.0;

    // Right Paddle init
    gameState.rightPaddle.width = 15.0;
    gameState.rightPaddle.height = 150.0;

    gameState.rightPaddle.x = (double)WINDOW_WIDTH - gameState.rightPaddle.width - 15.0;
    gameState.rightPaddle.y = (double)WINDOW_HEIGHT / 2.0 - gameState.rightPaddle.height / 2.0;

    gameState.leftScore = 0;
    gameState.rightScore = 0;

    gameState.ballSpeeds[0] = speed_parameter * 1.0;
    gameState.ballSpeeds[1] = speed_parameter * 1.1;
    gameState.ballSpeeds[2] = speed_parameter * 1.2;
    gameState.ballSpeeds[3] = speed_parameter * 1.33;
    gameState.ballSpeeds[4] = speed_parameter * 1.4;
    gameState.ballSpeeds[5] = speed_parameter * 1.6;
    gameState.ballSpeeds[6] = speed_parameter * 1.8;
    gameState.ballSpeeds[7] = speed_parameter * 2.0;

    update_text();
}

static void process_input() {
    SDL_Event event;
    SDL_PollEvent(&event);

    switch (event.type) {
        case SDL_QUIT:
            gameState.isGameRunning = false;
            break;
        case SDL_KEYDOWN:
            if (event.key.keysym.sym == SDLK_ESCAPE)
                gameState.isGameRunning = false;
            else if (event.key.keysym.sym == SDLK_z) {
                if (gameState.leftPaddle.y >= 10.0)
                    gameState.leftPaddle.y -= 10.0;
            }
            else if (event.key.keysym.sym == SDLK_s) {
                if (gameState.leftPaddle.y <= WINDOW_HEIGHT - gameState.leftPaddle.height - 10.0)
                    gameState.leftPaddle.y += 10.0;
            }
            else if (event.key.keysym.sym == SDLK_UP) {
                if (gameState.rightPaddle.y >= 10.0)
                    gameState.rightPaddle.y -= 10.0;
            }
            else if (event.key.keysym.sym == SDLK_DOWN) {
                if (gameState.rightPaddle.y <= WINDOW_HEIGHT - gameState.rightPaddle.height - 10.0)
                    gameState.rightPaddle.y += 10.0;
            }

            break;
    }
}

static void update() {
    //while (!SDL_TICKS_PASSED(SDL_GetTicks(), lastFrameTime + FRAME_TARGET_TIME));
    //int timeToWait = FRAME_TARGET_TIME - (SDL_GetTicks() - gameState.lastFrameTime);
    //if (timeToWait > 0 && timeToWait <= FRAME_TARGET_TIME)
    //    SDL_Delay(FRAME_TARGET_TIME);

    double deltaTime = (SDL_GetTicks() - gameState.lastFrameTime) / 1000.0;
    gameState.lastFrameTime = SDL_GetTicks();

    gameState.ball.x += deltaTime * gameState.ball.speedX;
    gameState.ball.y += deltaTime * gameState.ball.speedY;

    // bump walls

    if (gameState.ball.x >= WINDOW_WIDTH - gameState.ball.width) {
        //gameState.ball.x = WINDOW_WIDTH - gameState.ball.width;
        //gameState.ball.speedX = -gameState.ball.speedX;

        // LEFT WINS, RIGHT LOSES
        ++gameState.leftScore;
        // Ball init
        gameState.ball.x = WINDOW_WIDTH - 50.0;
        gameState.ball.y = rand() % WINDOW_HEIGHT;
        
        gameState.ball.speedX = -150.0 * gameState.ballSpeeds[min_i(gameState.leftScore + gameState.rightScore, 7)]; // pow(max(gameState.leftScore + gameState.rightScore + 1.0, 7.0), 0.33);
        gameState.ball.speedY = 200.0 * gameState.ballSpeeds[min_i(gameState.leftScore + gameState.rightScore, 7)];

        update_text();
    }
    if (gameState.ball.x <= 0) {
        //gameState.ball.x = 0;
        //gameState.ball.speedX = -gameState.ball.speedX;

        // LEFT LOSES, RIGHT WIN
        ++gameState.rightScore;
        // Ball init
        gameState.ball.x = 25.0;
        gameState.ball.y = rand() % WINDOW_HEIGHT;

        gameState.ball.speedX = 150.0 * gameState.ballSpeeds[min_i(gameState.leftScore + gameState.rightScore, 7)];
        gameState.ball.speedY = 200.0 * gameState.ballSpeeds[min_i(gameState.leftScore + gameState.rightScore, 7)];

        update_text();
    }

    if (gameState.ball.y >= WINDOW_HEIGHT - gameState.ball.height) {
        gameState.ball.y = WINDOW_HEIGHT - gameState.ball.height;
        gameState.ball.speedY = -gameState.ball.speedY;
    }
    if (gameState.ball.y <= 0) {
        gameState.ball.y = 0;
        gameState.ball.speedY = -gameState.ball.speedY;
    }

    // bump left paddle
    if (gameState.ball.x <= gameState.leftPaddle.x + gameState.ball.width
    &&  gameState.ball.y >= gameState.leftPaddle.y
    &&  gameState.ball.y <= gameState.leftPaddle.y + gameState.leftPaddle.height) {
        gameState.ball.x = gameState.leftPaddle.x + gameState.ball.width;
        gameState.ball.speedX = -gameState.ball.speedX;
        aiLeftMode = random_ai_mode();
    }
    else if (LEFT_AI) {
        pong_ai_left(deltaTime);
    }

    // bump right paddle
    if (gameState.ball.x >= gameState.rightPaddle.x - gameState.ball.width
    &&  gameState.ball.y >= gameState.rightPaddle.y
    &&  gameState.ball.y <= gameState.rightPaddle.y + gameState.rightPaddle.height) {
        gameState.ball.x = gameState.rightPaddle.x - gameState.ball.width;
        gameState.ball.speedX = -gameState.ball.speedX;
        aiRightMode = random_ai_mode();
    }
    else if (RIGHT_AI) {
        pong_ai_right(deltaTime);
    }
}

static void update_text() {
    SDL_Color colorWhite = {255, 255, 255};
    SDL_Texture* textLeftTextureOld = gameState.leftScoreText;
    SDL_Texture* textRightTextureOld = gameState.rightScoreText;

    char left_s[256];
    char right_s[256];
    snprintf(left_s, 256, "%d", gameState.leftScore);
    snprintf(right_s, 256, "%d", gameState.rightScore);

    SDL_Surface* textLeftSurface = TTF_RenderText_Solid(gameState.font, left_s, colorWhite); 
    gameState.leftScoreText = SDL_CreateTextureFromSurface(gameState.renderer, textLeftSurface);

    SDL_Surface* textRightSurface = TTF_RenderText_Solid(gameState.font, right_s, colorWhite); 
    gameState.rightScoreText = SDL_CreateTextureFromSurface(gameState.renderer, textRightSurface);
    
    SDL_FreeSurface(textLeftSurface);
    SDL_FreeSurface(textRightSurface);

    SDL_DestroyTexture(textLeftTextureOld);
    SDL_DestroyTexture(textRightTextureOld);
}

static void render() {
    SDL_SetRenderDrawColor(gameState.renderer, 0, 0, 0, 255);
    SDL_RenderClear(gameState.renderer);

    SDL_Rect ballRect = {
        .x = (int) gameState.ball.x,
        .y = (int) gameState.ball.y,
        .w = (int) gameState.ball.width,
        .h = (int) gameState.ball.height
    };

    SDL_Rect leftPaddleRect = {
        .x = (int) gameState.leftPaddle.x,
        .y = (int) gameState.leftPaddle.y,
        .w = (int) gameState.leftPaddle.width,
        .h = (int) gameState.leftPaddle.height
    };

    SDL_Rect rightPaddleRect = {
        .x = (int) gameState.rightPaddle.x,
        .y = (int) gameState.rightPaddle.y,
        .w = (int) gameState.rightPaddle.width,
        .h = (int) gameState.rightPaddle.height
    };

    SDL_Rect leftScoreRect = {
        .x = WINDOW_WIDTH / 4 - 50,
        .y = 15,
        .w = 100,
        .h = 150
    };

    SDL_Rect rightScoreRect = {
        .x = WINDOW_WIDTH - WINDOW_WIDTH / 4 - 50,
        .y = 15,
        .w = 100,
        .h = 150
    };

    SDL_SetRenderDrawColor(gameState.renderer, 255, 255, 255, 255);
    SDL_RenderFillRect(gameState.renderer, &ballRect);
    SDL_RenderFillRect(gameState.renderer, &leftPaddleRect);
    SDL_RenderFillRect(gameState.renderer, &rightPaddleRect);

    SDL_RenderCopy(gameState.renderer, gameState.leftScoreText, NULL, &leftScoreRect);
    SDL_RenderCopy(gameState.renderer, gameState.rightScoreText, NULL, &rightScoreRect);

    for (int y = 0; y < WINDOW_HEIGHT; y += 60) {
        SDL_Rect dashRect = {
            .x = WINDOW_WIDTH / 2 - 7,
            .y = y,
            .w = 7,
            .h = 30
        };
        SDL_RenderFillRect(gameState.renderer, &dashRect);
    }

    SDL_RenderPresent(gameState.renderer);
}

int main(int argc, char** argv) {
    srand(time(NULL));

    gameState.isGameRunning = (initialize_window() == INITIALIZE_WINDOW_OK);

    setup();
    while (gameState.isGameRunning) {
        process_input();
        update();
        render();
    }

    destroy_window();
    return 0;
}