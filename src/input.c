#include <ncurses.h>
#include <stdlib.h>
#include <stdio.h>

#include "input.h"

void reset_stdin() {
    freopen("/dev/tty", "r", stdin);
}


int handle_input(long *delay) {
    int ch = getch();
    if (ch == 'a' || ch == 'A') {
        if (*delay > MIN_DELAY) *delay -= STEP;
    } else if (ch == 'z' || ch == 'Z') {
        if (*delay < MAX_DELAY) *delay += STEP;
    } else if (ch == ' ') {
        return 1;
    }
    return 0;
}