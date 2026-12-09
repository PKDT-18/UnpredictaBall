#include "../game.h"

#define BUTTON_WIDTH  170
#define BUTTON_HEIGHT 45
#define BUTTON_GAP    25

static Rectangle play_again_button;
static Rectangle main_menu_button;
static Rectangle exit_button;

/*
Purpose: Updates the positions of the game-over screen buttons and handles
    mouse interactions with them.
Parameters: None.
Return value: None.
*/
void update_game_over_screen(void)
{
    int screen_width = GetScreenWidth();
    int screen_height = GetScreenHeight();

    float total_width = (BUTTON_WIDTH * 3) + (BUTTON_GAP * 2);
    float start_x = (screen_width - total_width) / 2.0f;
    float button_y = screen_height * 0.78f;

    play_again_button = (Rectangle){start_x, button_y, BUTTON_WIDTH, BUTTON_HEIGHT};

    main_menu_button = (Rectangle)
    {
        start_x + BUTTON_WIDTH + BUTTON_GAP,
        button_y, BUTTON_WIDTH, BUTTON_HEIGHT
    };

    exit_button = (Rectangle)
    {
        start_x + (BUTTON_WIDTH + BUTTON_GAP) * 2,
        button_y, BUTTON_WIDTH, BUTTON_HEIGHT
    };

    Vector2 mouse_position = GetMousePosition();

    if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT))
    {
        if (CheckCollisionPointRec(mouse_position, play_again_button))
            reset_match();
        else if (CheckCollisionPointRec(mouse_position, main_menu_button))
            screen = screen_menu;
        else if (CheckCollisionPointRec(mouse_position, exit_button))
            CloseWindow();
    }
}

/*
Purpose: Draws the game-over screen, including the winner, final score,
    divider, and interactive buttons.
Parameters: None.
Return value: None.
*/
void draw_game_over_screen(void)
{
    ClearBackground(RAYWHITE);

    int screen_width = GetScreenWidth();
    int screen_height = GetScreenHeight();

    const char *title = "GAME OVER!";
    int title_size = 80;

    DrawText(title,
        screen_width / 2 - MeasureText(title, title_size) / 2,
        screen_height * 0.20f, title_size, BLACK);

    const char *winner = (p1.score >= 3)
        ? "PLAYER 1 WINS!"
        : "PLAYER 2 WINS!";

    int winner_size = 40;

    DrawText(winner,
        screen_width / 2 - MeasureText(winner, winner_size) / 2,
        screen_height * 0.35f, winner_size, BLACK);

    int divider_y = screen_height * 0.43f;

    DrawLineEx(
        (Vector2){screen_width * 0.20f, divider_y},
        (Vector2){screen_width * 0.80f, divider_y},
        3, BLACK);

    DrawCircle(screen_width * 0.20f, divider_y, 6, BLACK);
    DrawCircle(screen_width * 0.80f, divider_y, 6, BLACK);

    const char *score_title = "FINAL SCORE";
    int score_title_size = 40;

    DrawText(score_title,
        screen_width / 2 - MeasureText(score_title, score_title_size) / 2,
        screen_height * 0.50f, score_title_size, BLACK);

    const char *final_score = TextFormat("%d - %d", p1.score, p2.score);
    int score_size = 60;

    DrawText(final_score,
        screen_width / 2 - MeasureText(final_score, score_size) / 2,
        screen_height * 0.59f, score_size, BLACK);

    const char *labels[] = 
    {
        "PLAY AGAIN", "MAIN MENU", "EXIT"
    };

    Rectangle buttons[] = 
    {
        play_again_button, main_menu_button, exit_button
    };

    Vector2 mouse_position = GetMousePosition();

    for (int i = 0; i < 3; i++)
    {
        bool hovered = CheckCollisionPointRec(mouse_position, buttons[i]);

        if (hovered)
            DrawRectangleRec(buttons[i], LIGHTGRAY);

        DrawRectangleLinesEx(buttons[i], 2, BLACK);

        int font_size = 17;

        DrawText(labels[i],
            buttons[i].x + buttons[i].width / 2 - MeasureText(labels[i], font_size) / 2,
            buttons[i].y + buttons[i].height / 2 - font_size / 2, font_size, BLACK);
    }
}