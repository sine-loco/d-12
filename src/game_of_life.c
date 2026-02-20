
#include <stdio.h>
#include <stdlib.h>
#include <ncurses.h>

#include "common.h"
#include "display.h"
#include "input.h"



int count_neighbors(int current[HEIGHT][WIDTH], int y, int x) {
    // fixme
}

void compute_next_gen(int current[HEIGHT][WIDTH], int next[HEIGHT][WIDTH]) {
    // fixme
}

void copy_current(int source[HEIGHT][WIDTH], int dest[HEIGHT][WIDTH]) {
    // fixme
}


void generate_random_state(int current[HEIGHT][WIDTH]) {
    // fixme
}





int main() {
    int current[HEIGHT][WIDTH];
    int next[HEIGHT][WIDTH];
    long delay = 100000;
    int exit_flag = 0;

    // Пытаемся считать из stdin, если данных нет — генерируем рандом
    if (read_initial_state(current) != 0) {
        generate_random_state(current);
    }

    do {
        draw_current(current);                  // Отрисовка текущего поколения
        compute_next_gen(current, next);        // Расчет следующего поколения
        copy_current(next, current);            // Обновление основного массива
        exit_flag = read_keys_ingame(&delay);   // Опрос клавиш управления
        usleep(delay);                          // Задержка между кадрами
    } while (!exit_flag);

    return 0;
}
