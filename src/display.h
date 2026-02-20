#include "common.h"

#ifndef DISPLAY_H
#define DISPLAY_H

#define LIVE '@'
#define DEAD ' '

void init_visuals();
void cleanup_visuals();
void draw_current(int board[HEIGHT][WIDTH]);

#endif