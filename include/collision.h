#ifndef COLLISION_H
#define COLLISION_H

#include "bubble.h"

void collision_check_walls(MovingBubble *bubble);

int collision_check_ceiling(MovingBubble *bubble);

int collision_check_grid(MovingBubble *bubble, Grid grid);

int collision_find_snap_cell(MovingBubble *bubble, Grid grid, int *out_row, int *out_col);

#endif /* COLLISION_H */
