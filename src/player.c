#include <math.h>
#include "player.h"

#define PI 3.14159265358979323846

/* ------------------------------------------------------------------
 * player_init
 * ------------------------------------------------------------------ */
void player_init(Player *player) {
    player->x = CANNON_X;
    player->y = CANNON_Y;
    player->angle_deg = -90.0; /* pointing straight up */
    player->current_color = bubble_random_color();
    player->next_color = bubble_random_color();
}

void player_aim(Player *player, double target_x, double target_y) {
    double dx = target_x - player->x;
    double dy = target_y - player->y;

    /* Never let the target be "at or below" the cannon - otherwise
     * the player could aim straight down. We force dy to be at least
     * a little negative (negative y = upward on screen). */
    if (dy > -20.0) dy = -20.0;

    double angle_rad = atan2(dy, dx);
    double angle_deg = angle_rad * 180.0 / PI;

    if (angle_deg < CANNON_MIN_ANGLE_DEG) angle_deg = CANNON_MIN_ANGLE_DEG;
    if (angle_deg > CANNON_MAX_ANGLE_DEG) angle_deg = CANNON_MAX_ANGLE_DEG;

    player->angle_deg = angle_deg;
}

/* ------------------------------------------------------------------
 * player_shoot
 * Builds a MovingBubble that starts right at the tip of the cannon
 * barrel (so it visually looks like it came out of the cannon) and
 * travels along the aim direction at a fixed speed.
 * ------------------------------------------------------------------ */
void player_shoot(Player *player, MovingBubble *out_bubble) {
    double angle_rad = player->angle_deg * PI / 180.0;
    double dir_x = cos(angle_rad);
    double dir_y = sin(angle_rad);

    out_bubble->x = player->x + dir_x * CANNON_LENGTH;
    out_bubble->y = player->y + dir_y * CANNON_LENGTH;
    out_bubble->vx = dir_x * SHOOT_SPEED;
    out_bubble->vy = dir_y * SHOOT_SPEED;
    out_bubble->color = player->current_color;
    out_bubble->active = 1;

    /* Cycle the loaded bubbles: what was "next" becomes "current",
     * and we draw a brand new random color for "next". */
    player->current_color = player->next_color;
    player->next_color = bubble_random_color();
}
