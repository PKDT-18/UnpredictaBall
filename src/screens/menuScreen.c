
#include "../game.h"

// Button dimensions and positions
#define BUTTON_WIDTH  300
#define BUTTON_HEIGHT 65
#define BUTTON_GAP    20

Rectangle how_to_play_button;
Rectangle about_button;
Rectangle play_button;
Rectangle exit_button;
Rectangle menu_heading;
Rectangle back_button;

/*
Purpose: Calculates the camera settings needed to scale the How to Play
    screen while preserving its original 800x450 proportions.
Parameters: None.
Return value: A Camera2D structure containing the calculated camera settings.
*/
static Camera2D get_how_to_play_camera(void)
{
    float scale_x = GetScreenWidth() / 800.0f;
    float scale_y = GetScreenHeight() / 450.0f;
    float scale = (scale_x < scale_y) ? scale_x : scale_y;

    Camera2D camera = { 0 };

    camera.offset = (Vector2)
    {
        (GetScreenWidth() - 800 * scale) / 2.0f,
        (GetScreenHeight() - 450 * scale) / 2.0f
    };

    camera.target = (Vector2){ 0, 0 };
    camera.zoom = scale;

    return camera;
}

/*
Purpose: Calculates menu button positions and handles mouse and keyboard
    interactions for navigating the main menu.
Parameters: None.
Return value: None.
*/
void update_menu_screen(void)
{
    int screen_width = GetScreenWidth();
    int screen_height = GetScreenHeight();

    // Main Menu heading
    menu_heading = (Rectangle)
    {
        screen_width / 2.0f - 100,
        screen_height * 0.46f, 200, 45
    };

    // Button dimensions
    float button_width = 150;
    float button_height = 45;
    float button_gap = 20;

    // Centered button positions
    float total_width = (button_width * 4) + (button_gap * 3);
    float start_x = (screen_width - total_width) / 2.0f;
    float button_y = screen_height * 0.64f;

    how_to_play_button = (Rectangle)
    {
        start_x, button_y, button_width, button_height
    };

    about_button = (Rectangle)
    {
        start_x + (button_width + button_gap) * 2,
        button_y, button_width, button_height
    };

    play_button = (Rectangle)
    {
        start_x + button_width + button_gap,
        button_y, button_width, button_height
    };

    exit_button = (Rectangle)
    {
        start_x + (button_width + button_gap) * 3,
        button_y, button_width, button_height
    };

    // Mouse interaction
    Vector2 mouse_position = GetMousePosition();

    if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT))
    {
        if (CheckCollisionPointRec(mouse_position, how_to_play_button))
            screen = screen_how_to_play;

        else if (CheckCollisionPointRec(mouse_position, about_button))
            screen = screen_about;

        else if (CheckCollisionPointRec(mouse_position, play_button))
        {
            p1.score = 0;
            p2.score = 0;
            screen = screen_game;
        }

        else if (CheckCollisionPointRec(mouse_position, exit_button))
            CloseWindow();
    }

    // Keyboard shortcuts
    if (IsKeyPressed(KEY_ENTER) || IsKeyPressed(KEY_P))
    {
        p1.score = 0;
        p2.score = 0;
        screen = screen_game;
    }
}

/*
Purpose: Draws the main menu, including the game title, tagline, borders,
    and interactive buttons.
Parameters: None.
Return value: None.
*/
void draw_menu_screen(void)
{
    ClearBackground(RAYWHITE);

    int screen_width = GetScreenWidth();
    int screen_height = GetScreenHeight();

    // Game title
    const char *title = "UNPREDICTABALL";
    int title_size = 70;

    while (MeasureText(title, title_size) > screen_width * 0.50f
           && title_size > 15)
    {
        title_size--;
    }

    // Tagline
    const char *tagline = "Expect the Unexpected!";
    int tagline_size = 25;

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
        border_width - 14, border_height - 14}, 1, DARKGRAY);

    // Draw title
    DrawText(title,
        screen_width / 2 - MeasureText(title, title_size) / 2,
        title_y, title_size, BLACK);

    // Flickering effect for tagline
    Color tagline_color = ((int)(GetTime() * 2) % 2 == 0)
        ? BLACK
        : GRAY;

    // Draw tagline
    DrawText(tagline,
        screen_width / 2 - MeasureText(tagline, tagline_size) / 2,
        tagline_y, tagline_size, tagline_color);

    // Button labels and positions
    const char *labels[] =
    {
        "HOW TO PLAY?",
        "PLAY",
        "ABOUT",
        "EXIT"
    };

    Rectangle buttons[] =
    {
        how_to_play_button,
        play_button,
        about_button,
        exit_button
    };

    Vector2 mouse_position = GetMousePosition();

    for (int i = 0; i < 4; i++)
    {
        bool hovered = CheckCollisionPointRec(mouse_position, buttons[i]);

        // Hover effect
        if (hovered)
        {
            DrawRectangleRec(buttons[i], LIGHTGRAY);
        }

        // Button outline
        DrawRectangleLinesEx(buttons[i], 2, BLACK);

        // Button text
        int font_size = (i == 0) ? 36 : 20;

        while (MeasureText(labels[i], font_size) > buttons[i].width - 20
               && font_size > 10)
        {
            font_size--;
        }

        DrawText(labels[i],
            buttons[i].x + buttons[i].width / 2
                - MeasureText(labels[i], font_size) / 2,
            buttons[i].y + buttons[i].height / 2 - font_size / 2,
            font_size, BLACK);
    }
}

