#include <stdlib.h>
#include "game.h"
#include "collision.h"
#include "scoring.h"
#include "queue.h"

/*1. Effect spawning helpers */

static void spawn_pop_effect(Game *game, double x, double y, BubbleColor color) {
    for (int i = 0; i < MAX_POP_EFFECTS; i++) {
        if (!game->pops[i].active) {
            game->pops[i].x = x;
            game->pops[i].y = y;
            game->pops[i].color = color;
            game->pops[i].timer = POP_EFFECT_DURATION;
            game->pops[i].active = 1;
            return;
        }
    }
    /* Array full (would need 100+ simultaneous pops) - safe to skip
     * the visual flourish; the actual game logic already happened. */
}

static void spawn_falling_bubble(Game *game, double x, double y, BubbleColor color) {
    for (int i = 0; i < MAX_FALLING; i++) {
        if (!game->falling[i].active) {
            game->falling[i].x = x;
            game->falling[i].y = y;
            game->falling[i].vy = 0.0;
            game->falling[i].color = color;
            game->falling[i].active = 1;
            return;
        }
    }
}

/*2. DFS color-match ("flood fill") */

static void dfs_collect_same_color(Grid grid, int row, int col, BubbleColor color,
                                    int visited[GRID_ROWS][GRID_COLS],
                                    int *out_rows, int *out_cols, int *count) {
    /* Base cases: stop recursing if... */
    if (row < 0 || row >= GRID_ROWS || col < 0 || col >= GRID_COLS) return; /* off the grid   */
    if (visited[row][col]) return;                                         /* already visited */
    if (!grid[row][col].occupied) return;                                  /* empty cell       */
    if (grid[row][col].color != color) return;                             /* different color  */

    /* This cell belongs to the cluster - record it. */
    visited[row][col] = 1;
    out_rows[*count] = row;
    out_cols[*count] = col;
    (*count)++;

    int nrows[6], ncols[6];
    int n = bubble_get_neighbors(row, col, nrows, ncols);
    for (int i = 0; i < n; i++) {
        dfs_collect_same_color(grid, nrows[i], ncols[i], color, visited, out_rows, out_cols, count);
    }
}

/*3. BFS floating-bubble detection*/

static void bfs_mark_connected_to_ceiling(Grid grid, int visited[GRID_ROWS][GRID_COLS]) {
    for (int r = 0; r < GRID_ROWS; r++)
        for (int c = 0; c < GRID_COLS; c++)
            visited[r][c] = 0;

    Queue q;
    queue_init(&q);

    /* Seed: every occupied bubble touching the ceiling is, by
     * definition, connected to it. */
    for (int col = 0; col < GRID_COLS; col++) {
        if (grid[0][col].occupied) {
            visited[0][col] = 1;
            queue_push(&q, 0, col);
        }
    }

    while (!queue_is_empty(&q)) {
        int r, c;
        queue_pop(&q, &r, &c);

        int nrows[6], ncols[6];
        int n = bubble_get_neighbors(r, c, nrows, ncols);
        for (int i = 0; i < n; i++) {
            int nr = nrows[i], nc = ncols[i];
            if (!visited[nr][nc] && grid[nr][nc].occupied) {
                visited[nr][nc] = 1;
                queue_push(&q, nr, nc);
            }
        }
    }

    queue_destroy(&q);
}

static void detect_and_drop_floating(Game *game) {
    int visited[GRID_ROWS][GRID_COLS];
    bfs_mark_connected_to_ceiling(game->grid, visited);

    int removed = 0;
    for (int r = 0; r < GRID_ROWS; r++) {
        for (int c = 0; c < GRID_COLS; c++) {
            if (game->grid[r][c].occupied && !visited[r][c]) {
                double x, y;
                bubble_grid_to_pixel(r, c, &x, &y);
                spawn_falling_bubble(game, x, y, game->grid[r][c].color);
                game->grid[r][c].occupied = 0;
                removed++;
            }
        }
    }

    /* Requirement #9: disconnected bubbles falling ALSO score points. */
    game->score += scoring_calculate(removed);
}

/*4. Win / lose checks */

static void check_win_condition(Game *game) {
    if (bubble_grid_count_occupied(game->grid) == 0) {
        game->state = STATE_WIN;
    }
}

static void check_lose_condition(Game *game) {
    for (int row = LOSE_ROW_LIMIT; row < GRID_ROWS; row++) {
        for (int col = 0; col < GRID_COLS; col++) {
            if (game->grid[row][col].occupied) {
                game->state = STATE_LOSE;
                return;
            }
        }
    }
}

