#include "utils.h"

int text_center_x(const char *text, int font_size)
{
    return GetScreenWidth()/2 - MeasureText(text, font_size)/2;
}

int text_center_y(int font_size)
{
    return GetScreenHeight()/2 - font_size/2;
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