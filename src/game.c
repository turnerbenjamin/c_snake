#include "game.h"
#include "config.h"
#include "font_store.h"
#include "game_stats.h"
#include "header_panel.h"
#include "main_menu.h"
#include "round.h"
#include <SDL3/SDL_events.h>
#include <SDL3/SDL_log.h>
#include <SDL3/SDL_render.h>
#include <SDL3/SDL_scancode.h>
#include <SDL3_ttf/SDL_ttf.h>
#include <stdlib.h>

void on_round_update();

bool game_init(Game **game) {
    if (!SDL_Init(SDL_INIT_FLAGS)) {
        SDL_LogError(1, "Unable to initialise SDL: %s", SDL_GetError());
        return false;
    }

    if (!TTF_Init()) {
        SDL_LogError(1, "Unable to initialise TTF: %s", SDL_GetError());
    }

    Game *g = calloc(1, sizeof(Game));
    if (!g) {
        return false;
    }

    if (!SDL_CreateWindowAndRenderer(WINDOW_TITLE, WINDOW_WIDTH, WINDOW_HEIGHT,
                                     SDL_WINDOW_FLAGS, &g->window,
                                     &g->renderer)) {
        game_destroy(&g);
        SDL_LogError(1, "Unable to initialise SDL: %s", SDL_GetError());
        return false;
    };

    SDL_SetWindowPosition(g->window, 0, 0);
    SDL_SetRenderDrawColor(g->renderer, BG_COLOUR.r, BG_COLOUR.g, BG_COLOUR.b,
                           BG_COLOUR.a);

    if (!font_store_init(&g->font_store)) {
        game_destroy(&g);
        return false;
    }

    if (!round_init(&g->round, g->renderer)) {
        game_destroy(&g);
        return false;
    }

    if (!main_menu_init(&g->main_menu, g->font_store, g->renderer)) {
        game_destroy(&g);
        return false;
    }

    unsigned initial_score = 0;
    if (!header_panel_init(&g->header_panel, initial_score, g->font_store,
                           g->renderer)) {
        game_destroy(&g);
        return false;
    }

    *game = g;
    return true;
}

bool game_run(Game *g) {
    bool did_run_successfully = true;
    while (g->state != GAME_STATE_QUITTING) {
        if (!game_increment_frame(g)) {
            did_run_successfully = false;
            break;
        }
    }
    return did_run_successfully;
}

bool game_increment_frame(Game *g) {
    game_stats_handle_frame_start(&g->stats);

    game_handle_input(g);
    game_update(g);
    game_render(g);

    uint64_t delta = game_stats_handle_frame_end(&g->stats);
    uint64_t delay =
        delta >= TARGET_FRAME_DELTA ? 0 : TARGET_FRAME_DELTA - delta;

    SDL_Delay(delay);

    return true;
}

void game_update(Game *g) {
    if (g->round->state == ROUND_STATE_RUNNING) {
        RoundHandleInputResult r = round_update(g->round);
        if (r.did_update_score) {
            header_panel_update_score(g->header_panel, g->round->score,
                                      g->font_store, g->renderer);
        }
    }
}

void game_handle_input(Game *g) {
    SDL_Event e;
    while (SDL_PollEvent(&e)) {
        switch (e.type) {
        case SDL_EVENT_QUIT:
            g->state = GAME_STATE_QUITTING;
            return;
        case SDL_EVENT_KEY_DOWN:
            if (g->round->state == ROUND_STATE_RUNNING ||
                g->round->state == ROUND_STATE_PAUSED) {
                RoundHandleInputResult res = round_handle_input(g->round, e);
                if (res.did_update_score) {
                    header_panel_update_score(g->header_panel, g->round->score,
                                              g->font_store, g->renderer);
                }
            } else {
                main_menu_handle_input(g->main_menu, e);
                if (g->main_menu->selected_action ==
                    MAIN_MENU_SELECTED_ACTION_NEW_GAME) {
                    g->round->state = ROUND_STATE_RUNNING;
                }
            }
            break;
        }
    }
    if (g->round->state == ROUND_STATE_ENDED) {
        round_destroy(&g->round);
        round_init(&g->round, g->renderer);
    }
}

void game_render(Game *g) {
    SDL_RenderClear(g->renderer);
    if (g->round->state == ROUND_STATE_RUNNING) {
        round_render(g->round, g->renderer);
        header_panel_render(g->header_panel, g->renderer);
    } else {
        main_menu_render(g->main_menu, g->renderer);
    }
    SDL_RenderPresent(g->renderer);
};

void game_destroy(Game **game) {
    Game *g = *game;
    if (g) {
        if (g->round) {
            round_destroy(&g->round);
        }
        if (g->main_menu) {
            main_menu_destroy(&g->main_menu);
        }
        if (g->font_store) {
            font_store_destroy(&g->font_store);
        }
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
    TTF_Quit();
}