/*5. What happens when the flying bubble lands*/

static void remove_cluster_and_score(Game *game, int *rows, int *cols, int count) {
    for (int i = 0; i < count; i++) {
        double x, y;
        bubble_grid_to_pixel(rows[i], cols[i], &x, &y);
        spawn_pop_effect(game, x, y, game->grid[rows[i]][cols[i]].color);
        game->grid[rows[i]][cols[i]].occupied = 0;
    }
    game->score += scoring_calculate(count);
}

static void handle_landing(Game *game, int row, int col) {
    /* Attach the bubble to the grid at its snapped position. */
    game->grid[row][col].occupied = 1;
    game->grid[row][col].color = game->moving.color;
    game->moving.active = 0;

    /* Run the DFS flood-fill from the newly landed bubble. */
    int visited[GRID_ROWS][GRID_COLS];
    for (int r = 0; r < GRID_ROWS; r++)
        for (int c = 0; c < GRID_COLS; c++)
            visited[r][c] = 0;

    static int rows_out[GRID_ROWS * GRID_COLS];
    static int cols_out[GRID_ROWS * GRID_COLS];
    int count = 0;

    dfs_collect_same_color(game->grid, row, col, game->grid[row][col].color,
                            visited, rows_out, cols_out, &count);

    if (count >= MIN_MATCH_SIZE) {
        /* Requirement #4: 3+ same-color neighbors pop and score. */
        remove_cluster_and_score(game, rows_out, cols_out, count);
        /* Requirement #9: popping might have cut off other bubbles
         * from the ceiling - find and drop them too. */
        detect_and_drop_floating(game);
    }
    /* If count < MIN_MATCH_SIZE, requirement #5 applies: the bubble
     * simply stays attached where it snapped - nothing more to do. */

    check_win_condition(game);
    if (game->state != STATE_WIN) {
        check_lose_condition(game);
    }
}

/*6. Public API (declared in game.h) */

void game_restart(Game *game) {
    bubble_grid_init(game->grid, INITIAL_FILLED_ROWS);
    player_init(&game->player);

    game->moving.active = 0;
    game->score = 0;
    game->state = STATE_PLAYING;

    for (int i = 0; i < MAX_FALLING; i++) game->falling[i].active = 0;
    for (int i = 0; i < MAX_POP_EFFECTS; i++) game->pops[i].active = 0;
}

void game_init(Game *game) {
    game_restart(game);
    game->state = STATE_MENU; /* show the start menu before playing begins */
}

void game_update(Game *game, double dt) {
    /* Animations keep running no matter what state we're in, so an
     * in-progress pop/fall finishes smoothly instead of freezing the
     * instant a win/lose is triggered. */
    for (int i = 0; i < MAX_FALLING; i++) {
        if (!game->falling[i].active) continue;
        game->falling[i].vy += FALL_GRAVITY * dt;
        game->falling[i].y += game->falling[i].vy * dt;
        if (game->falling[i].y - BUBBLE_RADIUS > WINDOW_HEIGHT) {
            game->falling[i].active = 0;
        }
    }
    for (int i = 0; i < MAX_POP_EFFECTS; i++) {
        if (!game->pops[i].active) continue;
        game->pops[i].timer -= dt;
        if (game->pops[i].timer <= 0.0) game->pops[i].active = 0;
    }

    if (game->state != STATE_PLAYING) return;

    if (game->moving.active) {
        game->moving.x += game->moving.vx * dt;
        game->moving.y += game->moving.vy * dt;

        collision_check_walls(&game->moving);

        if (collision_check_ceiling(&game->moving) || collision_check_grid(&game->moving, game->grid)) {
            int row, col;
            if (collision_find_snap_cell(&game->moving, game->grid, &row, &col)) {
                handle_landing(game, row, col);
            } else {
                /* Extremely unlikely fallback: grid was completely
                 * full with no reachable empty cell. Just drop the
                 * bubble rather than let it fly forever. */
                game->moving.active = 0;
            }
        }
    }
}

void game_aim(Game *game, double mouse_x, double mouse_y) {
    if (game->state != STATE_PLAYING) return;
    player_aim(&game->player, mouse_x, mouse_y);
}

void game_shoot(Game *game) {
    if (game->state != STATE_PLAYING) return;
    if (game->moving.active) return; /* one bubble in the air at a time */
    player_shoot(&game->player, &game->moving);
}
