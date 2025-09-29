#ifndef HEADER_PANEL_H
#define HEADER_PANEL_H

#include "font_store.h"
#include <SDL3/SDL_rect.h>
#include <SDL3_ttf/SDL_ttf.h>

typedef struct HeaderPanel {
    SDL_Texture *score_text;
    SDL_FRect score_text_destination;
    uint64_t score_text_len;
    size_t score_text_buff_size;
    char score_text_buff[];
} HeaderPanel;

#define SCORE_TEXT_PREFIX "SCORE: "
#define SCORE_TEXT_PREFIX_SIZE 7

bool header_panel_init(HeaderPanel **header_panel, uint16_t score,
                       FontStore *font_store, SDL_Renderer *renderer);
void header_panel_update_score(HeaderPanel *header_panel, uint64_t score,
                               FontStore *font_store, SDL_Renderer *renderer);
void header_panel_render(HeaderPanel *header_panel, SDL_Renderer *renderer);
void header_panel_destroy(HeaderPanel **header_panel);

#endif
