#include "../game.h"

/*
Purpose: Updates the point screen countdown and returns to the
    gameplay screen when the pause period has ended.
Parameters: None.
Return value: None.
*/
void update_point_screen()
{
    if (--pause_frames <= 0)
    {
        screen = screen_game;
    }
}

/*
Purpose: Draws the point screen.
Parameters: None.
Return value: None.
*/
void draw_point_screen()
{

}