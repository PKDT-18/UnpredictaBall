#include "../game.h"

void update_welcome_screen(void)
{
    // Press any key to continue
    if (GetKeyPressed() != 0)
    {
        screen = screen_menu;
    }
}

void draw_welcome_screen(void)
{
    const char *title = "UNPREDICTABALL";
    const char *tagline = "Expect the Unexpected!";
    const char *message = "Ready for an unpredictable match?";
    const char *prompt = "PRESS ANY KEY TO CONTINUE";

    ClearBackground(RAYWHITE);

    int screen_width = GetScreenWidth();
    int screen_height = GetScreenHeight();

    // Main title
    int title_size = 70;

    DrawText(title, screen_width / 2 - MeasureText(title, title_size) / 2, screen_height * 0.30f, title_size, BLACK);

    // Tagline
    int tagline_size = 25;

    DrawText(tagline, screen_width / 2 - MeasureText(tagline, tagline_size) / 2, screen_height * 0.45f, tagline_size, BLACK);

    // Introductory message
    int message_size = 20;

    DrawText(message, screen_width / 2 - MeasureText(message, message_size) / 2, screen_height * 0.65f, message_size, BLACK);

    // Continue prompt
    int prompt_size = 20;

    Color prompt_color = ((int)(GetTime() * 2) % 2 == 0)
        ? BLACK
        : GRAY;

    DrawText(prompt,
        screen_width / 2 - MeasureText(prompt, prompt_size) / 2,
        screen_height * 0.70f,
        prompt_size,
        prompt_color);
}