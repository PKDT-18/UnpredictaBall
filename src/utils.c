#include "utils.h"

int text_center_x(const char *text, int fontsize)
{
    return GetScreenWidth()/2 - MeasureText(text, fontsize)/2;
}

int text_center_y(int fontsize)
{
    return GetScreenHeight()/2 - fontsize/2;
}

void init_ball_direction(Vector2 *speed, float angle)
{
    speed->x = cosf(angle)*ball_speed;
    speed->y = sinf(angle)*ball_speed;
}

void center_player_y(Player *player)
{
    player->position.y = GetScreenHeight()/2 - playerSize.y/2;
}