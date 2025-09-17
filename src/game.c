#include "game.h"
#include "config.h"
#include "game_stats.h"
#include <stdlib.h>

bool game_init(Game **game) {
    if (!SDL_Init(SDL_INIT_FLAGS)) {
        SDL_LogError(1, "Unable to initialise SDL: %s", SDL_GetError());
        return false;
    }

    SDL_Window *w;
    SDL_Renderer *r;
    if (!SDL_CreateWindowAndRenderer(WINDOW_TITLE, WINDOW_LEN, WINDOW_LEN,
                                     SDL_WINDOW_FLAGS, &w, &r)) {
        SDL_LogError(1, "Unable to initialise SDL: %s", SDL_GetError());
        SDL_Quit();
        return false;
    };
    SDL_SetWindowPosition(w, 0, 0);

    Game *g = calloc(1, sizeof(Game));
    g->window = w;
    g->renderer = r;
    g->state = RUNNING;

    *game = g;
    return true;
}

bool game_run(Game *g) {
    bool did_run_successfully = true;
    while (g->state != QUITTING) {
        if (!game_increment_frame(g)) {
            did_run_successfully = false;
            break;
        }
    }
    return did_run_successfully;
}

bool game_increment_frame(Game *g) {
    game_stats_handle_frame_start(&g->stats);

    game_update(g);
    game_render(g);

    uint64_t delta = game_stats_handle_frame_end(&g->stats);
    uint64_t delay =
        delta >= TARGET_FRAME_DELTA ? 0 : TARGET_FRAME_DELTA - delta;

    SDL_Delay(delay);

    return true;
}

void game_update(Game *g) {
    SDL_Event e;
    while (SDL_PollEvent(&e)) {
        switch (e.type) {
        case SDL_EVENT_QUIT:
            g->state = QUITTING;
            break;
        default:
            break;
        }
    }
}

void game_render(Game *g) {
    SDL_SetRenderDrawColor(g->renderer, 0, 126, 190, 255);
    SDL_RenderClear(g->renderer);
    SDL_RenderPresent(g->renderer);
}

void game_destroy(Game **game) {
    Game *g = *game;
    if (g) {
        if (g->renderer) {
            SDL_DestroyRenderer(g->renderer);
            g->renderer = NULL;
        }
        if (g->window) {
            SDL_DestroyWindow(g->window);
            g->window = NULL;
        }
        free(g);
        g = NULL;
        *game = NULL;
    }
    SDL_Quit();
}
