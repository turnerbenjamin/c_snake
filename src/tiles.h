#ifndef TILES_H
#define TILES_H

#include <SDL3/SDL.h>

typedef enum Direction {
    DIRECTION_UP,
    DIRECTION_RIGHT,
    DIRECTION_DOWN,
    DIRECTION_LEFT,
} Direction;

#define DIRECTION_CHANGE(from, to)                                             \
    ((to) - (from) == 1 || (to) - (from) == -3 ? 1 : (to) == (from) ? 0 : -1)

typedef enum TileCode {
    // BG tile codes
    TILE_CODE_GRASS_A,
    TILE_CODE_GRASS_B,
    TILE_CODE_GRASS_C,
    TILE_CODE_GRASS_D,
    // FG tile codes
    TILE_CODE_APPLE,
    TILE_CODE_SNAKE_HEAD,
    TILE_CODE_SNAKE_HEAD_TONGUE_OUT,
    TILE_CODE_SNAKE_BODY,
    TILE_CODE_SNAKE_BODY_DIGESTING,
    TILE_CODE_SNAKE_BODY_BEND_CW,
    TILE_CODE_SNAKE_BODY_BEND_CW_DIGESTING,
    TILE_CODE_SNAKE_TAIL,
} TileCode;

#define TILE_CODE_BG_MAX 3
#define TILE_CODE_COUNT 14

typedef struct TileStore {
    SDL_Texture *sprite_sheet;
    SDL_FRect tiles[TILE_CODE_COUNT];
} TileStore;

bool tile_store_load(TileStore **store, SDL_Renderer *renderer);
TileCode tile_code_get_random_bg();
const SDL_FRect *tile_store_get_rect(TileStore *s, TileCode c);
void tile_store_destroy(TileStore **store);
float direction_to_degrees(Direction d);

#endif
