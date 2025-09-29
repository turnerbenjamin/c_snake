#ifndef FONT_STORE_H
#define FONT_STORE_H

#include <SDL3_ttf/SDL_ttf.h>

typedef struct FontStore {
    TTF_Font *font_64;
    TTF_Font *font_32;
    TTF_Font *font_24;
    TTF_Font *font_16;
    TTF_Font *font_12;
} FontStore;

bool font_store_init(FontStore **font_store);
void font_store_destroy(FontStore **font_store);

#endif
