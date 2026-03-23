#include "snake.h"
#include <stdlib.h>
#include <time.h>
#include <unistd.h>
#include <ncurses.h>

game_info game = {.over = 0, .score = 0};
snake_part head;
snake_part *tail;
int rows, cols;
int next_x, next_y;
int part_count;
int delay = 150000;
int speed_tier = 50;
int paused = 0;

int main(void)
{
    srand(time(NULL));
    initscr();
    curs_set(0);
    keypad(stdscr, 1);
    cbreak();
    timeout(10);

    head.dir_current = right;
    part_count = 1;

    start_color();
    init_pair(1, COLOR_RED, COLOR_BLACK);
    init_pair(2, COLOR_GREEN, COLOR_BLACK);
    init_pair(3, COLOR_CYAN, COLOR_BLACK);
    init_pair(4, COLOR_YELLOW, COLOR_BLACK);
    init_pair(5, COLOR_MAGENTA, COLOR_BLACK);

    getmaxyx(stdscr, rows, cols);
    game.height += rows < 20 ? rows : 20;
    game.width += rows < 20 ? rows + 50 : 70;
    if (cols < game.width) game.width = cols;
    int start_y = (rows - game.height) / 2;
    int start_x = (cols - game.width) / 2;
    refresh();

    head.y = game.height / 2;
    head.x = game.width / 2;

    spawn_fruit();

    while (!game.over) {
        handle_input();
        if (paused) {
            pause_game(start_x, start_y);
            continue;
        }
        grow_snake();
        move_snake();
        increase_speed();
        detect_collision();
        draw_screen(start_x, start_y);
        if (game.over) show_game_over();
    }

    free_snake();
    endwin();
    return 0;
}