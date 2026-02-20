#include <ncurses.h>
#include <stdlib.h>
#include <stdio.h>

#include "common.h"
#include "input.h"

void reset_stdin() {
    freopen("/dev/tty", "r", stdin);
}


int read_controls(long *delay) {
    int ret_val = 0;
    int ch = getch();
    if (ch == 'a' || ch == 'A') {
        if (*delay > MIN_DELAY) {
            *delay -= STEP;
        }
    } else if (ch == 'z' || ch == 'Z') {
        if (*delay < MAX_DELAY) {
            *delay += STEP;
        }
    } else if (ch == ' ') {
        ret_val = 1;
    }
    return ret_val;
}

int read_initial_matrix(int current[HEIGHT][WIDTH]) {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            if (scanf("%d", &current[i][j]) != 1) {
                return -1;
            }
        }
    }
    return 0;
}