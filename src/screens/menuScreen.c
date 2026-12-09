#include "../game.h"

// Button dimensions and positions
#define BUTTON_WIDTH  300
#define BUTTON_HEIGHT 65
#define BUTTON_GAP    20

Rectangle howToPlayButton;
Rectangle playButton;
Rectangle exitButton;
Rectangle menuHeading;
Rectangle backButton;


// How to Play screen scaling
static Camera2D GetHowToPlayCamera(void)
{
    float scaleX = GetScreenWidth() / 800.0f;
    float scaleY = GetScreenHeight() / 450.0f;
    float scale = (scaleX < scaleY) ? scaleX : scaleY;

    Camera2D camera = { 0 };

    camera.offset = (Vector2) {
        (GetScreenWidth() - 800 * scale) / 2.0f,
        (GetScreenHeight() - 450 * scale) / 2.0f
    };

    camera.target = (Vector2){ 0, 0 };
    camera.zoom = scale;

    return camera;
}


void update_menuscreen(void)
{
    int screenWidth = GetScreenWidth();
    int screenHeight = GetScreenHeight();

    // Main Menu heading
    menuHeading = (Rectangle) {
        screenWidth / 2.0f - 100,
        screenHeight * 0.46f,
        200,
        45
    };

    // Button dimensions
    float buttonWidth = 170;
    float buttonHeight = 45;
    float buttonGap = 55;

    // Centered button positions
    float totalWidth = (buttonWidth * 3) + (buttonGap * 2);
    float startX = (screenWidth - totalWidth) / 2.0f;
    float buttonY = screenHeight * 0.64f;

    howToPlayButton = (Rectangle) {
        startX, buttonY, buttonWidth, buttonHeight
    };

    playButton = (Rectangle) {
        startX + buttonWidth + buttonGap,
        buttonY,
        buttonWidth,
        buttonHeight
    };

    exitButton = (Rectangle) {
        startX + (buttonWidth + buttonGap) * 2,
        buttonY,
        buttonWidth,
        buttonHeight
    };

    // Mouse interaction
    Vector2 mousePosition = GetMousePosition();

    if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT))
    {
        if (CheckCollisionPointRec(mousePosition, howToPlayButton))
            screen = SCREEN_how_to_play;
        else if (CheckCollisionPointRec(mousePosition, playButton))
        {
            p1.score = 0;
            p2.score = 0;
            screen = screen_game;
        }
        else if (CheckCollisionPointRec(mousePosition, exitButton))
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


void draw_menuscreen(void)
{
    ClearBackground(RAYWHITE);

    int screenWidth = GetScreenWidth();
    int screenHeight = GetScreenHeight();

    // Game title
    const char *title = "UNPREDICTABALL";
    int titleSize = 80;

    DrawText(
        title,
        screenWidth / 2 - MeasureText(title, titleSize) / 2,
        screenHeight * 0.35f,
        titleSize,
        BLACK
    );

    // Tagline
    const char *tagline = "Expect the Unexpected!";
    int taglineSize = 45;

    DrawText(
        tagline,
        screenWidth / 2 - MeasureText(tagline, taglineSize) / 2,
        screenHeight * 0.48f,
        taglineSize,
        BLACK
    );

    // Button labels and positions
    const char *labels[] = {
        "HOW TO PLAY?",
        "PLAY",
        "EXIT"
    };

    Rectangle buttons[] = {
        howToPlayButton,
        playButton,
        exitButton
    };

    Vector2 mousePosition = GetMousePosition();

    for (int i = 0; i < 3; i++)
    {
        bool hovered = CheckCollisionPointRec(
            mousePosition,
            buttons[i]
        );

        // Hover effect
        if (hovered)
        {
            DrawRectangleRec(buttons[i], LIGHTGRAY);
        }

        // Button outline
        DrawRectangleLinesEx(buttons[i], 2, BLACK);

        // Button text
        int fontSize = (i == 1) ? 36 : 22;

        while (MeasureText(labels[i], fontSize) >
               buttons[i].width - 20 && fontSize > 10)
        {
            fontSize--;
        }

        DrawText(
            labels[i],
            buttons[i].x + buttons[i].width / 2 -
                MeasureText(labels[i], fontSize) / 2,
            buttons[i].y + buttons[i].height / 2 -
                fontSize / 2,
            fontSize,
            BLACK
        );
    }
}


void update_how_to_play_screen(void)
{
    Camera2D camera = GetHowToPlayCamera();

    // Back button in original 800x450 coordinates
    backButton = (Rectangle) {
        270, 369, 260, 42
    };

    // Convert actual mouse position to scaled screen coordinates
    Vector2 mousePosition = GetScreenToWorld2D(
        GetMousePosition(), camera
    );

    if (
        IsKeyPressed(KEY_ESCAPE) ||
        (IsMouseButtonPressed(MOUSE_BUTTON_LEFT) &&
         CheckCollisionPointRec(mousePosition, backButton))
    )
    {
        screen = screen_menu;
    }
}


void draw_how_to_playScreen(void)
{
    ClearBackground(RAYWHITE);

    Camera2D camera = GetHowToPlayCamera();

    BeginMode2D(camera);

    // Original design dimensions: 800x450

    // Outer and inner borders
    DrawRectangleLinesEx(
        (Rectangle){12, 12, 776, 426},
        2, BLACK
    );

    DrawRectangleLinesEx(
        (Rectangle){19, 19, 762, 412},
        1, DARKGRAY
    );

    // Title
    const char *title = "HOW TO PLAY";
    DrawText(
        title,
        400 - MeasureText(title, 34) / 2,
        30, 34, BLACK
    );

    // Decorative divider
    DrawLine(40, 77, 760, 77, BLACK);
    DrawCircle(40, 77, 4, BLACK);
    DrawCircle(760, 77, 4, BLACK);

    // Objective
    const char *objectiveTitle = "OBJECTIVE";
    DrawText(
        objectiveTitle,
        400 - MeasureText(objectiveTitle, 19) / 2,
        88, 19, BLACK
    );

    const char *objective =
        "Be the first player to score 3 points to win!";

    DrawText(
        objective,
        400 - MeasureText(objective, 15) / 2,
        112, 15, DARKGRAY
    );

    // Controls
    const char *controlsTitle = "CONTROLS";
    DrawText(
        controlsTitle,
        400 - MeasureText(controlsTitle, 19) / 2,
        139, 19, BLACK
    );

    const char *controls =
        "PLAYER 1: W, A, S, D     |     PLAYER 2: ARROW KEYS";

    DrawText(
        controls,
        400 - MeasureText(controls, 15) / 2,
        163, 15, DARKGRAY
    );

    // Second divider
    DrawLine(40, 190, 760, 190, BLACK);
    DrawCircle(40, 190, 4, BLACK);
    DrawCircle(760, 190, 4, BLACK);

    // Section headings
    DrawText("BUFFS", 170, 202, 19, BLACK);
    DrawText("DEBUFFS", 535, 202, 19, BLACK);

    // Buffs
    DrawText("SPEED-UP", 45, 231, 15, BLACK);
    DrawText(
        "Temporarily increases racket speed.",
        45, 251, 12, DARKGRAY
    );

    DrawText("GHOST BALL", 45, 277, 15, BLACK);
    DrawText(
        "Makes the ball translucent and harder to track.",
        45, 297, 12, DARKGRAY
    );

    DrawText("EXTENDED RACKET", 45, 323, 15, BLACK);
    DrawText(
        "Temporarily increases racket size.",
        45, 343, 12, DARKGRAY
    );

    // Debuffs
    DrawText("SLOW DOWN", 420, 231, 15, BLACK);
    DrawText(
        "Reduces your opponent's racket speed.",
        420, 251, 12, DARKGRAY
    );

    DrawText("INVERT CONTROLS", 420, 277, 15, BLACK);
    DrawText(
        "Reverses your opponent's directional inputs.",
        420, 297, 12, DARKGRAY
    );

    DrawText("freeze", 420, 323, 15, BLACK);
    DrawText(
        "Prevents your opponent's racket from moving.",
        420, 343, 12, DARKGRAY
    );

    // Back button
    bool hovered = CheckCollisionPointRec(
        GetScreenToWorld2D(GetMousePosition(), camera),
        backButton
    );

    if (hovered)
        DrawRectangleRec(backButton, LIGHTGRAY);

    DrawRectangleLinesEx(backButton, 2, BLACK);

    const char *back = "BACK";
    int backSize = 14;

    DrawText(
        back,
        backButton.x + backButton.width / 2 -
            MeasureText(back, backSize) / 2,
        backButton.y + backButton.height / 2 -
            backSize / 2,
        backSize,
        BLACK
    );

    EndMode2D();
}
