#include "powerup.h"
#include <stdlib.h>

static void apply_effects(
    const POWERUP_SYSTEM *system,
    POWERUP_PLAYER players[2],
    POWERUP_BALL *ball
)
{
    int i;
    int ghost_active = 0;

    for (i = 0; i < 2; ++i)
    {
        players[i].speed = players[i].base_speed;

        if (system->remaining[i][speed_up] > 0.0f)
            players[i].speed *= 1.5f;

        if (system->remaining[i][slow_down] > 0.0f)
            players[i].speed *= 0.5f;

        players[i].size = players[i].base_size;

        if (system->remaining[i][extended_racket] > 0.0f)
            players[i].size *= 1.5f;

        players[i].invert_controls =
            system->remaining[i][invert_controls] > 0.0f;

        players[i].frozen =
            system->remaining[i][freeze] > 0.0f;

        if (system->remaining[i][ghost_ball] > 0.0f)
            ghost_active = 1;
    }

    if (ball != NULL)
        ball->alpha = ghost_active ? ball->base_alpha * 0.35f : ball->base_alpha;
}

void powerup_init(
    POWERUP_SYSTEM *system,
    POWERUP_PLAYER players[2],
    POWERUP_BALL *ball
)
{
    int player;
    int type;

    if (system == NULL || players == NULL)
        return;

    for (player = 0; player < 2; ++player)
    {
        for (type = 0; type < powerup_count; ++type)
        {
            system->remaining[player][type] = 0.0f;
        }
    }

    apply_effects(system, players, ball);
}

POWERUP_TYPE powerup_collect(
    POWERUP_SYSTEM *system,
    int collector,
    POWERUP_TYPE type,
    POWERUP_PLAYER players[2],
    POWERUP_BALL *ball
)
{
    int target;

    if (system == NULL || players == NULL ||
        collector < 0 || collector > 1 ||
        type < 0 || type >= powerup_count)
    {
        return powerup_count;
    }

    target = (
        type == slow_down ||
        type == invert_controls ||
        type == freeze
    ) ? 1 - collector : collector;

    system->remaining[target][type] = POWERUP_DURATION;

    apply_effects(system, players, ball);

    return type;
}

void powerup_update(
    POWERUP_SYSTEM *system,
    float delta_seconds,
    POWERUP_PLAYER players[2],
    POWERUP_BALL *ball
)
{
    int player;
    int type;

    if (system == NULL || players == NULL || delta_seconds <= 0.0f)
        return;

    for (player = 0; player < 2; ++player)
    {
        for (type = 0; type < powerup_count; ++type)
        {
            float *time_left = &system->remaining[player][type];

            if (*time_left > 0.0f)
            {
                *time_left -= delta_seconds;

                if (*time_left < 0.0f)
                    *time_left = 0.0f;
            }
        }
    }

    apply_effects(system, players, ball);

}
void powerup_orb_init(POWERUP_ORB *orb)
{
    if (orb == NULL)
        return;

    orb->position = (Vector2){0, 0};
    orb->radius = POWERUP_ORB_RADIUS;
    orb->type = powerup_count;
    orb->active = false;
    orb->spawn_timer = 0.0f;
}

void powerup_orb_spawn(POWERUP_ORB *orb)
{
    if (orb == NULL)
        return;

    // Choose a random power-up
    orb->type = (POWERUP_TYPE)GetRandomValue(0, powerup_count - 1);

    // Keep the orb away from the court edges
    orb->position.x = GetRandomValue(
        GetScreenWidth() / 4,
        3 * GetScreenWidth() / 4
    );

    orb->position.y = GetRandomValue(
        50,
        GetScreenHeight() - 50
    );

    orb->active = true;
    orb->spawn_timer = 0.0f;
}

void powerup_orb_update(POWERUP_ORB *orb, float delta_seconds)
{
    if (orb == NULL || orb->active)
        return;

    if (orb->spawn_timer > 0.0f)
    {
        orb->spawn_timer -= delta_seconds;

        if (orb->spawn_timer <= 0.0f)
        {
            orb->spawn_timer = 0.0f;
            powerup_orb_spawn(orb);
        }
    }
}