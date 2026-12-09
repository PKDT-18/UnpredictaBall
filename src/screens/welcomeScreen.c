#include "../game.h"

/*
Purpose: Handles input on the welcome screen and proceeds to the
    main menu when the player presses any key.
Parameters: None.
Return value: None.
*/
void update_welcome_screen(void)
{
    // Press any key to continue
    if (GetKeyPressed() != 0)
    {
        screen = screen_menu;
    }
}

/*
Purpose: Draws the welcome screen, including the game title, tagline,
    introductory message, decorative borders, and blinking prompt.
Parameters: None.
Return value: None.
*/
void draw_welcome_screen(void)
{
    const char *title = "UNPREDICTABALL";
    const char *tagline = "Expect the Unexpected!";
    const char *message = "Ready for an unpredictable match?";
    const char *prompt = "PRESS ANY KEY TO CONTINUE";

    ClearBackground(RAYWHITE);

    int screen_width = GetScreenWidth();
    int screen_height = GetScreenHeight();

    // Text sizes
    int title_size = 70;
    int tagline_size = 25;

    // Adjust font sizes according to window width
    while (MeasureText(title, title_size) > screen_width * 0.90f
           && title_size > 15)
    {
        title_size--;
    }

    while (MeasureText(tagline, tagline_size) > screen_width * 0.90f
           && tagline_size > 10)
    {
        tagline_size--;
    }

    // Calculate title and tagline positions
    int title_y = screen_height * 0.30f;
    int tagline_y = title_y + title_size + 20;

    // Calculate border dimensions
    float border_x = screen_width * 0.05f;
    float border_width = screen_width * 0.90f;
    float border_y = title_y - 20;
    float border_height = (tagline_y + tagline_size + 20) - border_y;

    // Outer border
    DrawRectangleLinesEx(
        (Rectangle){border_x, border_y, border_width, border_height},
        2, BLACK
    );

    // Inner border
    DrawRectangleLinesEx(
        (Rectangle){border_x + 7, border_y + 7,
                    border_width - 14, border_height - 14},
        1, DARKGRAY
    );

    // Main title
    DrawText(title,
        screen_width / 2 - MeasureText(title, title_size) / 2,
        title_y, title_size, BLACK);

    // Tagline
    DrawText(tagline,
        screen_width / 2 - MeasureText(tagline, tagline_size) / 2,
        tagline_y, tagline_size, BLACK);

    // Introductory message
    int message_size = 20;

    DrawText(message,
        screen_width / 2 - MeasureText(message, message_size) / 2,
        screen_height * 0.65f, message_size, BLACK);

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