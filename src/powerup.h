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
} PowerupType;

typedef struct {
    float base_speed;
    float base_size;
    float speed;
    float size;
    int invert_controls;
    int frozen;
} PowerupPlayer;

typedef struct {
    float base_alpha;
    float alpha;
} PowerupBall;

typedef struct {
    float remaining[2][powerup_count];
} PowerupSystem;

typedef struct {
    Vector2 position;
    float radius;
    PowerupType type;
    bool active;
    float spawn_timer;
} PowerupOrb;

#define POWERUP_DURATION 6.0f
#define POWERUP_RESPAWN_TIME 5.0f
#define POWERUP_ORB_RADIUS 12.0f

void Powerup_Init(PowerupSystem *system, PowerupPlayer players[2], PowerupBall *ball);

PowerupType powerup_collect(
    PowerupSystem *system,
    int collector,
    PowerupType type,
    PowerupPlayer players[2],
    PowerupBall *ball
);

void powerup_update(
    PowerupSystem *system,
    float delta_seconds,
    PowerupPlayer players[2],
    PowerupBall *ball
);

void powerup_orb_init(PowerupOrb *orb);
void powerup_orb_spawn(PowerupOrb *orb);
void powerup_orb_update(PowerupOrb *orb, float delta_seconds);

#endif