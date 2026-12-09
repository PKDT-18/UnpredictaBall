#include "../game.h"
#define SOUND_COOLDOWN 1.0

static double last_player_beep_time = -SOUND_COOLDOWN;
static double last_wall_beep_time = -SOUND_COOLDOWN;

/*
Purpose: Play sound only if its cooldown has finished
Parameters: sound - Sound effect to play.
    last_play_time - Pointer to the time when the sound was last played.
Return value: None.
*/
static void play_sound_with_cooldown(Sound sound, double *last_play_time)
{
    double current_time = GetTime();

    if (current_time - *last_play_time >= SOUND_COOLDOWN)
    {
        PlaySound(sound);
        *last_play_time = current_time;
    }
}

static float bounce_angle, ball_relative_y;

/*
Purpose: Resets both players' positions to their starting locations
    after a point is scored.
Parameters: None.
Return value: None.
*/
static void reset_player_positions()
{
    float margin = GetScreenWidth() * 0.0125f;

    if (margin < 8.0f) margin = 8.0f;
    if (margin > 30.0f) margin = 30.0f;

    float player_y = (GetScreenHeight() - player_size.y) / 2.0f;

    p1.position.x = margin;
    p1.position.y = player_y;

    p2.position.x = GetScreenWidth() - player_size.x - margin;
    p2.position.y = player_y;
}

