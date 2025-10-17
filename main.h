#ifndef PONG_HPP
#define PONG_HPP

#include <SDL2/SDL.h>
#include <SDL2/SDL_ttf.h>
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <math.h>
#include <time.h>

typedef enum {
    INITIALIZE_WINDOW_OK = 0,
    INITIALIZE_WINDOW_ERORR = 1,
} InitializeWindowResult;

typedef enum {
    PONG_AI_OK,
    PONG_AI_OFF_LEFT,
    PONG_AI_OFF_RIGHT,
} PongAI_Mode;

typedef struct {
    double x;
    double y;
    double width;
    double height;
    double speedX;
    double speedY;
} Ball;

typedef struct {
    double x;
    double y;
    double width;
    double height;
} Paddle;

typedef struct {
    bool isGameRunning;
    int lastFrameTime;

    SDL_Window* window;
    SDL_Renderer* renderer;
    
    SDL_Texture* leftScoreText;
    SDL_Texture* rightScoreText;
    TTF_Font* font;
    
    Ball ball;
    Paddle leftPaddle;
    Paddle rightPaddle;

    int leftScore;
    int rightScore;

    double ballSpeeds[8];
} GameState;

static void report_error(const char* message);
static InitializeWindowResult initialize_window();
static void destroy_window();
static void process_input();
static void setup();
static void update();
static void update_text();
static void render();
static PongAI_Mode random_ai_mode();

double random_double(double inf, double sup) { return ((rand() % 100) * 0.01) * (sup - inf) + inf;}
double max_d(double x, double y) { return x > y ? x : y;}
double min_d(double x, double y) { return x < y ? x : y;}
int max_i(int x, int y) { return x > y ? x : y;}
int min_i(int x, int y) { return x < y ? x : y;}

#endif