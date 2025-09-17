#include "game_stats.h"

void game_stats_init(GameStats *s) {
    uint64_t t = SDL_GetTicks();
    s->frame_counter = 0;
    s->fps = 0;
    s->current_ticks = t;
    s->last_ticks = t;
}

void game_stats_handle_frame_start(GameStats *s) {
    s->current_ticks = SDL_GetTicks();
}

uint64_t game_stats_handle_frame_end(GameStats *s) {
    uint64_t t = SDL_GetTicks();
    uint64_t d = t - s->current_ticks;

    s->frame_counter++;

    if (t > s->last_ticks + 1000) {
        if (s->fps) {
            SDL_Log("FPS: %ld", s->fps);
        }
        s->fps = s->frame_counter;
        s->frame_counter = 0;
        s->last_ticks = t;
    }
    return d;
}
