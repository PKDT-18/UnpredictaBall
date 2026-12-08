#ifndef UNPREDICTABALL_GAME_H
#define UNPREDICTABALL_GAME_H

#include "stdbool.h"
#include "math.h"
#include "stdio.h"

#include "config.h"
#include "types.h"
#include "utils.h"
#include "screens/welcomeScreen.h"

#include "powerup.h"

//--------------------------------------------------
// Shared variables
//--------------------------------------------------
extern SCREEN screen;
extern MODE mode;
extern int framesCounter;

extern bool showDebug;
extern int pauseFrames;

// players
extern Player p1, p2;

// ball
extern Vector2 ballPosition, ballDirection;
extern float ball_speed;

// sounds
extern Sound playerBeep, wallBeep;

//powerup system
extern PowerupSystem powerupSystem;
extern PowerupPlayer powerupPlayers[2];
extern PowerupBall powerupBall;
extern PowerupOrb powerupOrb;

//--------------------------------------------------
// Game functions
//--------------------------------------------------
void init_game();
void update_frame();
void draw_frame();
void unload_game();
void reset_match(void);

//--------------------------------------------------
// Update & Draw functions
//--------------------------------------------------

void update_welcomescreen(void);
void draw_welcomescreen(void);

void update_how_to_play_screen(void);
void draw_how_to_playScreen(void);

void update_menuscreen();
void draw_menuscreen();

void update_gamescreen();
void draw_gamescreen();

void update_pausescreen();
void draw_pausescreen();

void updatepoint_screen();
void drawpoint_screen();

void updategame_overscreen(void);
void drawgame_overscreen(void);

#endif //UNPREDICTABALL_GAME_H