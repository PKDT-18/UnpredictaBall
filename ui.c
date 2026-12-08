#include "game.h"

// Center text horizontally
void draw_centered_text(
    const char *text, int y, int size)
{
    int width = MeasureText(text, size);

    DrawText(text,
        (screen_width - width) / 2,
        y, size, BLACK);
}

// White background with black border
void draw_background(void)
{
    ClearBackground(WHITE);

    DrawRectangleLinesEx(
        (Rectangle){5, 5,
        screen_width - 10,
        screen_height - 10},
        2, BLACK);
}

// Divider with circular endpoints
void draw_divider(int y)
{
    DrawLineEx(
        (Vector2){75, y},
        (Vector2){screen_width - 75, y},
        3, BLACK);

    DrawCircle(75, y, 7, BLACK);

    DrawCircle(
        screen_width - 75, y, 7, BLACK);
}

// Button design and mouse detection
bool draw_button(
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