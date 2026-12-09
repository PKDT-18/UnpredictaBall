#include "../game.h"

void updatepoint_screen()
{
    if (--pauseFrames <= 0) {
        screen = screen_game;
    }
}

void drawpoint_screen()
{

}