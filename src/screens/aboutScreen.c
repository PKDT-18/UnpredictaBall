#include "../game.h"

Rectangle about_back_button;

/*
Purpose: Calculates the camera settings needed to scale the About screen
    while preserving its original 800x450 proportions.
Parameters: None.
Return value: A Camera2D structure containing the calculated camera settings.
*/
static Camera2D get_about_camera(void)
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
Purpose: Handles navigation from the About screen back to the main menu
    using the Escape key or Back button.
Parameters: None.
Return value: None.
*/
void update_about_screen(void)
{
    Camera2D camera = get_about_camera();

    about_back_button = (Rectangle)
    {
        320, 385, 160, 35
    };

    Vector2 mouse_position =
        GetScreenToWorld2D(GetMousePosition(), camera);

    if (IsKeyPressed(KEY_ESCAPE) ||
        (IsMouseButtonPressed(MOUSE_BUTTON_LEFT) &&
        CheckCollisionPointRec(mouse_position, about_back_button)))
    {
        screen = screen_menu;
    }
}

/*
Purpose: Draws the About screen, including the game description,
    background, acknowledgements, developer credits, borders, and Back button.
Parameters: None.
Return value: None.
*/
void draw_about_screen(void)
{
    ClearBackground(RAYWHITE);

    Camera2D camera = get_about_camera();

    BeginMode2D(camera);

    // Original design dimensions: 800x450

    // Outer and inner borders
    DrawRectangleLinesEx((Rectangle){12, 12, 776, 426}, 2, BLACK);
    DrawRectangleLinesEx((Rectangle){19, 19, 762, 412}, 1, DARKGRAY);

    // Title
    const char *title = "ABOUT UNPREDICTABALL";

    DrawText(
        title,
        400 - MeasureText(title, 34) / 2,
        30, 34, BLACK
    );

    // Divider
    DrawLine(40, 77, 760, 77, BLACK);
    DrawCircle(40, 77, 4, BLACK);
    DrawCircle(760, 77, 4, BLACK);

    // About the Game
    const char *game_title = "ABOUT THE GAME";

    DrawText(
        game_title,
        400 - MeasureText(game_title, 19) / 2,
        88, 19, BLACK
    );

    DrawText(
        "A two-player, tennis-inspired arcade game built around skill,",
        400 - MeasureText(
            "A two-player, tennis-inspired arcade game built around skill,", 13) / 2,
        113, 13, DARKGRAY
    );

    DrawText(
        "strategy, and unpredictability. Be the first to score 3 points!",
        400 - MeasureText(
            "strategy, and unpredictability. Be the first to score 3 points!", 13) / 2,
        132, 13, DARKGRAY
    );

    // Second divider
    DrawLine(40, 158, 760, 158, BLACK);
    DrawCircle(40, 158, 4, BLACK);
    DrawCircle(760, 158, 4, BLACK);

    // Background and Inspiration
    const char *background_title = "BACKGROUND AND INSPIRATION";

    DrawText(
        background_title,
        400 - MeasureText(background_title, 19) / 2,
        169, 19, BLACK
    );

    DrawText(
        "Developed as an enhanced version of Craypong and inspired by",
        400 - MeasureText(
            "Developed as an enhanced version of Craypong and inspired by", 13) / 2,
        194, 13, DARKGRAY
    );

    DrawText(
        "classic Pong, featuring new mechanics, buffs, and debuffs.",
        400 - MeasureText(
            "classic Pong, featuring new mechanics, buffs, and debuffs.", 13) / 2,
        213, 13, DARKGRAY
    );

    // Acknowledgements
    DrawLine(40, 239, 760, 239, BLACK);
    DrawCircle(40, 239, 4, BLACK);
    DrawCircle(760, 239, 4, BLACK);

    const char *acknowledgement_title = "ACKNOWLEDGEMENTS";

    DrawText(
        acknowledgement_title,
        400 - MeasureText(acknowledgement_title, 19) / 2,
        250, 19, BLACK
    );

    DrawText(
        "Special thanks to Valentin271, the original creator of Craypong.",
        400 - MeasureText(
            "Special thanks to Valentin271, the original creator of Craypong.", 13) / 2,
        275, 13, DARKGRAY
    );

    DrawText(
        "Original Project: github.com/Valentin271/craypong",
        400 - MeasureText(
            "Original Project: github.com/Valentin271/craypong", 13) / 2,
        294, 13, DARKGRAY
    );

    DrawText(
        "Licensed under GNU General Public License v3.0 (GPL-3.0).",
        400 - MeasureText(
            "Licensed under GNU General Public License v3.0 (GPL-3.0).", 13) / 2,
        313, 13, DARKGRAY
    );

    // Developer credits
    DrawLine(40, 337, 760, 337, BLACK);
    DrawCircle(40, 337, 4, BLACK);
    DrawCircle(760, 337, 4, BLACK);

    const char *developers_title = "DEVELOPED BY TEAM FIRST TO THREE";

    DrawText(
        developers_title,
        400 - MeasureText(developers_title, 17) / 2,
        346, 17, BLACK
    );

    // Developer names in one row
    DrawText("Labarda, Keilah Ysabelle D.", 65, 370, 11, DARKGRAY);
    DrawText("Mariano, Kevin Kyle R.", 330, 370, 11, DARKGRAY);
    DrawText("Tindugan, Pauline Kate D.", 555, 370, 11, DARKGRAY);

    // Back button
    bool hovered = CheckCollisionPointRec(
        GetScreenToWorld2D(GetMousePosition(), camera),
        about_back_button
    );

    if (hovered)
        DrawRectangleRec(about_back_button, LIGHTGRAY);

    DrawRectangleLinesEx(about_back_button, 2, BLACK);

    const char *back = "BACK";
    int back_size = 14;

    DrawText(
        back,
        about_back_button.x + about_back_button.width / 2
            - MeasureText(back, back_size) / 2,
        about_back_button.y + about_back_button.height / 2
            - back_size / 2,
        back_size, BLACK
    );

    EndMode2D();
}