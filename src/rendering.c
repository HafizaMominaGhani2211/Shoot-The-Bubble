#include <math.h>
#include <stdio.h>
#include "rendering.h"

#define PI 3.14159265358979323846

static void draw_bubble_circle(double x, double y, double radius, BubbleColor color, double alpha) {
    double r, g, b;
    bubble_color_to_rgb(color, &r, &g, &b);
    S2D_DrawCircle((GLfloat)x, (GLfloat)y, (GLfloat)radius, 28, (GLfloat)r, (GLfloat)g, (GLfloat)b, (GLfloat)alpha);

    /* A small light "shine" highlight offset toward the upper-left
     * gives every bubble a glossy, 3D look instead of a flat disc. */
    double shine_r = radius * 0.35;
    double shine_x = x - radius * 0.35;
    double shine_y = y - radius * 0.35;
    S2D_DrawCircle((GLfloat)shine_x, (GLfloat)shine_y, (GLfloat)shine_r, 16, 1.0f, 1.0f, 1.0f, (GLfloat)(0.35 * alpha));
}

/* Centers an already-created S2D_Text inside a button rectangle and
 * draws the button: a filled rounded-looking rectangle (plain
 * rectangle - true rounded corners would need extra geometry we don't
 * need for this project), a border, and the label on top. `hovered`
 * brightens the button so the player gets visual feedback before
 * clicking. */
static void draw_button(const Button *b, S2D_Text *text, int hovered) {
    double base = hovered ? 0.55 : 0.40;
    /* Fill */
    S2D_DrawQuad(
        (GLfloat)b->x,         (GLfloat)b->y,         (GLfloat)base, (GLfloat)base, (GLfloat)(base + 0.15), 0.95f,
        (GLfloat)(b->x + b->w),(GLfloat)b->y,         (GLfloat)base, (GLfloat)base, (GLfloat)(base + 0.15), 0.95f,
        (GLfloat)(b->x + b->w),(GLfloat)(b->y + b->h),(GLfloat)base, (GLfloat)base, (GLfloat)(base + 0.15), 0.95f,
        (GLfloat)b->x,         (GLfloat)(b->y + b->h),(GLfloat)base, (GLfloat)base, (GLfloat)(base + 0.15), 0.95f
    );
    /* Border */
    S2D_DrawLine((GLfloat)b->x, (GLfloat)b->y, (GLfloat)(b->x + b->w), (GLfloat)b->y, 3,
                 1,1,1,0.9f, 1,1,1,0.9f, 1,1,1,0.9f, 1,1,1,0.9f);
    S2D_DrawLine((GLfloat)(b->x + b->w), (GLfloat)b->y, (GLfloat)(b->x + b->w), (GLfloat)(b->y + b->h), 3,
                 1,1,1,0.9f, 1,1,1,0.9f, 1,1,1,0.9f, 1,1,1,0.9f);
    S2D_DrawLine((GLfloat)(b->x + b->w), (GLfloat)(b->y + b->h), (GLfloat)b->x, (GLfloat)(b->y + b->h), 3,
                 1,1,1,0.9f, 1,1,1,0.9f, 1,1,1,0.9f, 1,1,1,0.9f);
    S2D_DrawLine((GLfloat)b->x, (GLfloat)(b->y + b->h), (GLfloat)b->x, (GLfloat)b->y, 3,
                 1,1,1,0.9f, 1,1,1,0.9f, 1,1,1,0.9f, 1,1,1,0.9f);

    if (text != NULL) {
        text->x = (int)(b->x + (b->w - text->width) / 2.0);
        text->y = (int)(b->y + (b->h - text->height) / 2.0);
        S2D_DrawText(text);
    }
}

/* ====================================================================
 * Text loading / freeing
 * ==================================================================== */

void rendering_load_text(UIText *ui) {
    ui->score_label       = S2D_CreateText(FONT_PATH, "Score: 0", 16);
    ui->next_label        = S2D_CreateText(FONT_PATH, "NEXT", 12);
    ui->controls_hint     = S2D_CreateText(FONT_PATH, "AIM: MOUSE   SHOOT: CLICK   PAUSE: ESC", 10);

    ui->title             = S2D_CreateText(FONT_PATH, "SHOOT THE BUBBLE", 28);
    ui->subtitle          = S2D_CreateText(FONT_PATH, "Match 3+ same colors to pop them!", 12);

    ui->btn_play          = S2D_CreateText(FONT_PATH, "PLAY", 18);
    ui->btn_exit          = S2D_CreateText(FONT_PATH, "EXIT", 18);
    ui->btn_resume        = S2D_CreateText(FONT_PATH, "RESUME", 18);
    ui->btn_restart       = S2D_CreateText(FONT_PATH, "RESTART", 18);

    ui->paused_label      = S2D_CreateText(FONT_PATH, "PAUSED", 26);
    ui->win_label         = S2D_CreateText(FONT_PATH, "YOU WIN!", 30);
    ui->lose_label        = S2D_CreateText(FONT_PATH, "GAME OVER", 30);
    ui->final_score_label = S2D_CreateText(FONT_PATH, "Score: 0", 16);
}

