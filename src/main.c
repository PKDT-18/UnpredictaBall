#include "raylib.h"

#include "game.h"
#include "config.h"

#ifdef PLATFORM_WEB
#include "emscripten.h"
#endif

//--------------------------------------------------
// Shared variables
//--------------------------------------------------
SCREEN screen;
MODE mode;
int frames_counter;

bool show_debug;
int pause_frames;

// players
PLAYER p1, p2;

// ball
Vector2 ball_position, ball_direction;
float ball_speed;

// sounds
Sound player_beep, wall_beep;

/**
 * Purpose: Updates the game state and renders one frame.
 *
 * Parameters:
 *   None.
 *
 * Returns: None.
 */
void update_draw_frame()
{
    update_frame();

    BeginDrawing();

    ClearBackground(BLACK);
    draw_frame();

    EndDrawing();
}

/**
 * Purpose: Initializes raylib and the game, runs the main game loop,
 *          and releases resources before the application exits.
 *
 * Parameters:
 *   None.
 *
 * Returns: 0 when the application exits successfully.
 */

int main()
{
#ifndef DEBUG
    SetTraceLogLevel(LOG_NONE);
#endif

    SetConfigFlags(FLAG_WINDOW_RESIZABLE);

    // Initialization
    //---------------------------------------------------------
    InitWindow(WINDOW_WIDTH, WINDOW_HEIGHT, "UnpredictaBall");
    InitAudioDevice();
    init_game();

    SetExitKey(KEY_NULL);

#ifdef PLATFORM_WEB
    emscripten_set_main_loop(update_draw_frame, 60, 1);
#else

    SetTargetFPS(60);               // Set our game to run at 60 frames-per-second
    //----------------------------------------------------------

    // Main game loop
    while (!WindowShouldClose())    // Detect window close button or ESC key
    {
        update_draw_frame();
    }

#endif

    // De-Initialization
    //---------------------------------------------------------
    unload_game();
    CloseAudioDevice();
    CloseWindow();
    //----------------------------------------------------------

    return 0;
}