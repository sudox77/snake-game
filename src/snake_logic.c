#include "snake.h"
#include <stdlib.h>
#include <unistd.h>
#include <ncurses.h>

void spawn_fruit(void)
{
state1:
    game.fruit_y = rand() % (game.height - 2) + 1;
    game.fruit_x = rand() % (game.width - 2) + 1;
    for (snake_part *tmp = &head; tmp; tmp = tmp->next)
        if (tmp->y == game.fruit_y && tmp->x == game.fruit_x) goto state1;
}

void handle_input(void)
{
    int ch = getch();
    if (ch == 'p') paused = 1;
    if (ch == KEY_RIGHT && head.dir_current != left) head.dir_current = right;
    else if (ch == KEY_LEFT && head.dir_current != right) head.dir_current = left;
    else if (ch == KEY_UP && head.dir_current != down) head.dir_current = up;
    else if (ch == KEY_DOWN && head.dir_current != up) head.dir_current = down;
}

void move_snake(void)
{
    int temp_y, temp_x;
    dir prev_dir, temp_dir;
    next_x = head.x;
    next_y = head.y;

    if (head.dir_current == right) head.x++;
    else if (head.dir_current == left) head.x--;
    else if (head.dir_current == up) head.y--;
    else if (head.dir_current == down) head.y++;

    prev_dir = head.dir_current;
    for (snake_part *tmp = head.next; tmp; tmp = tmp->next) {
        temp_y = tmp->y;
        temp_x = tmp->x;
        temp_dir = tmp->dir_current;
        tmp->y = next_y;
        tmp->x = next_x;
        tmp->dir_current = prev_dir;
        next_y = temp_y;
        next_x = temp_x;
        prev_dir = temp_dir;
    }
}

void grow_snake(void)
{
    if (head.y == game.fruit_y && head.x == game.fruit_x) {
        snake_part *new_part = malloc(sizeof(snake_part));
        if (!new_part) return;
        new_part->next = NULL;
        if (part_count == 1) {
            new_part->dir_current = head.dir_current;
            head.next = new_part;
            tail = new_part;
        } else {
            new_part->dir_current = tail->dir_current;
            tail->next = new_part;
            tail = new_part;
        }
        spawn_fruit();
        game.score += 10;
        part_count++;
    }
}

void detect_collision(void)
{
    if (head.y == 0 || head.y == game.height-1 || head.x == 0 || head.x == game.width-1)
        game.over = 1;

    for (snake_part *tmp = head.next; tmp; tmp = tmp->next)
        if (tmp->y == head.y && tmp->x == head.x)
            game.over = 1;
}

void increase_speed(void)
{
    if (game.score == speed_tier && delay > 50000) {
        delay -= 5000;
        speed_tier += 50;
    }
}

void free_snake(void)
{
    snake_part *tmp = NULL;
    snake_part *cur = head.next;
    while (cur) {
        tmp = cur;
        cur = cur->next;
        free(tmp);
    }
}

void pause_game(int start_x __attribute__((unused)), int start_y __attribute__((unused)))
{
    int highlight = 0;
    const char *options[2] = {"Resume", "Quit"};

    while (paused) {
        werase(stdscr);
        wattron(stdscr, COLOR_PAIR(3));
        box(stdscr, 0, 0);
        wattroff(stdscr, COLOR_PAIR(3));

        mvprintw(rows/2 - 2, (cols-6)/2, "PAUSED");
        for (int i = 0; i < 2; i++) {
            if (i == highlight) attron(A_REVERSE);
            mvprintw(rows/2 + i, (cols-10)/2, "%s", options[i]);
            attroff(A_REVERSE);
        }
        refresh();

        int ch = getch();
        if (ch == KEY_UP) highlight = (highlight + 1) % 2;
        else if (ch == KEY_DOWN) highlight = (highlight + 1) % 2;
        else if (ch == '\n' || ch == KEY_ENTER) {
            if (highlight == 0) paused = 0;
            else if (highlight == 1) { game.over = 1; paused = 0; }
        }
    }
}

void show_game_over(void)
{
    werase(stdscr);
    wattron(stdscr, COLOR_PAIR(5));
    mvprintw(rows/2, (cols-9)/2, "GAME OVER");
    mvprintw(rows/2+1, (cols-14)/2, "Your Score: %i", game.score);
    wattroff(stdscr, COLOR_PAIR(5));
    refresh();
    sleep(3);
}