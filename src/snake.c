#include "snake.h"
#include "config.h"
#include "game_grid.h"
#include "tiles.h"
#include <stdlib.h>

bool snake_node_init(SnakeNode **snake_node);
void snake_node_destroy(SnakeNode **snake_node);
uint16_t get_next_pos(uint16_t p, Direction d);

bool init_snake_nodes_on_board(Snake *s, GameGridCell cells[]);

bool snake_init(Snake **snake, GameGridCell cells[]) {
    Snake *s = malloc(sizeof(*s));
    if (!s) {
        SDL_LogError(1, "Error allocating memory for snake");
        return false;
    }

    *snake = s;

    return init_snake_nodes_on_board(s, cells);
}

void snake_handle_dir_input(Snake *s, GameGridCell cells[], const Direction d,
                            SnakeUpdateResult *r) {
    switch (s->dir) {
    case DIRECTION_UP:
        if (d == DIRECTION_DOWN) {
            return;
        }
        break;
    case DIRECTION_DOWN:
        if (d == DIRECTION_UP) {
            return;
        }
        break;
    case DIRECTION_LEFT:
        if (d == DIRECTION_RIGHT) {
            return;
        }
        break;
    case DIRECTION_RIGHT:
        if (d == DIRECTION_LEFT) {
            return;
        }
        break;
    default:
        return;
    }

    s->dir = d;
    snake_update(s, cells, r);
}

void snake_update(Snake *s, GameGridCell cells[], SnakeUpdateResult *r) {
    uint16_t from_pos, next_pos;

    *r = (SnakeUpdateResult){.did_eat_apple = false, .did_die = false};

    SnakeNode *h = s->head;
    SnakeNode *n = h;
    while (n) {
        from_pos = n->pos;
        n->pos = n == h ? get_next_pos(n->pos, s->dir) : next_pos;
        next_pos = from_pos;

        if (cells[from_pos].fg_tile_code != TILE_CODE_SNAKE_HEAD) {
            cells[from_pos].fg_tile_code = 0;
        }

        cells[n->pos].flip_mod = 0;

        // Head node
        if (n == h) {
            // Collision with Apple
            if (cells[n->pos].fg_tile_code == TILE_CODE_APPLE) {
                r->did_eat_apple = true;
                cells[n->pos].digestion_mod = 1;
            }

            cells[n->pos].fg_tile_code = cells[n->pos].digestion_mod
                                             ? TILE_CODE_SNAKE_HEAD_TONGUE_OUT
                                             : TILE_CODE_SNAKE_HEAD;
            cells[n->pos].dir_mod = s->dir;
            if (n->next) {
                cells[next_pos].dir_mod = s->dir;
            }
        } else {
            if (n->pos == h->pos) {
                r->did_die = true;
                return;
            }
        }

        // Tail nodes
        if (!n->next) {
            if (cells[n->pos].digestion_mod) {
                cells[n->pos].digestion_mod = false;
                cells[n->pos].fg_tile_code = TILE_CODE_SNAKE_BODY;
                if (snake_node_init(&n->next)) {
                    n->next->pos = from_pos;
                    s->len++;
                };
            } else {
                cells[n->pos].fg_tile_code = TILE_CODE_SNAKE_TAIL;
            }
        }
        // Body nodes
        if (n->next && n != h) {
            cells[n->pos].fg_tile_code = cells[n->pos].digestion_mod
                                             ? TILE_CODE_SNAKE_BODY_DIGESTING
                                             : TILE_CODE_SNAKE_BODY;
            if (n->next && cells[next_pos].dir_mod != cells[n->pos].dir_mod) {
                cells[n->pos].fg_tile_code =
                    cells[n->pos].digestion_mod
                        ? TILE_CODE_SNAKE_BODY_BEND_CW_DIGESTING
                        : TILE_CODE_SNAKE_BODY_BEND_CW;
                if (DIRECTION_CHANGE(cells[next_pos].dir_mod,
                                     cells[n->pos].dir_mod) == -1) {
                    cells[n->pos].flip_mod = 1;
                }
            }
        }
        n = n->next;
    }
}

void snake_destroy(Snake **snake) {
    Snake *s = *snake;
    if (!s || !s->head) {
        return;
    }

    SnakeNode *n = s->head;
    while (n) {
        SnakeNode *next = n->next;
        n->next = NULL;
        snake_node_destroy(&n);
        n = next;
    }

    free(s);
    s = NULL;
    *snake = NULL;
}

bool snake_node_init(SnakeNode **snake_node) {
    SnakeNode *n = calloc(1, sizeof(*n));
    if (!n) {
        *snake_node = NULL;
        return false;
    }

    *snake_node = n;
    return true;
}

void snake_node_destroy(SnakeNode **snake_node) {
    SnakeNode *n = *snake_node;
    if (!n) {
        return;
    }

    if (n->next) {
        SDL_LogError(1, "Snake node->previous should be set to NULL "
                        "before calling destroy");
        free(n->next);
        n->next = NULL;
    }

    SDL_Log("Destroyed snake node");

    free(n);
    n = NULL;
    *snake_node = NULL;
};

uint16_t get_next_pos(uint16_t p, Direction d) {
    bool do_wrap;
    switch (d) {
    case DIRECTION_UP:
        do_wrap = (p / GRID_LEN) == 0;
        return do_wrap ? p + ((GRID_LEN - 1) * GRID_LEN) : p - GRID_LEN;
        break;
    case DIRECTION_RIGHT:
        do_wrap = (p % GRID_LEN) == GRID_LEN - 1;
        return do_wrap ? p - GRID_LEN + 1 : p + 1;
    case DIRECTION_DOWN:
        do_wrap = (p / GRID_LEN) == GRID_LEN - 1;
        return do_wrap ? p - ((GRID_LEN - 1) * GRID_LEN) : p + GRID_LEN;
        break;
    case DIRECTION_LEFT:
        do_wrap = (p % GRID_LEN) == 0;
        return do_wrap ? p + GRID_LEN - 1 : p - 1;
    default:
        SDL_LogError(1, "Invalid direction received for SNAKE");
        return p;
        break;
    }
}

bool init_snake_nodes_on_board(Snake *s, GameGridCell cells[]) {

    SnakeNode *s_body, *s_tail;
    if (!snake_node_init(&s->head)) {
        return false;
    }

    if (!snake_node_init(&s_body)) {
        snake_node_destroy(&s->head);
        return false;
    }

    if (!snake_node_init(&s_tail)) {
        snake_node_destroy(&s->head);
        snake_node_destroy(&s_body);
        return false;
    }

    s->head->next = s_body;
    s_body->next = s_tail;
    s->len = 3;

    s->dir = DIRECTION_RIGHT;

    s->head->pos = (GRID_LEN * (GRID_LEN / 2)) + GRID_LEN / 2;
    cells[s->head->pos].fg_tile_code = TILE_CODE_SNAKE_HEAD;
    cells[s->head->pos].dir_mod = s->dir;

    s_body->pos = s->head->pos - 1;
    cells[s_body->pos].fg_tile_code = TILE_CODE_SNAKE_BODY;
    cells[s_body->pos].dir_mod = s->dir;

    s_tail->pos = s->head->pos - 2;
    cells[s_tail->pos].fg_tile_code = TILE_CODE_SNAKE_TAIL;
    cells[s_tail->pos].dir_mod = s->dir;

    return true;
}
