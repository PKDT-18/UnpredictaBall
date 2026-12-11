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
Purpose: Draws the background of a screen.
Parameters: None.
Returns: None.
*/
void draw_background(void)
{
    ClearBackground((Color){25, 25, 35, 255});
}

/*
Purpose: Draws a horizontal divider across the screen.
Parameters:
    y - Vertical position of the divider.
Returns: None.
*/
void draw_divider(int y)
{
    DrawLine(50, y, GetScreenWidth() - 50, y, LIGHTGRAY);
}

/*
Purpose: Draws text horizontally centered on the screen.
Parameters:
    text - Text to display.
    y - Vertical position of the text.
    size - Font size.
Returns: None.
*/
void draw_centered_text(const char *text, int y, int size)
{
    DrawText(text, text_center_x(text, size), y, size, RAYWHITE);
}

/*
Purpose: Draws a button and checks whether it has been clicked.
Parameters:
    text - Label displayed inside the button.
    button - Rectangle defining the button's position and dimensions.
Returns: True if the button is clicked; otherwise false.
*/
bool draw_button(const char *text, Rectangle button)
{
    Vector2 mouse = GetMousePosition();

    bool hovered = CheckCollisionPointRec(mouse, button);

    DrawRectangleRec(button, hovered ? DARKGRAY : GRAY);
    DrawRectangleLinesEx(button, 2, RAYWHITE);

    int text_width = MeasureText(text, 20);

    DrawText(
        text,
        button.x + button.width / 2 - text_width / 2,
        button.y + button.height / 2 - 10,
        20,
        RAYWHITE
    );

    return hovered && IsMouseButtonPressed(MOUSE_BUTTON_LEFT);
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