#include "game_grid.h"
#include "config.h"
#include "tiles.h"
#include <SDL3/SDL_render.h>
#include <SDL3/SDL_surface.h>
#include <stdlib.h>

bool game_grid_init(GameGrid **grid, SDL_Renderer *renderer) {

    GameGrid *g = calloc(1, sizeof(*g));
    if (!g) {
        SDL_LogError(1, "Unable to allocate memor for game grid");
        return false;
    }

    if (!tile_store_load(&g->tile_store, renderer)) {
        free(g);
        g = NULL;
        return false;
    }

    uint64_t cellCount = sizeof((*g).cells) / sizeof((*g).cells[0]);
    for (uint64_t i = 0; i < cellCount; i++) {

        g->cells[i] = (GameGridCell){
            .rect = {.x = ((i % GRID_LEN) * TILE_LEN) + GAME_GRID_ORIGIN_X,
                     .y = (int)((i / GRID_LEN) * TILE_LEN) + GAME_GRID_ORIGIN_Y,
                     .w = TILE_LEN,
                     .h = TILE_LEN},
            .bg_tile_code = tile_code_get_random_bg()};
    }
    *grid = g;
    return true;
}

bool game_grid_render(GameGrid *g, SDL_Renderer *r) {
    uint64_t cellCount = sizeof((*g).cells) / sizeof((*g).cells[0]);
    SDL_Texture *sprite_sheet = g->tile_store->sprite_sheet;
    for (uint64_t i = 0; i < cellCount; i++) {
        GameGridCell c = g->cells[i];
        SDL_FRect *cell_rect = &c.rect;

        const SDL_FRect *bg_tile_rect =
            tile_store_get_rect(g->tile_store, c.bg_tile_code);
        if (!bg_tile_rect) {
            return false;
        }

        SDL_RenderTexture(r, sprite_sheet, bg_tile_rect, cell_rect);

        if (c.fg_tile_code) {
            const SDL_FRect *fg_tile_rect =
                tile_store_get_rect(g->tile_store, c.fg_tile_code);
            if (!fg_tile_rect) {
                return false;
            }

            float d = direction_to_degrees(c.dir_mod);
            SDL_FlipMode f = c.flip_mod ? SDL_FLIP_HORIZONTAL : SDL_FLIP_NONE;

            SDL_RenderTextureRotated(r, sprite_sheet, fg_tile_rect, cell_rect,
                                     d, NULL, f);
        }
    }

    return true;
}

void game_grid_destroy(GameGrid **grid) {
    if (!*grid) {
        return;
    }
    free(*grid);
    *grid = NULL;
}
