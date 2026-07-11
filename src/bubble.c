#include <stdlib.h>
#include <math.h>
#include "bubble.h"

void bubble_grid_init(Grid grid, int filled_rows) {
    for (int row = 0; row < GRID_ROWS; row++) {
        for (int col = 0; col < GRID_COLS; col++) {
            if (row < filled_rows) {
                grid[row][col].occupied = 1;
                grid[row][col].color = bubble_random_color();
            } else {
                grid[row][col].occupied = 0;
                grid[row][col].color = COLOR_RED; /* unused, but defined */
            }
        }
    }
}

int bubble_grid_count_occupied(Grid grid) {
    int count = 0;
    for (int row = 0; row < GRID_ROWS; row++) {
        for (int col = 0; col < GRID_COLS; col++) {
            if (grid[row][col].occupied) count++;
        }
    }
    return count;
}

void bubble_grid_to_pixel(int row, int col, double *out_x, double *out_y) {
    double shift = (row % 2 == 1) ? BUBBLE_RADIUS : 0.0;
    *out_x = GRID_OFFSET_X + col * BUBBLE_DIAMETER + BUBBLE_RADIUS + shift;
    *out_y = GRID_OFFSET_Y + row * ROW_HEIGHT + BUBBLE_RADIUS;
}

int bubble_pixel_to_grid(double x, double y, int *out_row, int *out_col) {
    int best_row = -1, best_col = -1;
    double best_dist_sq = 1e18;

    int approx_row = (int)round((y - GRID_OFFSET_Y - BUBBLE_RADIUS) / (double)ROW_HEIGHT);

    for (int row = approx_row - 1; row <= approx_row + 1; row++) {
        if (row < 0 || row >= GRID_ROWS) continue;

        double shift = (row % 2 == 1) ? BUBBLE_RADIUS : 0.0;
        int col = (int)round((x - GRID_OFFSET_X - BUBBLE_RADIUS - shift) / (double)BUBBLE_DIAMETER);

        for (int c = col - 1; c <= col + 1; c++) {
            if (c < 0 || c >= GRID_COLS) continue;

            double cell_x, cell_y;
            bubble_grid_to_pixel(row, c, &cell_x, &cell_y);
            double dx = cell_x - x;
            double dy = cell_y - y;
            double dist_sq = dx * dx + dy * dy;

            if (dist_sq < best_dist_sq) {
                best_dist_sq = dist_sq;
                best_row = row;
                best_col = c;
            }
        }
    }

    if (best_row == -1) return 0; /* nothing valid found (shouldn't normally happen) */

    *out_row = best_row;
    *out_col = best_col;
    return 1;
}

int bubble_get_neighbors(int row, int col, int *out_rows, int *out_cols) {
    /* {row_offset, col_offset} pairs for each of the 6 directions. */
    static const int even_offsets[6][2] = {
        {0, -1}, {0, 1}, {-1, -1}, {-1, 0}, {1, -1}, {1, 0}
    };
    static const int odd_offsets[6][2] = {
        {0, -1}, {0, 1}, {-1, 0}, {-1, 1}, {1, 0}, {1, 1}
    };

    const int (*offsets)[2] = (row % 2 == 0) ? even_offsets : odd_offsets;

    int count = 0;
    for (int i = 0; i < 6; i++) {
        int nr = row + offsets[i][0];
        int nc = col + offsets[i][1];
        if (nr >= 0 && nr < GRID_ROWS && nc >= 0 && nc < GRID_COLS) {
            out_rows[count] = nr;
            out_cols[count] = nc;
            count++;
        }
    }
    return count;
}

BubbleColor bubble_random_color(void) {
    return (BubbleColor)(rand() % COLOR_COUNT);
}

void bubble_color_to_rgb(BubbleColor color, double *r, double *g, double *b) {
    switch (color) {
        case COLOR_RED:    *r = 0.90; *g = 0.20; *b = 0.20; break;
        case COLOR_GREEN:  *r = 0.20; *g = 0.75; *b = 0.30; break;
        case COLOR_BLUE:   *r = 0.20; *g = 0.45; *b = 0.95; break;
        case COLOR_YELLOW: *r = 0.95; *g = 0.85; *b = 0.15; break;
        case COLOR_PURPLE: *r = 0.65; *g = 0.25; *b = 0.85; break;
        case COLOR_ORANGE: *r = 0.95; *g = 0.55; *b = 0.15; break;
        default:           *r = 1.0;  *g = 1.0;  *b = 1.0;  break;
    }
}
