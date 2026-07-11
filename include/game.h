#ifndef GAME_H
#define GAME_H

#include "constants.h"
#include "bubble.h"
#include "player.h"

typedef struct {
    double x, y;
    double vy;         /* falling speed, grows over time due to gravity */
    BubbleColor color;
    int active;
} FallingBubble;

/* A brief shrinking/fading flash left behind by a popped bubble. */
typedef struct {
    double x, y;
    BubbleColor color;
    double timer;      /* counts down from POP_EFFECT_DURATION to 0   */
    int active;
} PopEffect;

typedef struct {
    Grid grid;
    Player player;
    MovingBubble moving;
    GameState state;
    int score;

    FallingBubble falling[MAX_FALLING];
    PopEffect pops[MAX_POP_EFFECTS];
} Game;

/* ---- Lifecycle ---- */
void game_init(Game *game);     /* called once, when the program starts   */
void game_restart(Game *game);  /* called again every time "Restart" is hit */

/* ---- Per-frame update ---- */
/* `dt` is "delta time": how many seconds passed since the last frame.
 * Using dt (instead of assuming a fixed frame rate) means the bubble
 * moves at the same real-world speed whether the game runs at 30fps
 * or 144fps - essential for smooth, correct motion. */
void game_update(Game *game, double dt);

/* ---- Input ---- */
void game_aim(Game *game, double mouse_x, double mouse_y);
void game_shoot(Game *game);

#endif /* GAME_H */
