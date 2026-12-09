#include "utils.h"

/*
Purpose: Calculates the horizontal position needed to center text on the screen.
Parameters:
    text - String to be centered.
    font_size - Font size used to measure the text.
Returns: The x-coordinate where the text should begin.
 */
int text_center_x(const char *text, int font_size)
{
    return GetScreenWidth()/2 - MeasureText(text, font_size)/2;
}

/*
Purpose: Calculates the vertical position needed to center text on the screen.
Parameters:
    font_size - Font size of the text.
Returns: The y-coordinate where the text should begin.
 */
int text_center_y(int font_size)
{
    return GetScreenHeight()/2 - font_size/2;
}

/*
Purpose: Sets the ball's movement direction based on a given angle.
Parameters:
    speed - Pointer to the ball's velocity vector.
    angle - Angle, in radians, used to calculate the velocity direction.
Returns: None.
 */
void init_ball_direction(Vector2 *speed, float angle)
{
    speed->x = cosf(angle)*ball_speed;
    speed->y = sinf(angle)*ball_speed;
}

/*
Purpose: Vertically centers a player on the screen.
Parameters:
    player - Pointer to the player whose vertical position will be updated.
Returns: None.
 */
void center_player_y(PLAYER *player)
{
    player->position.y = GetScreenHeight()/2 - player_size.y/2;
}