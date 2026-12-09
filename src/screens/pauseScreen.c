#include "../game.h"

/*
Purpose: Handles user interactions with the pause menu, allowing the
    player to resume, restart, return to the main menu, or exit.
Parameters: None.
Return value: None.
*/
void update_pause_screen()
{
    if ( IsKeyPressed(KEY_ESCAPE) ||
        IsGamepadButtonPressed(0, GAMEPAD_BUTTON_MIDDLE_RIGHT) ||
        (mode == mode_2players && IsGamepadButtonPressed(1, GAMEPAD_BUTTON_MIDDLE_RIGHT)))
    {
        screen = screen_game;
    }

    const char *options[] =
    {
        "Resume",
        "Restart",
        "Main Menu",
        "Exit"
    };

    int font_size = (int)(GetScreenHeight() * 0.045f);

    if (font_size < 24) font_size = 24;
    if (font_size > 42) font_size = 42;

    int spacing = (int)(font_size * 1.8f);
    int start_y = GetScreenHeight() / 2 - 50;

    Vector2 mouse = GetMousePosition();

    for (int i = 0; i < 4; i++)
    {
        int text_width = MeasureText(options[i], font_size);
        int x = (GetScreenWidth() - text_width) / 2;
        int y = start_y + (i * spacing);

        Rectangle button = 
        {
            x - 15,
            y - 5,
            text_width + 30,
            font_size + 10
        };

        if (CheckCollisionPointRec(mouse, button) &&
            IsMouseButtonPressed(MOUSE_BUTTON_LEFT))
        {
            if (i == 0)
            {
                screen = screen_game;
            }
            else if (i == 1)
            {
                reset_match();
            }
            else if (i == 2)
            {
                screen = screen_menu;
            }
            else if (i == 3)
            {
                CloseWindow();
            }
        }
    }
}

/*
Purpose: Draws the pause menu, including its title and interactive
    options, with visual feedback when the mouse hovers over an option.
Parameters: None.
Return value: None.
*/
void draw_pause_screen()
{
    const char *options[] = 
    {
        "Resume",
        "Restart",
        "Main Menu",
        "Exit"
    };

    int screen_width = GetScreenWidth();
    int screen_height = GetScreenHeight();

    int font_size = (int)(screen_height * 0.045f);

    if (font_size < 24) font_size = 24;
    if (font_size > 42) font_size = 42;

    int title_size = (int)(screen_height * 0.075f);

    if (title_size < 40) title_size = 40;
    if (title_size > 65) title_size = 65;

    int spacing = (int)(font_size * 1.8f);
    int start_y = screen_height / 2 - 50;

    DrawText("Pause", (screen_width - MeasureText("Pause", title_size)) / 2, start_y - title_size - 35, title_size, WHITE);

    Vector2 mouse = GetMousePosition();

    for (int i = 0; i < 4; i++)
    {
        int text_width = MeasureText(options[i], font_size);
        int x = (screen_width - text_width) / 2;
        int y = start_y + (i * spacing);

        Rectangle button = 
        {
            x - 15,
            y - 5,
            text_width + 30,
            font_size + 10
        };

        Color color = CheckCollisionPointRec(mouse, button)
            ? GRAY
            : WHITE;

        DrawText(options[i], x, y, font_size, color);
    }
}