/*
Purpose: Handles navigation from the How to Play screen back to the
    main menu using the Escape key or Back button.
Parameters: None.
Return value: None.
*/
void update_how_to_play_screen(void)
{
    Camera2D camera = get_how_to_play_camera();

    // Back button in original 800x450 coordinates
    back_button = (Rectangle)
    {
        270, 369, 260, 42
    };

    // Convert actual mouse position to scaled screen coordinates
    Vector2 mouse_position = GetScreenToWorld2D(GetMousePosition(), camera);

    if (IsKeyPressed(KEY_ESCAPE) ||
        (IsMouseButtonPressed(MOUSE_BUTTON_LEFT) &&
        CheckCollisionPointRec(mouse_position, back_button)))
    {
        screen = screen_menu;
    }
}

/*
Purpose: Draws the How to Play screen, including the objective, controls,
    power-up descriptions, dividers, borders, and Back button.
Parameters: None.
Return value: None.
*/
void draw_how_to_play_screen(void)
{
    ClearBackground(RAYWHITE);

    Camera2D camera = get_how_to_play_camera();

    BeginMode2D(camera);

    // Original design dimensions: 800x450

    // Outer and inner borders
    DrawRectangleLinesEx((Rectangle){12, 12, 776, 426}, 2, BLACK);
    DrawRectangleLinesEx((Rectangle){19, 19, 762, 412}, 1, DARKGRAY);

    // Title
    const char *title = "HOW TO PLAY";
    DrawText(title, 400 - MeasureText(title, 34) / 2, 30, 34, BLACK);

    // Divider
    DrawLine(40, 77, 760, 77, BLACK);
    DrawCircle(40, 77, 4, BLACK);
    DrawCircle(760, 77, 4, BLACK);

    // Objective
    const char *objective_title = "OBJECTIVE";
    DrawText(objective_title, 400 - MeasureText(objective_title, 19) / 2, 88, 19, BLACK);

    const char *objective = "Be the first player to score 3 points to win!";
    DrawText(objective, 400 - MeasureText(objective, 15) / 2, 112, 15, DARKGRAY);

    // Controls
    const char *controls_title = "CONTROLS";
    DrawText(controls_title, 400 - MeasureText(controls_title, 19) / 2, 139, 19, BLACK);

    const char *controls = "PLAYER 1: W, A, S, D     |     PLAYER 2: ARROW KEYS";
    DrawText(controls, 400 - MeasureText(controls, 15) / 2, 163, 15, DARKGRAY);

    // Second divider
    DrawLine(40, 190, 760, 190, BLACK);
    DrawCircle(40, 190, 4, BLACK);
    DrawCircle(760, 190, 4, BLACK);

    // Section headings
    DrawText("BUFFS", 170, 202, 19, BLACK);
    DrawText("DEBUFFS", 535, 202, 19, BLACK);

    // Buffs
    DrawText("SPEED-UP", 45, 231, 15, BLACK);
    DrawText("Temporarily increases racket speed.", 45, 251, 12, DARKGRAY);

    DrawText("GHOST BALL", 45, 277, 15, BLACK);
    DrawText("Makes the ball translucent and harder to track.", 45, 297, 12, DARKGRAY);

    DrawText("EXTENDED RACKET", 45, 323, 15, BLACK);
    DrawText("Temporarily increases racket size.", 45, 343, 12, DARKGRAY);

    // Debuffs
    DrawText("SLOW DOWN", 420, 231, 15, BLACK);
    DrawText("Reduces your opponent's racket speed.", 420, 251, 12, DARKGRAY);

    DrawText("INVERT CONTROLS", 420, 277, 15, BLACK);
    DrawText("Reverses your opponent's directional inputs.", 420, 297, 12, DARKGRAY);

    DrawText("FREEZE", 420, 323, 15, BLACK);
    DrawText("Prevents your opponent's racket from moving.", 420, 343, 12, DARKGRAY);

    // Back button
    bool hovered = CheckCollisionPointRec(GetScreenToWorld2D(GetMousePosition(), camera), back_button);

    if (hovered)
        DrawRectangleRec(back_button, LIGHTGRAY);

    DrawRectangleLinesEx(back_button, 2, BLACK);

    const char *back = "BACK";
    int back_size = 14;

    DrawText(back, back_button.x + back_button.width / 2 - MeasureText(back, back_size) / 2,
        back_button.y + back_button.height / 2 - back_size / 2, back_size, BLACK);

    EndMode2D();
}