/*
Purpose: Handles gameplay updates, including player movement, collisions,
    power-up effects, ball movement, scoring, and game progression.
Parameters: None.
Return value: None.
*/
void update_game_screen()
{
    ++frames_counter;


    if (IsKeyPressed(KEY_ESCAPE) ||
        IsGamepadButtonPressed(0, GAMEPAD_BUTTON_MIDDLE_RIGHT) ||
        (mode == mode_2players && IsGamepadButtonPressed(1, GAMEPAD_BUTTON_MIDDLE_RIGHT))) 
    {
        screen = screen_pause;
        return;
    }

    if (IsKeyPressed(KEY_F3)) show_debug = !show_debug;

    float delta_time = GetFrameTime();

    powerup_orb_update(&powerup_orb, delta_time);

    powerup_update(&powerup_system, delta_time, powerup_players, &powerup_ball);
    
    // Player movement
    float center_x = GetScreenWidth() / 2.0f;
    int invert1 = powerup_players[0].invert_controls ? -1 : 1;
    int invert2 = powerup_players[1].invert_controls ? -1 : 1;

    // PLAYER 1: WASD controls
    if (!powerup_players[0].frozen) 
    {
        if (IsKeyDown(KEY_W) || IsKeyDown(KEY_Z) ||
            IsGamepadButtonDown(0, GAMEPAD_BUTTON_LEFT_FACE_UP) ||
            GetGamepadAxisMovement(0, GAMEPAD_AXIS_LEFT_Y) < -0.2f)
        {
            p1.position.y -= powerup_players[0].speed * invert1;
        }

        if (IsKeyDown(KEY_S) ||
            IsGamepadButtonDown(0, GAMEPAD_BUTTON_LEFT_FACE_DOWN) ||
            GetGamepadAxisMovement(0, GAMEPAD_AXIS_LEFT_Y) > 0.2f)
        {
            p1.position.y += powerup_players[0].speed * invert1;
        }

        if (IsKeyDown(KEY_A) ||
            IsGamepadButtonDown(0, GAMEPAD_BUTTON_LEFT_FACE_LEFT) ||
            GetGamepadAxisMovement(0, GAMEPAD_AXIS_LEFT_X) < -0.2f)
        {
            p1.position.x -= powerup_players[0].speed * invert1;
        }

        if (IsKeyDown(KEY_D) ||
            IsGamepadButtonDown(0, GAMEPAD_BUTTON_LEFT_FACE_RIGHT) ||
            GetGamepadAxisMovement(0, GAMEPAD_AXIS_LEFT_X) > 0.2f)
        {
            p1.position.x += powerup_players[0].speed * invert1;
        }
    }

    // PLAYER 2: Arrow key controls
    if (!powerup_players[1].frozen) 
    {
        if (IsKeyDown(KEY_UP) ||
            IsGamepadButtonDown(1, GAMEPAD_BUTTON_LEFT_FACE_UP) ||
            GetGamepadAxisMovement(1, GAMEPAD_AXIS_LEFT_Y) < -0.2f)
        {
            p2.position.y -= powerup_players[1].speed * invert2;
        }

        if (IsKeyDown(KEY_DOWN) ||
            IsGamepadButtonDown(1, GAMEPAD_BUTTON_LEFT_FACE_DOWN) ||
            GetGamepadAxisMovement(1, GAMEPAD_AXIS_LEFT_Y) > 0.2f)
        {
            p2.position.y += powerup_players[1].speed * invert2;
        }

        if (IsKeyDown(KEY_LEFT) ||
            IsGamepadButtonDown(1, GAMEPAD_BUTTON_LEFT_FACE_LEFT) ||
            GetGamepadAxisMovement(1, GAMEPAD_AXIS_LEFT_X) < -0.2f)
        {
            p2.position.x -= powerup_players[1].speed * invert2;
        }

        if (IsKeyDown(KEY_RIGHT) ||
            IsGamepadButtonDown(1, GAMEPAD_BUTTON_LEFT_FACE_RIGHT) ||
            GetGamepadAxisMovement(1, GAMEPAD_AXIS_LEFT_X) > 0.2f)
        {
            p2.position.x += powerup_players[1].speed * invert2;
        }
    }

    // PLAYER 1 boundaries: left half
    if (p1.position.x < 0)
        p1.position.x = 0;

    if (p1.position.x + player_size.x > center_x)
        p1.position.x = center_x - player_size.x;

    // PLAYER 2 boundaries: right half
    if (p2.position.x < center_x)
        p2.position.x = center_x;

    if (p2.position.x + player_size.x > GetScreenWidth())
        p2.position.x = GetScreenWidth() - player_size.x;

    // Keep racket centers consistent when size changes
    static float previous_size1 = 70.0f;
    static float previous_size2 = 70.0f;

    float current_size1 = powerup_players[0].size;
    float current_size2 = powerup_players[1].size;

    p1.position.y -= (current_size1 - previous_size1) / 2.0f;
    p2.position.y -= (current_size2 - previous_size2) / 2.0f;

    previous_size1 = current_size1;
    previous_size2 = current_size2;

    // Vertical boundaries for both players
    if (p1.position.y < 0)
        p1.position.y = 0;

    if (p1.position.y + current_size1 > GetScreenHeight())
        p1.position.y = GetScreenHeight() - current_size1;

    if (p2.position.y < 0)
        p2.position.y = 0;

    if (p2.position.y + current_size2 > GetScreenHeight())
        p2.position.y = GetScreenHeight() - current_size2;

    #ifdef PLATFORM_WEB
        if (IsGestureDetected(GESTURE_HOLD) ||
            IsGestureDetected(GESTURE_DRAG))
        {
            p1.position.y = GetTouchPosition(0).y - player_size.y / 2;
        }
    #endif

    // Check power-up orb collision
    if (powerup_orb.active)
    {
        Rectangle player1_react = 
        {
            p1.position.x,
            p1.position.y,
            player_size.x,
            powerup_players[0].size
        };

        Rectangle player2_react = 
        {
            p2.position.x,
            p2.position.y,
            player_size.x,
            powerup_players[1].size
        };

        if (CheckCollisionCircleRec(
            powerup_orb.position,
            powerup_orb.radius,
            player1_react))
        {
            powerup_collect(
                &powerup_system,
                0,
                powerup_orb.type,
                powerup_players,
                &powerup_ball);

            powerup_orb.active = false;
            powerup_orb.spawn_timer = POWERUP_RESPAWN_TIME;
        }
        else if (CheckCollisionCircleRec(
            powerup_orb.position,
            powerup_orb.radius,
            player2_react))
        {
            powerup_collect(
                &powerup_system,
                1,
                powerup_orb.type,
                powerup_players,
                &powerup_ball);

            powerup_orb.active = false;
            powerup_orb.spawn_timer = POWERUP_RESPAWN_TIME;
        }
    }

    // Ball movement
    ball_position.x += ball_direction.x;
    ball_position.y += ball_direction.y;

    // Ball collisions with player
    p1.colliding = CheckCollisionCircleRec(
        ball_position, BALLRADIUS,
        (Rectangle) 
        {
            p1.position.x,
            p1.position.y,
            player_size.x,
            powerup_players[0].size
        });

    p2.colliding = CheckCollisionCircleRec(
        ball_position, BALLRADIUS,
        (Rectangle) 
        {
            p2.position.x,
            p2.position.y,
            player_size.x,
            powerup_players[1].size
        });

    if (p1.colliding) 
    {
        play_sound_with_cooldown(player_beep, &last_player_beep_time);

        ball_relative_y = ball_position.y -
            (p1.position.y + powerup_players[0].size / 2);

        bounce_angle = ball_relative_y * MAX_BOUNCE_ANGLE /
            (powerup_players[0].size / 2);

        ball_direction.x = cosf(bounce_angle) * ball_speed;
        ball_direction.y = sinf(bounce_angle) * ball_speed;

        ball_position.x = p1.position.x + player_size.x + BALLRADIUS;

    } 
    else if (p2.colliding) 
    {
        play_sound_with_cooldown(player_beep, &last_player_beep_time);

        ball_relative_y = ball_position.y -
            (p2.position.y + powerup_players[1].size / 2);

        bounce_angle = ball_relative_y * MAX_BOUNCE_ANGLE /
            (powerup_players[1].size / 2);

        ball_direction.x = -cosf(bounce_angle) * ball_speed;
        ball_direction.y = sinf(bounce_angle) * ball_speed;

        ball_position.x = p2.position.x - BALLRADIUS;
    }


    // Check walls collision for score
    if (ball_position.x >= (GetScreenWidth() - BALLRADIUS)) 
    {
        ++p1.score;
        ball_position = (Vector2) 
        {
            GetScreenWidth()/2.0f,
            GetScreenHeight()/2.0f
        };

        ball_speed = DEFAULT_BALL_SPEED;
        init_ball_direction(&ball_direction, 3*PI/4 + GetRandomValue(0, 1)*PI/2);

        reset_player_positions();

        if (p1.score >= 3) 
        {
            screen = screen_game_over;
        } 
        else 
        {
            screen = screen_point;
            pause_frames = POINT_WAIT_FRAME;
        }

    } 
    else if (ball_position.x <= BALLRADIUS) 
    {
        ++p2.score;
        ball_position = (Vector2) 
            {
                GetScreenWidth()/2.0f,
                GetScreenHeight()/2.0f
            };

        ball_speed = DEFAULT_BALL_SPEED;
        init_ball_direction(&ball_direction, -PI/4 + GetRandomValue(0, 1)*PI/2);

        reset_player_positions();

        if (p2.score >= 3) 
        {
            screen = screen_game_over;
        } 
        else 
        {
            screen = screen_point;
            pause_frames = POINT_WAIT_FRAME;
        }
    }

    // Check walls collision for bouncing
    if ((ball_position.y >= (GetScreenHeight() - BALLRADIUS)) || (ball_position.y <= BALLRADIUS)) 
    {
        play_sound_with_cooldown(wall_beep, &last_wall_beep_time);
        ball_direction.y *= -1.0f;
    }

    // Increase speed periodically
    if (frames_counter%SPEED_INCREASE_INTERVAL == 0) 
    {
        ball_speed += 1.0f;
    }
}

