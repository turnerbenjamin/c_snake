#ifndef GAME_H
#define GAME_H

#include "game_stats.h"
#include <SDL3/SDL.h>

typedef enum GameState {
    RUNNING,
    PAUSED,
    QUITTING,
} GameState;

typedef struct Round {
    uint32_t score;
    bool is_paused;
} Round;

typedef struct Game {
    GameStats stats;
    GameState state;
    SDL_Window *window;
    SDL_Renderer *renderer;
} Game;

bool game_init(Game **game);
bool game_run(Game *g);
bool game_increment_frame(Game *g);
void game_update(Game *g);
void game_render(Game *g);
void game_destroy(Game **game);

#endif
