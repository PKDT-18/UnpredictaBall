#include "utils.h"

int text_centerx(const char *text, int fontsize)
{
    return GetScreenWidth()/2 - MeasureText(text, fontsize)/2;
}

int text_centery(int fontsize)
{
    return GetScreenHeight()/2 - fontsize/2;
}

void init_ball_direction(Vector2 *speed, float angle)
{
    speed->x = cosf(angle)*ball_speed;
    speed->y = sinf(angle)*ball_speed;
}

void center_player_y(PLAYER *player)
{
    player->position.y = GetScreenHeight()/2 - player_size.y/2;
}