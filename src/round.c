#include "round.h"
#include "game_grid.h"
#include "snake.h"
#include <stdlib.h>

RoundHandleInputResult handle_snake_update_res(Round *r, SnakeUpdateResult sup);

bool round_init(Round **round, SDL_Renderer *renderer) {
    Round *r = calloc(1, sizeof(*r));
    if (!r) {
        return false;
    }

    if (!game_grid_init(&r->grid, renderer)) {
        free(r);
        r = NULL;
        return false;
    }

    if (!snake_init(&r->snake, r->grid->cells)) {
        game_grid_destroy(&r->grid);
        free(r);
        r = NULL;
        return false;
    }

    if (!apple_init(&r->apple, r->grid->cells, CELL_COUNT - r->snake->len)) {
        game_grid_destroy(&r->grid);
        snake_destroy(&r->snake);
        free(r);
        r = NULL;
        return false;
    }

    r->state = ROUND_STATE_PENDING_START;
    r->score = 0;
    r->frames_since_last_move = 0;
    r->frames_till_force_move = 15;

    *round = r;
    return true;
}

RoundHandleInputResult round_handle_input(Round *r, SDL_Event e) {
    SnakeUpdateResult res = {.did_eat_apple = false, .did_die = false};

    switch (e.type) {
    case SDL_EVENT_KEY_DOWN:
        switch (e.key.scancode) {
        case SDL_SCANCODE_UP:
        case SDL_SCANCODE_K:
            snake_handle_dir_input(r->snake, r->grid->cells, DIRECTION_UP,
                                   &res);
            r->frames_since_last_move = 0;
            break;
        case SDL_SCANCODE_RIGHT:
        case SDL_SCANCODE_L:
            snake_handle_dir_input(r->snake, r->grid->cells, DIRECTION_RIGHT,
                                   &res);
            r->frames_since_last_move = 0;
            break;
        case SDL_SCANCODE_DOWN:
        case SDL_SCANCODE_J:
            snake_handle_dir_input(r->snake, r->grid->cells, DIRECTION_DOWN,
                                   &res);
            r->frames_since_last_move = 0;
            break;
        case SDL_SCANCODE_LEFT:
        case SDL_SCANCODE_H:
            snake_handle_dir_input(r->snake, r->grid->cells, DIRECTION_LEFT,
                                   &res);
            r->frames_since_last_move = 0;
        default:
            break;
        }
        break;
    default:
        break;
    }
    return handle_snake_update_res(r, res);
}

RoundHandleInputResult round_update(Round *r) {
    SnakeUpdateResult snake_update_res = {.did_eat_apple = false,
                                          .did_die = false};
    if (r->frames_since_last_move++ >= r->frames_till_force_move) {
        snake_update(r->snake, r->grid->cells, &snake_update_res);
        r->frames_since_last_move = 0;
    }
    return handle_snake_update_res(r, snake_update_res);
}

RoundHandleInputResult handle_snake_update_res(Round *r,
                                               SnakeUpdateResult sup) {
    RoundHandleInputResult round_update_res = {.did_update_score = false};

    if (sup.did_eat_apple) {
        apple_place(r->apple, r->grid->cells, CELL_COUNT - r->snake->len);
        r->score++;
        round_update_res.did_update_score = true;

        if (r->score % 5 == 0 && r->frames_till_force_move > 0) {
            r->frames_till_force_move--;
        }
    }
    if (sup.did_die) {
        r->state = ROUND_STATE_ENDED;
    }

    return round_update_res;
}

void round_render(Round *round, SDL_Renderer *renderer) {
    game_grid_render(round->grid, renderer);
}

void round_destroy(Round **round) {
    if (!round) {
        return;
    }
    Round *r = *round;
    if (!r) {
        return;
    }

    game_grid_destroy(&r->grid);
    snake_destroy(&r->snake);
    apple_destroy(&r->apple);

    free(r);
    r = NULL;
    *round = NULL;
}
