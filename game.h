#ifndef GAME_H
#define GAME_H

#include "raylib.h"
#include <stdbool.h>

#define screen_width 1130
#define screen_height 650
#define win_score 3

// Game screens
typedef enum {
    main_menu,
    how_to_play,
    playing,
    game_over
} GAME_SCREEN;

// Shared variables
extern GAME_SCREEN current_screen;

extern int player1_score;
extern int player2_score;
extern int winner;

extern bool exit_game;

// Scoring functions
void reset_game(void);
void award_point(int player);
void draw_score(void);

// SCREEN functions
void draw_how_to_play(void);
void draw_game_over(void);

// Shared design functions
void draw_background(void);
void draw_divider(int y);

void draw_centered_text(
    const char *text, int y, int size);

bool draw_button(
    const char *text, Rectangle button);

#endif