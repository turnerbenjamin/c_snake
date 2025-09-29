#ifndef GAME_GRID_H
#define GAME_GRID_H

#include "config.h"
#include "tiles.h"
#include <SDL3/SDL.h>

typedef struct GameGridCell {
    SDL_FRect rect;
    uint16_t bg_tile_code : 4;
    uint16_t fg_tile_code : 4;
    uint16_t dir_mod : 2;
    uint16_t flip_mod : 1;
    uint16_t digestion_mod : 1;
} GameGridCell;

typedef struct GameGrid {
    GameGridCell cells[GRID_LEN * GRID_LEN];
    TileStore *tile_store;
} GameGrid;

bool game_grid_init(GameGrid **grid, SDL_Renderer *renderer);
void game_grid_destroy(GameGrid **grid);
bool game_grid_render(GameGrid *g, SDL_Renderer *r);

#endif
