#include "../game.h"

void updatepoint_screen()
{
    if (--pause_frames <= 0)
    {
        screen = screen_game;
    }
}

void drawpoint_screen()
{

}