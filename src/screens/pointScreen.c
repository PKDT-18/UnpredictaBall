#include "../game.h"

void update_point_screen()
{
    if (--pause_frames <= 0)
    {
        screen = screen_game;
    }
}

void draw_point_screen()
{

}