#include "game.h"

PowerupSystem powerupSystem;
PowerupPlayer powerupPlayers[2];
PowerupBall powerupBall;
PowerupOrb powerupOrb;

void init_game()
{
    powerup_orb_init(&powerupOrb);
    powerupOrb.spawn_timer = POWERUP_RESPAWN_TIME;

    screen = screen_welcome;
    mode = mode_2players;
    framesCounter = 1;

    showDebug = false;
    pauseFrames = 0;

    // Players
    p1 = (Player) {
        {10, GetScreenHeight()/2 - playerSize.y/2},
        0,
        false
    };

    p2 = (Player) {
        {GetScreenWidth() - playerSize.x - 10,
         GetScreenHeight()/2 - playerSize.y/2},
        0,
        false
    };

    // Ball
    ballPosition = (Vector2) {
        GetScreenWidth()/2,
        GetScreenHeight()/2
    };

    ball_speed = DEFAULT_BALL_SPEED;
    init_ball_direction(&ballDirection, -PI/4 + GetRandomValue(0, 1)*PI/2);

    // Sounds
    playerBeep = LoadSound("resources/playerBeep.wav");
    wallBeep = LoadSound("resources/wallBeep.wav");

    // Power-ups
    powerupPlayers[0] = (PowerupPlayer) {
        PLAYER_SPEED,
        playerSize.y,
        PLAYER_SPEED,
        playerSize.y,
        0,
        0
    };

    powerupPlayers[1] = powerupPlayers[0];

    powerupBall.base_alpha = 1.0f;
    powerupBall.alpha = 1.0f;

    Powerup_Init(&powerupSystem, powerupPlayers, &powerupBall);
}

void reset_match()
{
    powerup_orb_init(&powerupOrb);
    powerupOrb.spawn_timer = POWERUP_RESPAWN_TIME;

    // Reset scores and player positions
    p1 = (Player) {
        {10, GetScreenHeight()/2 - playerSize.y/2},
        0,
        false
    };

    p2 = (Player) {
        {GetScreenWidth() - playerSize.x - 10,
         GetScreenHeight()/2 - playerSize.y/2},
        0,
        false
    };

    // Reset ball
    ballPosition = (Vector2) {
        GetScreenWidth()/2,
        GetScreenHeight()/2
    };

    ball_speed = DEFAULT_BALL_SPEED;
    init_ball_direction(&ballDirection, -PI/4 + GetRandomValue(0, 1)*PI/2);

    // Reset game counters
    framesCounter = 1;
    pauseFrames = 0;

    Powerup_Init(&powerupSystem, powerupPlayers, &powerupBall);

    // Start a new match
    screen = screen_game;
}

void update_frame()
{
    if (IsKeyPressed(KEY_F11))
    {
        ToggleFullscreen();
    }

    switch (screen) {
        case screen_welcome:
            update_welcomescreen();
            break;

        case screen_menu:
            update_menuscreen();
            break;

        case SCREEN_how_to_play:
            update_how_to_play_screen();
            break;

        case screen_game:
            update_gamescreen();
            break;

        case screen_point:
            updatepoint_screen();
            break;

        case screen_pause:
            update_pausescreen();
            break;

        case SCREEN_game_over:
        updategame_overscreen();
        break;

        default:
            break;
    }
}

void draw_frame()
{
    switch (screen) {
        case screen_welcome:
            draw_welcomescreen();
            break;

        case screen_menu:
            draw_menuscreen();
            break;

        case SCREEN_how_to_play:
            draw_how_to_playScreen();
            break;

        case screen_game:
            draw_gamescreen();
            break;

        case screen_point:
            draw_gamescreen();
            drawpoint_screen();
            break;

        case screen_pause:
            draw_gamescreen();
            draw_pausescreen();
            break;

        case SCREEN_game_over:
        drawgame_overscreen();
        break;
        default:
            break;
    }
}

void unload_game()
{
    UnloadSound(playerBeep);
    UnloadSound(wallBeep);
}