#ifndef GAME_STATS_H
#define GAME_STATS_H

#include <SDL3/SDL.h>
#include <stdint.h>

typedef struct GameStats {
    uint64_t fps;
    uint64_t current_ticks;
    uint64_t last_ticks;
    uint64_t frame_counter;
} GameStats;

void game_stats_init(GameStats *s);
void game_stats_handle_frame_start(GameStats *s);
uint64_t game_stats_handle_frame_end(GameStats *s);

#endif
