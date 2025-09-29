#ifndef GAME_H
#define GAME_H

#include "font_store.h"
#include "game_stats.h"
#include "header_panel.h"
#include "main_menu.h"
#include "round.h"
#include <SDL3/SDL.h>
#include <SDL3_ttf/SDL_ttf.h>

typedef enum GameState {
    GAME_STATE_RUNNING,
    GAME_STATE_PAUSED,
    GAME_STATE_QUITTING,
} GameState;

typedef struct Game {
    GameStats stats;
    GameState state;
    SDL_Window *window;
    SDL_Renderer *renderer;
    FontStore *font_store;
    Round *round;
    MainMenu *main_menu;
    HeaderPanel *header_panel;
} Game;

bool game_init(Game **game);
bool game_run(Game *g);
bool game_increment_frame(Game *g);
void game_update(Game *g);
void game_handle_input(Game *g);
void game_render(Game *g);
void game_destroy(Game **game);

#endif
