
#include <stdio.h>
#include <stdlib.h>
#include <ncurses.h>
#include <unistd.h>
#include <time.h>

#define WIDTH 80
#define HEIGHT 25
#define STEP 10000
#define MIN_DELAY 10000
#define MAX_DELAY 500000

#define LIVE '@'
#define DEAD ' '

int count_neighbors(int board[HEIGHT][WIDTH], int y, int x) {
    int count = 0;
    for (int i = -1; i <= 1; i++) {
        for (int j = -1; j <= 1; j++) {
            if (i == 0 && j == 0) continue;
            int ny = (y + i + HEIGHT) % HEIGHT;
            int nx = (x + j + WIDTH) % WIDTH;
            if (board[ny][nx]) count++;
        }
    }
    return count;
}

void compute_next_gen(int board[HEIGHT][WIDTH], int next_board[HEIGHT][WIDTH]) {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            int neighbors = count_neighbors(board, i, j);
            if (board[i][j]) {
                next_board[i][j] = (neighbors == 2 || neighbors == 3);
            } else {
                next_board[i][j] = (neighbors == 3);
            }
        }
    }
}

void copy_board(int source[HEIGHT][WIDTH], int dest[HEIGHT][WIDTH]) {
    for (int i = 0; i < HEIGHT; i++)
        for (int j = 0; j < WIDTH; j++)
            dest[i][j] = source[i][j];
}

int load_initial_state(int board[HEIGHT][WIDTH]) {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            if (scanf("%d", &board[i][j]) != 1) return -1;
        }
    }
    return 0;
}

// Заполняет поле случайными живыми и мертвыми клетками
void generate_random_state(int board[HEIGHT][WIDTH]) {
    srand(time(NULL));
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            board[i][j] = rand() % 2; // 0 или 1
        }
    }
}

void reset_stdin() {
    freopen("/dev/tty", "r", stdin);
}

void init_visuals() {
    initscr();
    noecho();
    curs_set(0);
    nodelay(stdscr, TRUE);
}

void draw_board(int board[HEIGHT][WIDTH]) {
    clear();
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            mvaddch(i, j, board[i][j] ? LIVE : DEAD);
        }
    }
    refresh();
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

void cleanup_visuals() {
    endwin();
}

int main() {
    int board[HEIGHT][WIDTH];
    int next_board[HEIGHT][WIDTH];
    long delay = 100000;
    int exit_flag = 0;

    // Пытаемся считать из stdin, если данных нет — генерируем рандом
    if (load_initial_state(board) != 0) {
        generate_random_state(board);
    }

    // Переключаем ввод на терминал и настраиваем ncurses
    reset_stdin();
    init_visuals();

    // Основной игровой цикл
    do {
        draw_board(board);                      // Отрисовка текущего поколения
        compute_next_gen(board, next_board);    // Расчет следующего поколения
        copy_board(next_board, board);          // Обновление основного массива
        exit_flag = handle_input(&delay);       // Опрос клавиш управления
        usleep(delay);                          // Задержка между кадрами
    } while (!exit_flag);

    cleanup_visuals();                          // Возврат терминала в обычный режим
    return 0;
}
