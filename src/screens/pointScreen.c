#include "../game.h"

void updatepoint_screen()
{
    if (--pauseFrames <= 0) {
        screen = SCREEN_GAME;
    }
}

void drawpoint_screen()
{

}