void rendering_free_text(UIText *ui) {
    S2D_FreeText(ui->score_label);
    S2D_FreeText(ui->next_label);
    S2D_FreeText(ui->controls_hint);
    S2D_FreeText(ui->title);
    S2D_FreeText(ui->subtitle);
    S2D_FreeText(ui->btn_play);
    S2D_FreeText(ui->btn_exit);
    S2D_FreeText(ui->btn_resume);
    S2D_FreeText(ui->btn_restart);
    S2D_FreeText(ui->paused_label);
    S2D_FreeText(ui->win_label);
    S2D_FreeText(ui->lose_label);
    S2D_FreeText(ui->final_score_label);
}

/* ====================================================================
 * Gameplay scene pieces (private helpers)
 * ==================================================================== */

static void draw_background(void) {
    /* One quad, four corners, four different colors = a smooth
     * top-to-bottom gradient in a single draw call. */
    S2D_DrawQuad(
        0, 0,                          0.55f, 0.75f, 0.95f, 1.0f,
        WINDOW_WIDTH, 0,               0.55f, 0.75f, 0.95f, 1.0f,
        WINDOW_WIDTH, WINDOW_HEIGHT,   0.12f, 0.18f, 0.35f, 1.0f,
        0, WINDOW_HEIGHT,              0.12f, 0.18f, 0.35f, 1.0f
    );
}

static void draw_lose_line(void) {
    double y = GRID_OFFSET_Y + LOSE_ROW_LIMIT * ROW_HEIGHT;
    /* Simulate a dashed line: several short segments with gaps. */
    for (double x = 0; x < WINDOW_WIDTH; x += 20) {
        S2D_DrawLine((GLfloat)x, (GLfloat)y, (GLfloat)(x + 10), (GLfloat)y, 3,
                     0.9f, 0.15f, 0.15f, 0.8f,  0.9f, 0.15f, 0.15f, 0.8f,
                     0.9f, 0.15f, 0.15f, 0.8f,  0.9f, 0.15f, 0.15f, 0.8f);
    }
}

static void draw_grid(Grid grid) {
    for (int row = 0; row < GRID_ROWS; row++) {
        for (int col = 0; col < GRID_COLS; col++) {
            if (!grid[row][col].occupied) continue;
            double x, y;
            bubble_grid_to_pixel(row, col, &x, &y);
            draw_bubble_circle(x, y, BUBBLE_RADIUS - 2, grid[row][col].color, 1.0);
        }
    }
}

static void draw_falling(Game *game) {
    for (int i = 0; i < MAX_FALLING; i++) {
        if (!game->falling[i].active) continue;
        draw_bubble_circle(game->falling[i].x, game->falling[i].y, BUBBLE_RADIUS - 2, game->falling[i].color, 1.0);
    }
}

static void draw_pops(Game *game) {
    for (int i = 0; i < MAX_POP_EFFECTS; i++) {
        if (!game->pops[i].active) continue;
        double t = 1.0 - (game->pops[i].timer / POP_EFFECT_DURATION); /* 0 -> 1 as it plays */
        double radius = BUBBLE_RADIUS * (1.0 + t * 0.8);
        double alpha = 1.0 - t;
        draw_bubble_circle(game->pops[i].x, game->pops[i].y, radius, game->pops[i].color, alpha);
    }
}

static void draw_aim_line(Player *player) {
    double angle_rad = player->angle_deg * PI / 180.0;
    double dir_x = cos(angle_rad);
    double dir_y = sin(angle_rad);

    double start_dist = CANNON_LENGTH + 15;
    double spacing = 22;
    int dots = 9;

    for (int i = 0; i < dots; i++) {
        double dist = start_dist + i * spacing;
        double x = player->x + dir_x * dist;
        double y = player->y + dir_y * dist;
        if (y < GRID_OFFSET_Y) break; /* stop drawing dots once we'd reach the grid area */
        S2D_DrawCircle((GLfloat)x, (GLfloat)y, 3.5f, 10, 1, 1, 1, 0.55f);
    }
}

static void draw_player(Player *player, UIText *ui) {
    double angle_rad = player->angle_deg * PI / 180.0;
    double dir_x = cos(angle_rad);
    double dir_y = sin(angle_rad);
    double tip_x = player->x + dir_x * CANNON_LENGTH;
    double tip_y = player->y + dir_y * CANNON_LENGTH;

    /* Barrel (thick line) */
    S2D_DrawLine((GLfloat)player->x, (GLfloat)player->y, (GLfloat)tip_x, (GLfloat)tip_y, 20,
                 0.25f, 0.25f, 0.30f, 1.0f,  0.25f, 0.25f, 0.30f, 1.0f,
                 0.25f, 0.25f, 0.30f, 1.0f,  0.25f, 0.25f, 0.30f, 1.0f);

    /* Base */
    S2D_DrawCircle((GLfloat)player->x, (GLfloat)player->y, 30, 24, 0.20f, 0.20f, 0.24f, 1.0f);

    /* Currently loaded bubble, sitting at the barrel tip */
    draw_bubble_circle(tip_x, tip_y, BUBBLE_RADIUS - 2, player->current_color, 1.0);

    /* "Next" bubble preview, tucked in the corner */
    double next_x = WINDOW_WIDTH - 55;
    double next_y = WINDOW_HEIGHT - 45;
    draw_bubble_circle(next_x, next_y, 18, player->next_color, 1.0);
    ui->next_label->x = (int)(next_x - ui->next_label->width / 2.0);
    ui->next_label->y = (int)(next_y - 40);
    S2D_DrawText(ui->next_label);
}

