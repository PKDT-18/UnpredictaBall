#include "../game.h"

static float bounceAngle, ballRelativeY;

void update_gamescreen()
{
    ++frames_counter;


    if (
            IsKeyPressed(KEY_ESCAPE) ||
            IsGamepadButtonPressed(0, GAMEPAD_BUTTON_MIDDLE_RIGHT) ||
            (mode == mode_2players && IsGamepadButtonPressed(1, GAMEPAD_BUTTON_MIDDLE_RIGHT))
            ) {
        screen = screen_pause;
        return;
    }

    if (IsKeyPressed(KEY_F3)) show_debug = !show_debug;

    float deltaTime = GetFrameTime();

    powerup_orb_update(&powerup_orb, deltaTime);

    powerup_update(
    &powerup_system,
    deltaTime,
    powerup_players,
    &powerup_ball
    );
    
    // Player movement
    float centerX = GetScreenWidth() / 2.0f;
    int invert1 = powerup_players[0].invert_controls ? -1 : 1;
    int invert2 = powerup_players[1].invert_controls ? -1 : 1;

    // PLAYER 1: WASD controls
    if (!powerup_players[0].frozen) {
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
    if (!powerup_players[1].frozen) {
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

    if (p1.position.x + playerSize.x > centerX)
        p1.position.x = centerX - playerSize.x;

    // PLAYER 2 boundaries: right half
    if (p2.position.x < centerX)
        p2.position.x = centerX;

    if (p2.position.x + playerSize.x > GetScreenWidth())
        p2.position.x = GetScreenWidth() - playerSize.x;

    // Keep racket centers consistent when size changes
    static float previousSize1 = 70.0f;
    static float previousSize2 = 70.0f;

    float currentSize1 = powerup_players[0].size;
    float currentSize2 = powerup_players[1].size;

    p1.position.y -= (currentSize1 - previousSize1) / 2.0f;
    p2.position.y -= (currentSize2 - previousSize2) / 2.0f;

    previousSize1 = currentSize1;
    previousSize2 = currentSize2;

    // Vertical boundaries for both players
    if (p1.position.y < 0)
        p1.position.y = 0;

    if (p1.position.y + currentSize1 > GetScreenHeight())
        p1.position.y = GetScreenHeight() - currentSize1;

    if (p2.position.y < 0)
        p2.position.y = 0;

    if (p2.position.y + currentSize2 > GetScreenHeight())
        p2.position.y = GetScreenHeight() - currentSize2;

#ifdef PLATFORM_WEB
    if (IsGestureDetected(GESTURE_HOLD) ||
        IsGestureDetected(GESTURE_DRAG))
    {
        p1.position.y = GetTouchPosition(0).y - playerSize.y / 2;
    }
#endif

// Check power-up orb collision
if (powerup_orb.active)
{
    Rectangle player1Rect = {
    p1.position.x,
    p1.position.y,
    playerSize.x,
    powerup_players[0].size
};

Rectangle player2Rect = {
    p2.position.x,
    p2.position.y,
    playerSize.x,
    powerup_players[1].size
};

    if (CheckCollisionCircleRec(
        powerup_orb.position,
        powerup_orb.radius,
        player1Rect))
    {
        powerup_collect(
            &powerup_system,
            0,
            powerup_orb.type,
            powerup_players,
            &powerup_ball
        );

        powerup_orb.active = false;
        powerup_orb.spawn_timer = POWERUP_RESPAWN_TIME;
    }
    else if (CheckCollisionCircleRec(
        powerup_orb.position,
        powerup_orb.radius,
        player2Rect))
    {
        powerup_collect(
            &powerup_system,
            1,
            powerup_orb.type,
            powerup_players,
            &powerup_ball
        );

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
    (Rectangle) {
        p1.position.x,
        p1.position.y,
        playerSize.x,
        powerup_players[0].size
    }
);

p2.colliding = CheckCollisionCircleRec(
    ball_position, BALLRADIUS,
    (Rectangle) {
        p2.position.x,
        p2.position.y,
        playerSize.x,
        powerup_players[1].size
    }
);

if (p1.colliding) {
    PlaySound(player_beep);

    ballRelativeY = ball_position.y -
        (p1.position.y + powerup_players[0].size / 2);

    bounceAngle = ballRelativeY * MAX_BOUNCE_ANGLE /
        (powerup_players[0].size / 2);

    ball_direction.x = cosf(bounceAngle) * ball_speed;
    ball_direction.y = sinf(bounceAngle) * ball_speed;

    ball_position.x = p1.position.x + playerSize.x + BALLRADIUS;

} else if (p2.colliding) {
    PlaySound(player_beep);

    ballRelativeY = ball_position.y -
        (p2.position.y + powerup_players[1].size / 2);

    bounceAngle = ballRelativeY * MAX_BOUNCE_ANGLE /
        (powerup_players[1].size / 2);

    ball_direction.x = -cosf(bounceAngle) * ball_speed;
    ball_direction.y = sinf(bounceAngle) * ball_speed;

    ball_position.x = p2.position.x - BALLRADIUS;
}


    // Check walls collision for score
        if (ball_position.x >= (GetScreenWidth() - BALLRADIUS)) {
        ++p1.score;
        ball_position = (Vector2) {
            GetScreenWidth()/2.0f,
            GetScreenHeight()/2.0f
        };

        ball_speed = DEFAULT_BALL_SPEED;
        init_ball_direction(&ball_direction, 3*PI/4 + GetRandomValue(0, 1)*PI/2);

        center_player_y(&p1);
        center_player_y(&p2);

        if (p1.score >= 3) {
            screen = SCREEN_game_over;
        } else {
            screen = screen_point;
            pause_frames = POINT_WAIT_FRAME;
        }

        } else if (ball_position.x <= BALLRADIUS) {
        ++p2.score;
        ball_position = (Vector2) {
            GetScreenWidth()/2.0f,
            GetScreenHeight()/2.0f
        };

        ball_speed = DEFAULT_BALL_SPEED;
        init_ball_direction(&ball_direction, -PI/4 + GetRandomValue(0, 1)*PI/2);

        center_player_y(&p1);
        center_player_y(&p2);

        if (p2.score >= 3) {
            screen = SCREEN_game_over;
        } else {
            screen = screen_point;
            pause_frames = POINT_WAIT_FRAME;
        }
    }

    // Check walls collision for bouncing
    if ((ball_position.y >= (GetScreenHeight() - BALLRADIUS)) || (ball_position.y <= BALLRADIUS)) {
        PlaySound(wall_beep);
        ball_direction.y *= -1.0f;
    }

    // Increase speed periodically
    if (frames_counter%SPEED_INCREASE_INTERVAL == 0) {
        ball_speed += 1.0f;
    }
}


void draw_gamescreen()
{
    int screenWidth = GetScreenWidth();
    int screenHeight = GetScreenHeight();

    // Black background
    ClearBackground(BLACK);


    // Player labels
    const char *player1Label = "PLAYER 1";
    const char *player2Label = "PLAYER 2";

    int playerLabelSize = (int)(screenHeight * 0.04f);

    if (playerLabelSize < 18)
        playerLabelSize = 18;

    if (playerLabelSize > 40)
        playerLabelSize = 40;

    DrawText(
        player1Label,
        18, 14,
        playerLabelSize,
        WHITE
    );

    DrawText(
        player2Label,
        screenWidth - MeasureText(player2Label, playerLabelSize) - 18,
        14,
        playerLabelSize,
        WHITE
    );


    // Scoreboard
    const char *score1 = TextFormat("%d", p1.score);
    const char *score2 = TextFormat("%d", p2.score);

    int scoreSize = 40;
    int vsSize = 45;

    DrawText(
        score1,
        screenWidth / 2 - 110 - MeasureText(score1, scoreSize) / 2,
        10,
        scoreSize,
        WHITE
    );

    DrawText(
        "VS",
        screenWidth / 2 - MeasureText("VS", vsSize) / 2,
        10,
        vsSize,
        WHITE
    );

    DrawText(
        score2,
        screenWidth / 2 + 110 - MeasureText(score2, scoreSize) / 2,
        10,
        scoreSize,
        WHITE
    );

    // Dotted center divider
    int centerX = screenWidth / 2;

    for (int y = 67; y < screenHeight - 80; y += 7)
    {
        DrawCircle(centerX, y, 1.5f, WHITE);
    }

    // Drawing ball
    DrawCircleV(ball_position, BALLRADIUS, Fade(WHITE, powerup_ball.alpha));

    // Draw power-up orb
    if (powerup_orb.active)
    {
    Color orbColor = WHITE;
    const char *orbSymbol = "?";

    switch (powerup_orb.type)
    {
        case speed_up:
            orbColor = SKYBLUE;
            orbSymbol = "S";
            break;

        case ghost_ball:
            orbColor = PURPLE;
            orbSymbol = "G";
            break;

        case extended_racket:
            orbColor = GREEN;
            orbSymbol = "E";
            break;

        case slow_down:
            orbColor = ORANGE;
            orbSymbol = "D";
            break;

        case invert_controls:
            orbColor = RED;
            orbSymbol = "I";
            break;

        case freeze:
            orbColor = BLUE;
            orbSymbol = "F";
            break;

        default:
            break;
    }

    DrawCircleV(
        powerup_orb.position,
        powerup_orb.radius,
        orbColor
    );

    int symbolSize = 14;
    int symbolWidth = MeasureText(orbSymbol, symbolSize);

    DrawText(
        orbSymbol,
        (int)powerup_orb.position.x - symbolWidth / 2,
        (int)powerup_orb.position.y - symbolSize / 2,
        symbolSize,
        WHITE
    );
    }


    // Drawing players / paddles
    DrawRectangle(
        p1.position.x,
        p1.position.y,
        playerSize.x,
        powerup_players[0].size,
        WHITE
    );

    DrawRectangle(
        p2.position.x,
        p2.position.y,
        playerSize.x,
        powerup_players[1].size,
        WHITE
    );

    // Pause label
    const char *pauseLabel = "PAUSE ||";
    int pauseSize = 12;

    DrawText(
        pauseLabel,
        screenWidth / 2 - MeasureText(pauseLabel, pauseSize) / 2,
        screenHeight - 64,
        pauseSize,
        WHITE
    );

    // Drawing debug
    if (show_debug)
    {
        DrawFPS(10, 30);
        DrawText(
            TextFormat("%.3f ms", GetFrameTime() * 1000.0f),
            10, 50, 20, RAYWHITE
        );
    }
}