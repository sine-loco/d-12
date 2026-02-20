
#include <stdio.h>
#include <stdlib.h>
#include <ncurses.h>
#include <unistd.h>
#include <time.h>

#include "common.h"
#include "display.h"
#include "input.h"



int count_neighbors(int current[HEIGHT][WIDTH], int y, int x) {
    int count = 0;
    for (int i = -1; i <= 1; i++) {
        for (int j = -1; j <= 1; j++) {
            if (i == 0 && j == 0) continue;
            int ny = (y + i + HEIGHT) % HEIGHT;
            int nx = (x + j + WIDTH) % WIDTH;
            if (current[ny][nx]) count++;
        }
    }
    return count;
}

void compute_next_gen(int current[HEIGHT][WIDTH], int next[HEIGHT][WIDTH]) {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            int neighbors = count_neighbors(current, i, j);
            if (current[i][j]) {
                next[i][j] = (neighbors == 2 || neighbors == 3);
            } else {
                next[i][j] = (neighbors == 3);
            }
        }
    }
}

void copy_current(int source[HEIGHT][WIDTH], int dest[HEIGHT][WIDTH]) {
    for (int i = 0; i < HEIGHT; i++)
        for (int j = 0; j < WIDTH; j++)
            dest[i][j] = source[i][j];
}

int load_initial_state(int current[HEIGHT][WIDTH]) {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            if (scanf("%d", &current[i][j]) != 1) return -1;
        }
    }
    return 0;
}

// Заполняет поле случайными живыми и мертвыми клетками
void generate_random_state(int current[HEIGHT][WIDTH]) {
    srand(time(NULL));
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            current[i][j] = rand() % 2; // 0 или 1
        }
    }
}





int main() {
    int current[HEIGHT][WIDTH];
    int next[HEIGHT][WIDTH];
    long delay = 100000;
    int exit_flag = 0;

    // Пытаемся считать из stdin, если данных нет — генерируем рандом
    if (load_initial_state(current) != 0) {
        generate_random_state(current);
    }

    // Переключаем ввод на терминал и настраиваем ncurses
    reset_stdin();
    init_visuals();

    // Основной игровой цикл
    do {
        draw_current(current);                  // Отрисовка текущего поколения
        compute_next_gen(current, next);        // Расчет следующего поколения
        copy_current(next, current);            // Обновление основного массива
        exit_flag = handle_input(&delay);       // Опрос клавиш управления
        usleep(delay);                          // Задержка между кадрами
    } while (!exit_flag);

    cleanup_visuals();                          // Возврат терминала в обычный режим
    return 0;
}
