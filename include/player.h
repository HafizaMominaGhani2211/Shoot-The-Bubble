#ifndef PLAYER_H
#define PLAYER_H

#include "constants.h"
#include "bubble.h"

typedef struct {
    double x, y;            /* fixed pixel position of the cannon base */
    double angle_deg;       /* current aim angle in degrees            */
    BubbleColor current_color; /* bubble sitting in the cannon, ready to fire */
    BubbleColor next_color;    /* bubble that will load after this shot fires */
} Player;

void player_init(Player *player);

void player_aim(Player *player, double target_x, double target_y);

void player_shoot(Player *player, MovingBubble *out_bubble);

#endif /* PLAYER_H */