/*
Purpose: Draws the gameplay screen, including the players, ball,
    scoreboard, power-up orb, pause label, and debug information.
Parameters: None.
Return value: None.
*/
void draw_game_screen()
{
    int screen_width = GetScreenWidth();
    int screen_height = GetScreenHeight();

    // Black background
    ClearBackground(BLACK);

    // Player labels
    const char *player1_label = "PLAYER 1";
    const char *player2_label = "PLAYER 2";

    int player_label_size = (int)(screen_height * 0.04f);

    if (player_label_size < 18)
        player_label_size = 18;

    if (player_label_size > 40)
        player_label_size = 40;

    DrawText(player1_label, 18, 14, player_label_size, WHITE);

    DrawText(player2_label, screen_width - MeasureText(player2_label, player_label_size) - 18,
        14, player_label_size, WHITE);


    // Scoreboard
    const char *score1 = TextFormat("%d", p1.score);
    const char *score2 = TextFormat("%d", p2.score);

    int score_size = 40;
    int vs_size = 45;

    DrawText(score1, screen_width / 2 - 110 - MeasureText(score1, score_size) / 2,
        10, score_size, WHITE);

    DrawText("VS", screen_width / 2 - MeasureText("VS", vs_size) / 2,
        10, vs_size, WHITE);

    DrawText(score2, screen_width / 2 + 110 - MeasureText(score2, score_size) / 2,
        10, score_size, WHITE);

    // Dotted center divider
    int center_x = screen_width / 2;

    for (int y = 67; y < screen_height - 80; y += 7)
    {
        DrawCircle(center_x, y, 1.5f, WHITE);
    }

    // Drawing ball
    DrawCircleV(ball_position, BALLRADIUS, Fade(WHITE, powerup_ball.alpha));

    // Draw power-up orb
    if (powerup_orb.active)
    {
        Color orb_color = WHITE;
        const char *orb_symbol = "?";

        switch (powerup_orb.type)
        {
            case speed_up:
                orb_color = SKYBLUE;
                orb_symbol = "S";
                break;

            case ghost_ball:
                orb_color = PURPLE;
                orb_symbol = "G";
                break;

            case extended_racket:
                orb_color = GREEN;
                orb_symbol = "E";
                break;

            case slow_down:
                orb_color = ORANGE;
                orb_symbol = "D";
                break;

            case invert_controls:
                orb_color = RED;
                orb_symbol = "I";
                break;

            case freeze:
                orb_color = BLUE;
                orb_symbol = "F";
                break;

            default:
                break;
        }

        DrawCircleV(powerup_orb.position, powerup_orb.radius, orb_color); 

        int symbol_size = 14;
        int symbol_width = MeasureText(orb_symbol, symbol_size);

        DrawText(orb_symbol,
            (int)powerup_orb.position.x - symbol_width / 2,
            (int)powerup_orb.position.y - symbol_size / 2,
            symbol_size, WHITE);
    }


    // Drawing players / paddles
    DrawRectangle(
        p1.position.x,
        p1.position.y,
        player_size.x,
        powerup_players[0].size,
        WHITE);

    DrawRectangle(
        p2.position.x,
        p2.position.y,
        player_size.x,
        powerup_players[1].size,
        WHITE);

    // Pause label
    const char *pause_label = "PAUSE ||";
    int pause_size = 12;

    DrawText(pause_label,
        screen_width / 2 - MeasureText(pause_label, pause_size) / 2,
        screen_height - 64, pause_size, WHITE);

    // Drawing debug
    if (show_debug)
    {
        DrawFPS(10, 30);
        DrawText(TextFormat("%.3f ms", GetFrameTime() * 1000.0f),10, 50, 20, RAYWHITE);
    }
}