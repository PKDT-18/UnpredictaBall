#ifndef UNPREDICTABALL_TYPES_H
#define UNPREDICTABALL_TYPES_H

#include "stdbool.h"
#include "raylib.h"

typedef struct PLAYER {
    Vector2 position;
    unsigned short score;
    bool colliding;
} PLAYER;

typedef enum SCREEN {
    screen_welcome,
    screen_menu,
    screen_how_to_play,
    screen_game,
    screen_pause,
    screen_point,
    screen_game_over,
    screen_about
} SCREEN;

typedef enum MODE {
    mode_2players
} MODE;

#endif