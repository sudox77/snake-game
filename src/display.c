#include "snake.h"
#include <unistd.h>
#include <ncurses.h>

void draw_screen(int start_x __attribute__((unused)), int start_y __attribute__((unused)))
{
    werase(stdscr);
    wattron(stdscr, COLOR_PAIR(3));
    box(stdscr, 0, 0);
    wattroff(stdscr, COLOR_PAIR(3));

    attron(COLOR_PAIR(4));
    mvprintw(0, 2, "Score: %i", game.score);
    attroff(COLOR_PAIR(4));

    wattron(stdscr, COLOR_PAIR(2));
    for (snake_part *tmp = &head; tmp; tmp = tmp->next)
        mvprintw(tmp->y, tmp->x, "O");
    wattroff(stdscr, COLOR_PAIR(2));

    wattron(stdscr, COLOR_PAIR(1));
    mvprintw(game.fruit_y, game.fruit_x, "@");
    wattroff(stdscr, COLOR_PAIR(1));

    refresh();
    usleep(delay);
}