#ifndef MENU_H
#define MENU_H

#include "game.h"

typedef struct {
    double x, y, w, h;
    const char *label;
} Button;

void menu_start_buttons(Button *play, Button *exit_btn);
void menu_pause_buttons(Button *resume, Button *restart, Button *exit_btn);
void menu_end_buttons(Button *restart, Button *exit_btn); /* used for both WIN and LOSE */
int menu_point_in_button(const Button *b, double x, double y);
void menu_handle_click(Game *game, double x, double y, int *out_should_exit);
void menu_toggle_pause(Game *game);

#endif /* MENU_H */
