#ifndef APPLE_H
#define APPLE_H

#include "game_grid.h"

typedef struct Apple {
    uint16_t pos;
} Apple;

bool apple_init(Apple **apple, GameGridCell cells[], uint16_t free_cell_count);
bool apple_place(Apple *apple, GameGridCell cells[], uint16_t free_cell_count);
void apple_destroy(Apple **apple);

#endif
