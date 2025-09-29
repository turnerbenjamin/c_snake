#include "header_panel.h"
#include "config.h"
#include "font_store.h"
#include "text.h"
#include <SDL3/SDL_render.h>
#include <math.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void header_panel_set_destination_rect(HeaderPanel *hp);
bool header_panel_set_score_text(HeaderPanel *hp, uint16_t s, FontStore *fs,
                                 SDL_Renderer *r);

bool header_panel_init(HeaderPanel **header_panel, uint16_t score,
                       FontStore *font_store, SDL_Renderer *renderer) {

    size_t score_max_digit_count = (size_t)ceil(log10((double)UINT64_MAX));
    size_t score_buff_size =
        (SCORE_TEXT_PREFIX_SIZE + score_max_digit_count + 1) *
        sizeof(((HeaderPanel *)0)->score_text_buff[0]);

    HeaderPanel *hp = calloc(1, sizeof(*hp) + score_buff_size);
    if (!hp) {
        return false;
    }
    hp->score_text_buff_size = score_buff_size;

    if (!header_panel_set_score_text(hp, score, font_store, renderer)) {
        header_panel_destroy(&hp);
        return false;
    }

    *header_panel = hp;
    return true;
}

void header_panel_update_score(HeaderPanel *header_panel, uint64_t score,
                               FontStore *font_store, SDL_Renderer *renderer) {
    header_panel_set_score_text(header_panel, score, font_store, renderer);
}

void header_panel_render(HeaderPanel *hp, SDL_Renderer *renderer) {
    SDL_RenderTexture(renderer, hp->score_text, NULL,
                      &hp->score_text_destination);
}

void header_panel_destroy(HeaderPanel **header_panel) {
    if (!header_panel) {
        return;
    }
    HeaderPanel *hp = *header_panel;
    if (!hp) {
        return;
    }

    if (hp->score_text) {
        SDL_DestroyTexture(hp->score_text);
        hp->score_text = NULL;
    }

    free(hp);
    hp = NULL;
    *header_panel = NULL;
}

void header_panel_set_destination_rect(HeaderPanel *hp) {
    unsigned padding = 5;
    unsigned x = WINDOW_WIDTH - hp->score_text->w - padding;
    unsigned y = (HEADER_PANEL_HEIGHT - hp->score_text->h) / 2;
    hp->score_text_destination = (SDL_FRect){
        .w = hp->score_text->w, .h = hp->score_text->h, .x = x, .y = y};
}

bool header_panel_set_score_text(HeaderPanel *hp, uint16_t s, FontStore *fs,
                                 SDL_Renderer *r) {
    SDL_Log("Set score: %d, %ld", s, hp->score_text_buff_size);
    int n = snprintf(hp->score_text_buff, hp->score_text_buff_size, "%s%d",
                     SCORE_TEXT_PREFIX, s);
    if (n < 0) {
        return false;
    } else {
        hp->score_text_buff[n] = '\0';
        hp->score_text_len = n;
    }

    if (hp->score_text) {
        SDL_DestroyTexture(hp->score_text);
        hp->score_text = NULL;
    }

    if (!text_init(&hp->score_text, hp->score_text_buff, hp->score_text_len,
                   FG_COLOUR, fs->font_12, r)) {
        return false;
    }

    header_panel_set_destination_rect(hp);
    return true;
}
