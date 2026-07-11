#ifndef BUBBLE_H
#define BUBBLE_H

#include "constants.h"

/* One bubble cell in the grid.
 * "occupied" tells us whether this cell actually has a bubble in it.
 * We keep occupied instead of using a special color value, because it
 * makes the code that reads it ("if (cell.occupied)") self-explanatory. */
typedef struct {
    BubbleColor color;
    int occupied;   /* 1 = has a bubble, 0 = empty cell */
} Bubble;

typedef struct {
    double x, y;       /* current pixel position of the bubble's center */
    double vx, vy;      /* velocity: pixels per second, in x and y      */
    BubbleColor color;
    int active;         /* 1 while flying through the air, else 0      */
} MovingBubble;

/* The whole playing field. Declared as a plain global-friendly type so
 * game.c can own exactly one instance of it. */
typedef Bubble Grid[GRID_ROWS][GRID_COLS];

/* ---- Grid lifecycle ---- */
void bubble_grid_init(Grid grid, int filled_rows);
int  bubble_grid_count_occupied(Grid grid);

/* ---- Coordinate conversion ---- */
void bubble_grid_to_pixel(int row, int col, double *out_x, double *out_y);
int  bubble_pixel_to_grid(double x, double y, int *out_row, int *out_col);

/* ---- Neighbors ---- */
int bubble_get_neighbors(int row, int col, int *out_rows, int *out_cols);

/* ---- Colors ---- */
BubbleColor bubble_random_color(void);
void bubble_color_to_rgb(BubbleColor color, double *r, double *g, double *b);

#endif /* BUBBLE_H */
