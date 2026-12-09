
#include "../game.h"

void update_pausescreen()
{
    if (
        IsKeyPressed(KEY_ESCAPE) ||
        IsGamepadButtonPressed(0, GAMEPAD_BUTTON_MIDDLE_RIGHT) ||
        (mode == mode_2players &&
         IsGamepadButtonPressed(1, GAMEPAD_BUTTON_MIDDLE_RIGHT))
    )
    {
        screen = screen_game;
    }

    const char *options[] = {
        "Resume",
        "Restart",
        "Main Menu",
        "Exit"
    };

    int fontSize = (int)(GetScreenHeight() * 0.045f);

    if (fontSize < 24) fontSize = 24;
    if (fontSize > 42) fontSize = 42;

    int spacing = (int)(fontSize * 1.8f);
    int startY = GetScreenHeight() / 2 - 50;

    Vector2 mouse = GetMousePosition();

    for (int i = 0; i < 4; i++)
    {
        int textWidth = MeasureText(options[i], fontSize);
        int x = (GetScreenWidth() - textWidth) / 2;
        int y = startY + (i * spacing);

        Rectangle button = {
            x - 15,
            y - 5,
            textWidth + 30,
            fontSize + 10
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

void draw_pausescreen()
{
    const char *options[] = {
        "Resume",
        "Restart",
        "Main Menu",
        "Exit"
    };

    int screenWidth = GetScreenWidth();
    int screenHeight = GetScreenHeight();

    int fontSize = (int)(screenHeight * 0.045f);

    if (fontSize < 24) fontSize = 24;
    if (fontSize > 42) fontSize = 42;

    int titleSize = (int)(screenHeight * 0.075f);

    if (titleSize < 40) titleSize = 40;
    if (titleSize > 65) titleSize = 65;

    int spacing = (int)(fontSize * 1.8f);
    int startY = screenHeight / 2 - 50;

    DrawText(
        "Pause",
        (screenWidth - MeasureText("Pause", titleSize)) / 2,
        startY - titleSize - 35,
        titleSize,
        WHITE
    );

    Vector2 mouse = GetMousePosition();

    for (int i = 0; i < 4; i++)
    {
        int textWidth = MeasureText(options[i], fontSize);
        int x = (screenWidth - textWidth) / 2;
        int y = startY + (i * spacing);

        Rectangle button = {
            x - 15,
            y - 5,
            textWidth + 30,
            fontSize + 10
        };

        Color color = CheckCollisionPointRec(mouse, button)
                      ? GRAY
                      : WHITE;

        DrawText(options[i], x, y, fontSize, color);
    }
}
