#ifndef UNPREDICTABALL_TYPES_H
#define UNPREDICTABALL_TYPES_H

#include "stdbool.h"
#include "raylib.h"

typedef struct Player {
    Vector2 position;
    unsigned short score;
    bool colliding;
} Player;

typedef enum SCREEN {
    SCREEN_WELCOME,
    SCREEN_MENU,
    SCREEN_how_to_play,
    SCREEN_GAME,
    SCREEN_PAUSE,
    SCREEN_POINT,
    SCREEN_game_over
} SCREEN;

typedef enum MODE {
    MODE_2PLAYERS
} MODE;

#endif