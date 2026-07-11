#include <stdio.h>
#include <string.h>
#include <stdlib.h> /* for srand() */
#include <time.h>   /* for time(), used to seed srand() */
#include <SDL2/SDL.h> /* for SDL_GetTicks(), used to compute delta time */
#include "s2d.h"
#include "constants.h"
#include "game.h"
#include "rendering.h"
#include "menu.h"
#include "sound.h"

/* ---- The entire program's state, in five variables ---- */
static Game g_game;
static UIText g_ui;
static SoundBank g_sound;
static S2D_Window *g_window;
static Uint32 g_last_ticks;
static double g_mouse_x = WINDOW_WIDTH / 2.0;
static double g_mouse_y = WINDOW_HEIGHT / 2.0;
static int g_music_started = 0;

static void update(void) {
    Uint32 now = SDL_GetTicks();
    double dt = (now - g_last_ticks) / 1000.0;
    g_last_ticks = now;

    if (dt > 0.1) dt = 0.1;
    if (dt < 0.0) dt = 0.0;

    int score_before = g_game.score;
    GameState state_before = g_game.state;

    game_update(&g_game, dt);

    if (g_game.score > score_before) {
        sound_play_pop(&g_sound);
    }
    if (state_before != STATE_WIN && g_game.state == STATE_WIN) {
        sound_play_win(&g_sound);
    }
    if (state_before != STATE_LOSE && g_game.state == STATE_LOSE) {
        sound_play_lose(&g_sound);
    }
}

static void render(void) {
    switch (g_game.state) {
        case STATE_MENU:
            rendering_draw_start_screen(&g_ui, g_mouse_x, g_mouse_y);
            break;
        case STATE_PLAYING:
            rendering_draw_playing(&g_game, &g_ui);
            break;
        case STATE_PAUSED:
            rendering_draw_pause_screen(&g_game, &g_ui, g_mouse_x, g_mouse_y);
            break;
        case STATE_WIN:
        case STATE_LOSE:
            rendering_draw_end_screen(&g_game, &g_ui, g_mouse_x, g_mouse_y);
            break;
    }
}

static void on_mouse(S2D_Event e) {
    if (e.type == S2D_MOUSE_MOVE) {
        g_mouse_x = e.x;
        g_mouse_y = e.y;
        game_aim(&g_game, g_mouse_x, g_mouse_y);
        return;
    }

    if (e.type == S2D_MOUSE_DOWN) {
        g_mouse_x = e.x;
        g_mouse_y = e.y;

        if (g_game.state == STATE_PLAYING) {
            int was_active = g_game.moving.active;
            game_shoot(&g_game);
            if (!was_active && g_game.moving.active) {
                sound_play_shoot(&g_sound);
            }
        } else {
            int should_exit = 0;
            menu_handle_click(&g_game, g_mouse_x, g_mouse_y, &should_exit);
            if (should_exit) {
                S2D_Close(g_window);
            }
        }
    }
}

/* ------------------------------------------------------------------
 * on_key
 * Escape (or P) toggles pause during play.
 * ------------------------------------------------------------------ */
static void on_key(S2D_Event e) {
    if (e.type != S2D_KEY_DOWN) return;

    if (strcmp(e.key, "Escape") == 0 || strcmp(e.key, "P") == 0) {
        menu_toggle_pause(&g_game);
    }
}

/* ------------------------------------------------------------------
 * main
 * ------------------------------------------------------------------ */
int main(void) {
    srand((unsigned int)time(NULL));

    game_init(&g_game);

    g_window = S2D_CreateWindow(WINDOW_TITLE, WINDOW_WIDTH, WINDOW_HEIGHT, update, render, 0);
    g_window->vsync = true;
    g_window->fps_cap = 60;
    g_window->on_key = on_key;
    g_window->on_mouse = on_mouse;

    rendering_load_text(&g_ui);
    sound_load(&g_sound);

    g_last_ticks = SDL_GetTicks();

    /* Start background music the first time we ever enter PLAYING
     * (i.e. as soon as the window opens, since game_init leaves us in
     * STATE_MENU - we still want music playing on the menu too). */
    if (!g_music_started) {
        sound_start_music(&g_sound);
        g_music_started = 1;
    }

    S2D_Show(g_window); /* blocks here until the window is closed */

    /* Cleanup: always free what you created, in roughly reverse order. */
    sound_free(&g_sound);
    rendering_free_text(&g_ui);
    S2D_FreeWindow(g_window);

    return 0;
}
