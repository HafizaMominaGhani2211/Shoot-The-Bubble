#ifndef CONSTANTS_H
#define CONSTANTS_H

/* ---------- Window ---------- */
#define WINDOW_WIDTH   800
#define WINDOW_HEIGHT  900
#define WINDOW_TITLE   "Shoot The Bubble"

/* ---------- Bubble grid (the "hex grid") ---------- */
#define GRID_ROWS        12   /* how many rows of bubbles fit on screen   */
#define GRID_COLS        12   /* how many columns of bubbles per row     */
#define BUBBLE_RADIUS    30   /* radius in pixels of one bubble           */
#define BUBBLE_DIAMETER  (BUBBLE_RADIUS * 2)
#define ROW_HEIGHT       52
#define GRID_OFFSET_X    40
#define GRID_OFFSET_Y    60
#define LOSE_ROW_LIMIT   (GRID_ROWS - 3)

/* How many rows are filled with bubbles when a new game starts. */
#define INITIAL_FILLED_ROWS 5

/* A cluster of same-color bubbles must be at least this big to pop. */
#define MIN_MATCH_SIZE   3

/* ---------- Cannon / Player ---------- */
#define CANNON_X          (WINDOW_WIDTH / 2)
#define CANNON_Y          (WINDOW_HEIGHT - 90)
#define CANNON_LENGTH     55
#define CANNON_MIN_ANGLE_DEG  -170.0  /* left-most aim angle  */
#define CANNON_MAX_ANGLE_DEG  -10.0   /* right-most aim angle */

/* ---------- Shooting bubble ---------- */
#define SHOOT_SPEED       650.0  /* pixels per second */

/* ---------- Scoring ---------- */
#define SCORE_PER_BUBBLE  10

/* ---------- Animations ---------- */
#define MAX_FALLING       100
#define FALL_GRAVITY      1400.0

#define MAX_POP_EFFECTS   100
#define POP_EFFECT_DURATION 0.25

/* ---------- Colors available for bubbles ---------- */
/* We use an enum instead of raw numbers so the code reads
 * "COLOR_RED" instead of a meaningless "2". This is a core DSA/C
 * idea: give names to a fixed set of choices. */
typedef enum {
    COLOR_RED = 0,
    COLOR_GREEN,
    COLOR_BLUE,
    COLOR_YELLOW,
    COLOR_PURPLE,
    COLOR_ORANGE,
    COLOR_COUNT   /* NOT a real color - just tells us how many colors exist */
} BubbleColor;

/* ---------- Game states ---------- */
typedef enum {
    STATE_MENU = 0,
    STATE_PLAYING,
    STATE_PAUSED,
    STATE_WIN,
    STATE_LOSE
} GameState;

#endif /* CONSTANTS_H */
