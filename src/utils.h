#ifndef UNPREDICTABALL_UTILS_H
#define UNPREDICTABALL_UTILS_H

#include "math.h"

#include "raylib.h"

#include "config.h"
#include "types.h"

extern float ball_speed;

/**
 * Computes the screen center in X for text with fontsize.
 *
 * @param text Text to center
 * @param fontsize Size of the font
 * @return The X coordinate to center the text
 */
int text_center_x(const char *text, int fontsize);

/**
 * Computes the screen center in Y for fontsize.
 *
 * @param fontsize Size of the font
 * @return The Y coordinate to center the text
 */
int text_center_y(int fontsize);

/**
 * Initialize the ball direction with the given angle in radians.
 *
 * @param speed current ball direction
 * @param angle Angle to init the ball direction
 */
void init_ball_direction(Vector2 *dir, float angle);

/**
 * Center the player on Y axis.
 *
 * @param player Player to center
 */
void center_player_y(Player *player);

#endif //UNPREDICTABALL_UTILS_H