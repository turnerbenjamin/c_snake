#include "apple.h"
#include "config.h"
#include "game_grid.h"
#include "tiles.h"
#include <stdlib.h>

bool apple_init(Apple **apple, GameGridCell cells[], uint16_t free_cell_count) {
    Apple *a = malloc(sizeof(*a));
    if (!a) {
        return false;
    }

    a->pos = 0;
    apple_place(a, cells, free_cell_count);

    *apple = a;
    return true;
}

bool apple_place(Apple *apple, GameGridCell cells[], uint16_t free_cell_count) {

    if (cells[apple->pos].fg_tile_code == TILE_CODE_APPLE) {
        cells[apple->pos].fg_tile_code = 0;
    }

    if (free_cell_count == 0) {
        return false;
    }

    uint16_t free_cell_i = SDL_rand(free_cell_count);
    int free_cell_pos = cells[free_cell_i].fg_tile_code ? -1 : free_cell_i;

    uint16_t l = free_cell_i;
    uint16_t r = free_cell_i;
    while (free_cell_pos == -1 && (l > 0 || r < CELL_COUNT - 1)) {
        if (l > 0) {
            if (!cells[--l].fg_tile_code) {
                free_cell_pos = l;
                break;
            }
        }
        if (r < CELL_COUNT - 1) {
            if (!cells[++r].fg_tile_code) {
                free_cell_pos = r;
                break;
            }
        }
    }

    if (free_cell_pos == -1) {
        return false;
    }

    cells[free_cell_pos].fg_tile_code = TILE_CODE_APPLE;
    cells[free_cell_pos].dir_mod = 0;
    cells[free_cell_pos].flip_mod = 0;
    apple->pos = free_cell_pos;
    return true;
}

void apple_destroy(Apple **apple) {
    if (!*apple) {
        return;
    }
    free(*apple);
    *apple = NULL;
}
