#include <stddef.h>
#include "menu.h"
#include "constants.h"

#define BTN_W 240.0
#define BTN_H 60.0
#define BTN_X ((WINDOW_WIDTH - BTN_W) / 2.0)

/* ------------------------------------------------------------------
 * Screen layouts
 * ------------------------------------------------------------------ */

void menu_start_buttons(Button *play, Button *exit_btn) {
    play->x = BTN_X;      play->y = 460; play->w = BTN_W; play->h = BTN_H; play->label = "PLAY";
    exit_btn->x = BTN_X;  exit_btn->y = 540; exit_btn->w = BTN_W; exit_btn->h = BTN_H; exit_btn->label = "EXIT";
}

void menu_pause_buttons(Button *resume, Button *restart, Button *exit_btn) {
    resume->x = BTN_X;    resume->y = 380;  resume->w = BTN_W; resume->h = BTN_H; resume->label = "RESUME";
    restart->x = BTN_X;   restart->y = 460; restart->w = BTN_W; restart->h = BTN_H; restart->label = "RESTART";
    exit_btn->x = BTN_X;  exit_btn->y = 540; exit_btn->w = BTN_W; exit_btn->h = BTN_H; exit_btn->label = "EXIT";
}

void menu_end_buttons(Button *restart, Button *exit_btn) {
    restart->x = BTN_X;   restart->y = 460; restart->w = BTN_W; restart->h = BTN_H; restart->label = "RESTART";
    exit_btn->x = BTN_X;  exit_btn->y = 540; exit_btn->w = BTN_W; exit_btn->h = BTN_H; exit_btn->label = "EXIT";
}

/* ------------------------------------------------------------------
 * menu_point_in_button
 * A rectangle "contains" a point if the point's x is between the
 * rectangle's left and right edges, AND its y is between the top and
 * bottom edges. Both conditions must hold - that's what && checks.
 * ------------------------------------------------------------------ */
int menu_point_in_button(const Button *b, double x, double y) {
    return x >= b->x && x <= b->x + b->w &&
           y >= b->y && y <= b->y + b->h;
}

/* ------------------------------------------------------------------
 * menu_handle_click
 * ------------------------------------------------------------------ */
void menu_handle_click(Game *game, double x, double y, int *out_should_exit) {
    *out_should_exit = 0;

    switch (game->state) {
        case STATE_MENU: {
            Button play, exit_btn;
            menu_start_buttons(&play, &exit_btn);
            if (menu_point_in_button(&play, x, y)) {
                game_restart(game); /* sets state to STATE_PLAYING */
            } else if (menu_point_in_button(&exit_btn, x, y)) {
                *out_should_exit = 1;
            }
            break;
        }

        case STATE_PAUSED: {
            Button resume, restart, exit_btn;
            menu_pause_buttons(&resume, &restart, &exit_btn);
            if (menu_point_in_button(&resume, x, y)) {
                game->state = STATE_PLAYING;
            } else if (menu_point_in_button(&restart, x, y)) {
                game_restart(game);
            } else if (menu_point_in_button(&exit_btn, x, y)) {
                *out_should_exit = 1;
            }
            break;
        }

        case STATE_WIN:
        case STATE_LOSE: {
            Button restart, exit_btn;
            menu_end_buttons(&restart, &exit_btn);
            if (menu_point_in_button(&restart, x, y)) {
                game_restart(game);
            } else if (menu_point_in_button(&exit_btn, x, y)) {
                *out_should_exit = 1;
            }
            break;
        }

        case STATE_PLAYING:
        default:
            /* Nothing to do - gameplay clicks (shooting) are handled
             * separately in main.c, not through the menu system. */
            break;
    }
}

/* ------------------------------------------------------------------
 * menu_toggle_pause
 * ------------------------------------------------------------------ */
void menu_toggle_pause(Game *game) {
    if (game->state == STATE_PLAYING) {
        game->state = STATE_PAUSED;
    } else if (game->state == STATE_PAUSED) {
        game->state = STATE_PLAYING;
    }
    /* If we're in MENU, WIN, or LOSE, pausing doesn't make sense - do nothing. */
}
