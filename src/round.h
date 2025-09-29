#ifndef ROUND_H
#define ROUND_H

#include "apple.h"
#include "game_grid.h"
#include "snake.h"

typedef struct RoundHandleInputResult {
    bool did_update_score;
} RoundHandleInputResult;

typedef enum RoundState {
    ROUND_STATE_PENDING_START,
    ROUND_STATE_RUNNING,
    ROUND_STATE_PAUSED,
    ROUND_STATE_ENDED,
} RoundState;

typedef struct Round {
    RoundState state;
    uint32_t score;
    bool is_paused;
    GameGrid *grid;
    Snake *snake;
    Apple *apple;
    uint64_t frames_since_last_move;
    uint64_t frames_till_force_move;
} Round;

bool round_init(Round **round, SDL_Renderer *renderer);
RoundHandleInputResult round_update(Round *r);
RoundHandleInputResult round_handle_input(Round *r, SDL_Event e);
void round_render(Round *round, SDL_Renderer *renderer);
void round_destroy(Round **round);

#endif
