#ifndef SNAKE_H
#define SNAKE_H

#include <ncurses.h>

typedef enum { left, right, up, down } dir;

typedef struct snake_part {
    int y;
    int x;
    struct snake_part *next;
    dir dir_current;
} snake_part;

typedef struct game_info {
    int fruit_y;
    int fruit_x;
    int over;
    int score;
    int height;
    int width;
} game_info;

extern game_info game;
extern snake_part head;
extern snake_part *tail;
extern int rows, cols;
extern int next_x, next_y;
extern int part_count;
extern int delay;
extern int speed_tier;
extern int paused;

void spawn_fruit(void);
void handle_input(void);
void move_snake(void);
void grow_snake(void);
void increase_speed(void);
void detect_collision(void);
void draw_screen(int start_x, int start_y);
void free_snake(void);
void pause_game(int start_x, int start_y);
void show_game_over(void);

#endif