static void draw_moving_bubble(MovingBubble *bubble) {
    if (!bubble->active) return;
    draw_bubble_circle(bubble->x, bubble->y, BUBBLE_RADIUS - 2, bubble->color, 1.0);
}

static void draw_hud(Game *game, UIText *ui) {
    char buf[32];
    snprintf(buf, sizeof(buf), "Score: %d", game->score);
    S2D_SetText(ui->score_label, "%s", buf);
    ui->score_label->x = 20;
    ui->score_label->y = 15;
    S2D_DrawText(ui->score_label);

    ui->controls_hint->x = (int)((WINDOW_WIDTH - ui->controls_hint->width) / 2.0);
    ui->controls_hint->y = WINDOW_HEIGHT - 20;
    S2D_DrawText(ui->controls_hint);
}

static void draw_dim_overlay(void) {
    S2D_DrawQuad(
        0, 0,                        0, 0, 0, 0.55f,
        WINDOW_WIDTH, 0,             0, 0, 0, 0.55f,
        WINDOW_WIDTH, WINDOW_HEIGHT, 0, 0, 0, 0.55f,
        0, WINDOW_HEIGHT,            0, 0, 0, 0.55f
    );
}

/* ====================================================================
 * Public API (declared in rendering.h)
 * ==================================================================== */

void rendering_draw_playing(Game *game, UIText *ui) {
    draw_background();
    draw_lose_line();
    draw_grid(game->grid);
    draw_falling(game);
    draw_pops(game);
    draw_aim_line(&game->player);
    draw_player(&game->player, ui);
    draw_moving_bubble(&game->moving);
    draw_hud(game, ui);
}

void rendering_draw_start_screen(UIText *ui, double mouse_x, double mouse_y) {
    draw_background();

    ui->title->x = (int)((WINDOW_WIDTH - ui->title->width) / 2.0);
    ui->title->y = 220;
    S2D_DrawText(ui->title);

    ui->subtitle->x = (int)((WINDOW_WIDTH - ui->subtitle->width) / 2.0);
    ui->subtitle->y = 280;
    S2D_DrawText(ui->subtitle);

    Button play, exit_btn;
    menu_start_buttons(&play, &exit_btn);
    draw_button(&play, ui->btn_play, menu_point_in_button(&play, mouse_x, mouse_y));
    draw_button(&exit_btn, ui->btn_exit, menu_point_in_button(&exit_btn, mouse_x, mouse_y));
}

void rendering_draw_pause_screen(Game *game, UIText *ui, double mouse_x, double mouse_y) {
    /* Show the frozen gameplay behind the pause menu, dimmed. */
    rendering_draw_playing(game, ui);
    draw_dim_overlay();

    ui->paused_label->x = (int)((WINDOW_WIDTH - ui->paused_label->width) / 2.0);
    ui->paused_label->y = 260;
    S2D_DrawText(ui->paused_label);

    Button resume, restart, exit_btn;
    menu_pause_buttons(&resume, &restart, &exit_btn);
    draw_button(&resume, ui->btn_resume, menu_point_in_button(&resume, mouse_x, mouse_y));
    draw_button(&restart, ui->btn_restart, menu_point_in_button(&restart, mouse_x, mouse_y));
    draw_button(&exit_btn, ui->btn_exit, menu_point_in_button(&exit_btn, mouse_x, mouse_y));
}

void rendering_draw_end_screen(Game *game, UIText *ui, double mouse_x, double mouse_y) {
    draw_background();
    draw_grid(game->grid);

    draw_dim_overlay();

    int is_win = (game->state == STATE_WIN);
    S2D_Text *headline = is_win ? ui->win_label : ui->lose_label;
    headline->x = (int)((WINDOW_WIDTH - headline->width) / 2.0);
    headline->y = 260;
    S2D_DrawText(headline);

    char buf[32];
    snprintf(buf, sizeof(buf), "Score: %d", game->score);
    S2D_SetText(ui->final_score_label, "%s", buf);
    ui->final_score_label->x = (int)((WINDOW_WIDTH - ui->final_score_label->width) / 2.0);
    ui->final_score_label->y = 320;
    S2D_DrawText(ui->final_score_label);

    Button restart, exit_btn;
    menu_end_buttons(&restart, &exit_btn);
    draw_button(&restart, ui->btn_restart, menu_point_in_button(&restart, mouse_x, mouse_y));
    draw_button(&exit_btn, ui->btn_exit, menu_point_in_button(&exit_btn, mouse_x, mouse_y));
}
