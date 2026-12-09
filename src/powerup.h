#ifndef UNPREDICTABALL_POWERUP_H
#define UNPREDICTABALL_POWERUP_H

#include "raylib.h"

typedef enum {
    speed_up,
    ghost_ball,
    extended_racket,
    slow_down,
    invert_controls,
    freeze,
    powerup_count
} POWERUP_TYPE;

typedef struct {
    float base_speed;
    float base_size;
    float speed;
    float size;
    int invert_controls;
    int frozen;
} POWERUP_PLAYER;

typedef struct {
    float base_alpha;
    float alpha;
} POWERUP_BALL;

typedef struct {
    float remaining[2][powerup_count];
} POWERUP_SYSTEM;

typedef struct {
    Vector2 position;
    float radius;
    POWERUP_TYPE type;
    bool active;
    float spawn_timer;
} POWERUP_ORB;

#define POWERUP_DURATION 6.0f
#define POWERUP_RESPAWN_TIME 5.0f
#define POWERUP_ORB_RADIUS 12.0f

void powerup_init(POWERUP_SYSTEM *system, POWERUP_PLAYER players[2], POWERUP_BALL *ball);

POWERUP_TYPE powerup_collect(
    POWERUP_SYSTEM *system,
    int collector,
    POWERUP_TYPE type,
    POWERUP_PLAYER players[2],
    POWERUP_BALL *ball
);

void powerup_update(
    POWERUP_SYSTEM *system,
    float delta_seconds,
    POWERUP_PLAYER players[2],
    POWERUP_BALL *ball
);

void powerup_orb_init(POWERUP_ORB *orb);
void powerup_orb_spawn(POWERUP_ORB *orb);
void powerup_orb_update(POWERUP_ORB *orb, float delta_seconds);

#endif