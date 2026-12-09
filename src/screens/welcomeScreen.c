#include "../game.h"

void update_welcomescreen(void)
{
    // Press any key to continue
    if (GetKeyPressed() != 0)
    {
        screen = screen_menu;
    }
}

void draw_welcomescreen(void)
{
    const char *title = "UNPREDICTABALL";
    const char *tagline = "Expect the Unexpected!";
    const char *message = "Ready for an unpredictable match?";
    const char *prompt = "PRESS ANY KEY TO CONTINUE";

    ClearBackground(RAYWHITE);

    int screen_width = GetScreenWidth();
    int screen_height = GetScreenHeight();

    // Main title
    int title_size = 80;

    DrawText(title, screen_width / 2 - MeasureText(title, title_size) / 2, screen_height * 0.30f, title_size, BLACK);

    // Tagline
    int tagline_size = 23;

    DrawText(tagline, screen_width / 2 - MeasureText(tagline, tagline_size) / 2, screen_height * 0.45f, tagline_size, BLACK);

    // Introductory message
    int messageSize = 20;

    DrawText(message, screen_width / 2 - MeasureText(message, messageSize) / 2, screen_height * 0.65f, messageSize, DARKGRAY);

    // Continue prompt
    int promptSize = 18;

    DrawText(prompt, screen_width / 2 - MeasureText(prompt, promptSize) / 2, screen_height * 0.70f, promptSize, BLACK);
}