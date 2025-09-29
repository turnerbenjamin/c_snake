#include "tiles.h"
#include "config.h"
#include <SDL3/SDL_log.h>
#include <SDL3/SDL_render.h>
#include <SDL3_image/SDL_image.h>
#include <stdlib.h>

void init_tile_coords(TileStore *s);

bool tile_store_load(TileStore **store, SDL_Renderer *renderer) {
    SDL_Texture *t = IMG_LoadTexture(renderer, SPRITE_SHEET_PATH);
    if (!t) {
        SDL_LogError(1, "Unable to load sprite sheet: %s", SDL_GetError());
        return false;
    }

    TileStore *s = calloc(1, sizeof(*s));
    if (!s) {
        SDL_LogError(1, "Unable to load sprite sheet: %s", SDL_GetError());
        SDL_DestroyTexture(t);
        return false;
    }

    s->sprite_sheet = t;

    for (int i = 0; i < TILE_CODE_COUNT; i++) {
        s->tiles[i].w = TILE_LEN;
        s->tiles[i].h = TILE_LEN;
    }
    init_tile_coords(s);
    *store = s;

    return true;
}

TileCode tile_code_get_random_bg() {
    // SDL_rand is max exc.
    return SDL_rand(TILE_CODE_BG_MAX + 1);
}

const SDL_FRect *tile_store_get_rect(TileStore *s, TileCode c) {
    if (!s || c < 0 || c >= TILE_CODE_COUNT) {
        return NULL;
    }
    return &s->tiles[c];
}

void tile_store_destroy(TileStore **store) {
    TileStore *s = *store;
    if (!store) {
        return;
    }

    if (s->sprite_sheet) {
        SDL_DestroyTexture(s->sprite_sheet);
        s->sprite_sheet = NULL;
    }
    free(s);
    s = NULL;
    *store = NULL;
}

void init_tile_coords(TileStore *s) {

    s->tiles[TILE_CODE_GRASS_A].x = 0;
    s->tiles[TILE_CODE_GRASS_A].y = 96;

    s->tiles[TILE_CODE_GRASS_B].x = 32;
    s->tiles[TILE_CODE_GRASS_B].y = 96;

    s->tiles[TILE_CODE_GRASS_C].x = 64;
    s->tiles[TILE_CODE_GRASS_C].y = 96;

    s->tiles[TILE_CODE_GRASS_D].x = 96;
    s->tiles[TILE_CODE_GRASS_D].y = 96;

    s->tiles[TILE_CODE_APPLE].x = 0;
    s->tiles[TILE_CODE_APPLE].y = 64;

    s->tiles[TILE_CODE_SNAKE_HEAD].x = 0;
    s->tiles[TILE_CODE_SNAKE_HEAD].y = 0;

    s->tiles[TILE_CODE_SNAKE_HEAD_TONGUE_OUT].x = 32;
    s->tiles[TILE_CODE_SNAKE_HEAD_TONGUE_OUT].y = 0;

    s->tiles[TILE_CODE_SNAKE_BODY].x = 64;
    s->tiles[TILE_CODE_SNAKE_BODY].y = 0;

    s->tiles[TILE_CODE_SNAKE_BODY_DIGESTING].x = 96;
    s->tiles[TILE_CODE_SNAKE_BODY_DIGESTING].y = 0;

    s->tiles[TILE_CODE_SNAKE_BODY_BEND_CW].x = 32;
    s->tiles[TILE_CODE_SNAKE_BODY_BEND_CW].y = 32;

    s->tiles[TILE_CODE_SNAKE_BODY_BEND_CW_DIGESTING].x = 64;
    s->tiles[TILE_CODE_SNAKE_BODY_BEND_CW_DIGESTING].y = 32;

    s->tiles[TILE_CODE_SNAKE_TAIL].x = 0;
    s->tiles[TILE_CODE_SNAKE_TAIL].y = 32;
}

float direction_to_degrees(Direction d) { return d * 90.0; }
