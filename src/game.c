#include "game.h"

POWERUP_SYSTEM powerup_system;
POWERUP_PLAYER powerup_players[2];
POWERUP_BALL powerup_ball;
POWERUP_ORB powerup_orb;

/*
Purpose: Initializes the game state, players, ball, sounds, and power-up system.
Parameters: None.
Returns: None.
*/
void init_game()
{
    powerup_orb_init(&powerup_orb);
    powerup_orb.spawn_timer = POWERUP_RESPAWN_TIME;

    screen = screen_welcome;
    mode = mode_2players;
    frames_counter = 1;

    show_debug = false;
    pause_frames = 0;

    // Players
    float margin = GetScreenWidth() * 0.0125f;

    if (margin < 8.0f) margin = 8.0f;
    if (margin > 30.0f) margin = 30.0f;

    float player_y = (GetScreenHeight() - player_size.y) / 2.0f;

    p1 = (PLAYER)
    {
        {margin, player_y}, 0, false
    };

    p2 = (PLAYER)
    {
        {GetScreenWidth() - player_size.x - margin, player_y}, 0, false
    };

    // Ball
    ball_position = (Vector2) 
    {
        GetScreenWidth()/2, GetScreenHeight()/2
    };

    ball_speed = DEFAULT_BALL_SPEED;
    init_ball_direction(&ball_direction, -PI/4 + GetRandomValue(0, 1)*PI/2);

    // Sounds
    player_beep = LoadSound("resources/player_beep.wav");
    wall_beep = LoadSound("resources/wall_beep.wav");

    // Power-ups
    powerup_players[0] = (POWERUP_PLAYER)
    {
        PLAYER_SPEED, player_size.y,
        PLAYER_SPEED, player_size.y,
        0, 0
    };

    powerup_players[1] = powerup_players[0];

    powerup_ball.base_alpha = 1.0f;
    powerup_ball.alpha = 1.0f;

    powerup_init(&powerup_system, powerup_players, &powerup_ball);
}

/*
Purpose: Resets the scores, player positions, ball, timers, and power-up state for a new match.
Parameters: None.
Returns: None.
*/
void reset_match()
{
    powerup_orb_init(&powerup_orb);
    powerup_orb.spawn_timer = POWERUP_RESPAWN_TIME;

    // Reset scores and player positions
    float margin = GetScreenWidth() * 0.0125f;

    if (margin < 8.0f) margin = 8.0f;
    if (margin > 30.0f) margin = 30.0f;

    float player_y = (GetScreenHeight() - player_size.y) / 2.0f;

    p1 = (PLAYER)
    {
        {margin, player_y}, 0, false
    };

    p2 = (PLAYER)
    {
        {GetScreenWidth() - player_size.x - margin, player_y}, 0, false
    };

    // Reset ball
    ball_position = (Vector2) 
    {
        GetScreenWidth()/2, GetScreenHeight()/2
    };

    ball_speed = DEFAULT_BALL_SPEED;
    init_ball_direction(&ball_direction, -PI/4 + GetRandomValue(0, 1)*PI/2);

    // Reset game counters
    frames_counter = 1;
    pause_frames = 0;

    powerup_init(&powerup_system, powerup_players, &powerup_ball);

    // Start a new match
    screen = screen_game;
}

/*
Purpose: Updates the current game screen and handles global frame input.
Parameters: None.
Returns: None.
*/
void update_frame()
{
    if (IsKeyPressed(KEY_F11))
    {
        ToggleFullscreen();
    }

    switch (screen) 
    {
        case screen_welcome:
            update_welcome_screen();
            break;

        case screen_menu:
            update_menu_screen();
            break;

        case screen_how_to_play:
            update_how_to_play_screen();
            break;

        case screen_about:
            update_about_screen();
            break;

        case screen_game:
            update_game_screen();
            break;

        case screen_point:
            update_point_screen();
            break;

        case screen_pause:
            update_pause_screen();
            break;

        case screen_game_over:
            update_game_over_screen();
            break;

        default:
            break;
    }
}

/*
Purpose: Draws the content for the current game screen.
Parameters: None.
Returns: None.
*/
void draw_frame()
{
    switch (screen) 
    {
        case screen_welcome:
            draw_welcome_screen();
            break;

        case screen_menu:
            draw_menu_screen();
            break;

        case screen_how_to_play:
            draw_how_to_play_screen();
            break;

        case screen_about:
            draw_about_screen();
            break;

        case screen_game:
            draw_game_screen();
            break;

        case screen_point:
            draw_game_screen();
            draw_point_screen();
            break;

        case screen_pause:
            draw_game_screen();
            draw_pause_screen();
            break;

        case screen_game_over:
            draw_game_over_screen();
            break;
        
        default:
            break;
    }
}

/*
Purpose: Releases game audio resources before the application closes.
Parameters: None.
Returns: None.
 */
void unload_game()
{
    UnloadSound(player_beep);
    UnloadSound(wall_beep);
}