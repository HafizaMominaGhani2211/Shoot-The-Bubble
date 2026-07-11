#include <math.h>
#include "collision.h"
#include "queue.h"

void collision_check_walls(MovingBubble *bubble) {
    if (bubble->x - BUBBLE_RADIUS <= 0) {
        bubble->x = BUBBLE_RADIUS;
        bubble->vx = -bubble->vx;
    } else if (bubble->x + BUBBLE_RADIUS >= WINDOW_WIDTH) {
        bubble->x = WINDOW_WIDTH - BUBBLE_RADIUS;
        bubble->vx = -bubble->vx;
    }
}

int collision_check_ceiling(MovingBubble *bubble) {
    return (bubble->y - BUBBLE_RADIUS <= GRID_OFFSET_Y) ? 1 : 0;
}

int collision_check_grid(MovingBubble *bubble, Grid grid) {
    double diameter_sq = (double)BUBBLE_DIAMETER * (double)BUBBLE_DIAMETER;

    for (int row = 0; row < GRID_ROWS; row++) {
        for (int col = 0; col < GRID_COLS; col++) {
            if (!grid[row][col].occupied) continue;

            double cell_x, cell_y;
            bubble_grid_to_pixel(row, col, &cell_x, &cell_y);

            double dx = cell_x - bubble->x;
            double dy = cell_y - bubble->y;
            double dist_sq = dx * dx + dy * dy;

            if (dist_sq <= diameter_sq) {
                return 1;
            }
        }
    }
    return 0;
}

int collision_find_snap_cell(MovingBubble *bubble, Grid grid, int *out_row, int *out_col) {
    int row, col;
    if (!bubble_pixel_to_grid(bubble->x, bubble->y, &row, &col)) {
        return 0;
    }

    if (!grid[row][col].occupied) {
        *out_row = row;
        *out_col = col;
        return 1;
    }

    /* The landing cell is already taken - search its neighborhood. */
    int visited[GRID_ROWS][GRID_COLS];
    for (int r = 0; r < GRID_ROWS; r++)
        for (int c = 0; c < GRID_COLS; c++)
            visited[r][c] = 0;

    Queue q;
    queue_init(&q);
    visited[row][col] = 1;
    queue_push(&q, row, col);

    int found = 0;

    while (!queue_is_empty(&q) && !found) {
        int r, c;
        queue_pop(&q, &r, &c);

        int nrows[6], ncols[6];
        int n = bubble_get_neighbors(r, c, nrows, ncols);

        for (int i = 0; i < n && !found; i++) {
            int nr = nrows[i], nc = ncols[i];
            if (visited[nr][nc]) continue;
            visited[nr][nc] = 1;

            if (!grid[nr][nc].occupied) {
                *out_row = nr;
                *out_col = nc;
                found = 1;
            } else {
                queue_push(&q, nr, nc);
            }
        }
    }

    queue_destroy(&q); /* always clean up, even if we found nothing */
    return found;
}
