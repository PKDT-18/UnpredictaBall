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
extern int frames_counter;

extern bool show_debug;
extern int pause_frames;

// Players
extern PLAYER p1, p2;

// Ball
extern Vector2 ball_position, ball_direction;
extern float ball_speed;

// Sounds
extern Sound player_beep, wall_beep;

// Powerup System
extern POWERUP_SYSTEM powerup_system;
extern POWERUP_PLAYER powerup_players[2];
extern POWERUP_BALL powerup_ball;
extern POWERUP_ORB powerup_orb;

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

void update_welcome_screen(void);
void draw_welcome_screen(void);

void update_how_to_play_screen(void);
void draw_how_to_play_screen(void);

void update_menu_screen();
void draw_menu_screen();

void update_game_screen();
void draw_game_screen();

void update_pause_screen();
void draw_pause_screen();

void update_point_screen();
void draw_point_screen();

void update_game_over_screen(void);
void draw_game_over_screen(void);

void update_about_screen(void);
void draw_about_screen(void);

// About screen drawing helpers
void draw_background(void);
void draw_divider(int y);
void draw_centered_text(const char *text, int y, int size);
bool draw_button(const char *text, Rectangle button);

#endif