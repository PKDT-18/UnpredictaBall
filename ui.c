#include "game.h"

// Center text horizontally
void DrawCenteredText(
    const char *text, int y, int size)
{
    int width = MeasureText(text, size);

    DrawText(text,
             (SCREEN_WIDTH - width) / 2,
             y, size, BLACK);
}

// White background with black border
void DrawBackground(void)
{
    ClearBackground(WHITE);

    DrawRectangleLinesEx(
        (Rectangle){5, 5,
                    SCREEN_WIDTH - 10,
                    SCREEN_HEIGHT - 10},
        2, BLACK);
}

// Divider with circular endpoints
void DrawDivider(int y)
{
    DrawLineEx(
        (Vector2){75, y},
        (Vector2){SCREEN_WIDTH - 75, y},
        3, BLACK);

    DrawCircle(75, y, 7, BLACK);

    DrawCircle(
        SCREEN_WIDTH - 75, y, 7, BLACK);
}

// Button design and mouse detection
bool DrawButton(
    const char *text, Rectangle button)
{
    bool hover = CheckCollisionPointRec(
        GetMousePosition(), button);

    DrawRectangleRec(
        button, hover ? LIGHTGRAY : WHITE);

    DrawRectangleLinesEx(button, 2, BLACK);

    int size = 23;
    int width = MeasureText(text, size);

    DrawText(text,
             button.x + (button.width - width) / 2,
             button.y + (button.height - size) / 2,
             size, BLACK);

    return hover &&
           IsMouseButtonPressed(MOUSE_BUTTON_LEFT);
}
