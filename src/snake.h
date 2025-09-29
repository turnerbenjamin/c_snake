#ifndef SNAKE_H
#define SNAKE_H

#include "game_grid.h"

typedef struct SnakeNode {
    struct SnakeNode *next;
    uint16_t pos;
} SnakeNode;

typedef struct Snake {
    SnakeNode *head;
    Direction dir;
    uint16_t len;
} Snake;

typedef struct SnakeUpdateResult {
    bool did_eat_apple;
    bool did_die;
} SnakeUpdateResult;

bool snake_init(Snake **snake, GameGridCell cells[]);
void snake_handle_dir_input(Snake *s, GameGridCell cells[], const Direction d,
                            SnakeUpdateResult *r);
void snake_update(Snake *s, GameGridCell cells[], SnakeUpdateResult *r);
void snake_destroy(Snake **snake);

#endif
