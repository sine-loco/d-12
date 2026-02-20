#include <ncurses.h>
#include <unistd.h>

#include "common.h"
#include "display.h"

void cleanup_visuals() {
    endwin();
}

void draw_current(int current[HEIGHT][WIDTH]) {
    clear();
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            mvaddch(i, j, current[i][j] ? LIVE : DEAD);
        }
    }
    refresh();
}

void init_visuals() {
    initscr();
    noecho();
    curs_set(0);
    nodelay(stdscr, TRUE);
}