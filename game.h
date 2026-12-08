#ifndef GAME_H
#define GAME_H

#include "raylib.h"
#include <stdbool.h>

#define SCREEN_WIDTH 1130
#define SCREEN_HEIGHT 650
#define WIN_SCORE 3

// Game screens
typedef enum {
    MAIN_MENU,
    HOW_TO_PLAY,
    PLAYING,
    GAME_OVER
} GameScreen;

// Shared variables
extern GameScreen currentScreen;

extern int player1Score;
extern int player2Score;
extern int winner;

extern bool exitGame;

// Scoring functions
void ResetGame(void);
void AwardPoint(int player);
void DrawScore(void);

// Screen functions
void DrawHowToPlay(void);
void DrawGameOver(void);

// Shared design functions
void DrawBackground(void);
void DrawDivider(int y);

void DrawCenteredText(
    const char *text, int y, int size);

bool DrawButton(
    const char *text, Rectangle button);

#endif
