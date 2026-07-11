#ifndef RENDERING_H
#define RENDERING_H

#include "s2d.h"
#include "game.h"
#include "menu.h"

#define FONT_PATH "assets/fonts/PressStart2P-Regular.ttf"

typedef struct {
    S2D_Text *score_label;
    S2D_Text *next_label;
    S2D_Text *controls_hint;

    S2D_Text *title;
    S2D_Text *subtitle;

    S2D_Text *btn_play;
    S2D_Text *btn_exit;
    S2D_Text *btn_resume;
    S2D_Text *btn_restart;

    S2D_Text *paused_label;
    S2D_Text *win_label;
    S2D_Text *lose_label;
    S2D_Text *final_score_label;
} UIText;

/* Load every font/text object once, at program startup. */
void rendering_load_text(UIText *ui);

/* Free every text object once, at program shutdown. */
void rendering_free_text(UIText *ui);

/* Draws the entire live gameplay scene: background, lose line, grid
 * of bubbles, falling/popping animations, the cannon, its aim guide,
 * any bubble currently in flight, and the score HUD. */
void rendering_draw_playing(Game *game, UIText *ui);

/* Overlay screens. Each takes the current mouse position so buttons
 * can highlight when hovered. */
void rendering_draw_start_screen(UIText *ui, double mouse_x, double mouse_y);
void rendering_draw_pause_screen(Game *game, UIText *ui, double mouse_x, double mouse_y);
void rendering_draw_end_screen(Game *game, UIText *ui, double mouse_x, double mouse_y);

#endif /* RENDERING_H */
