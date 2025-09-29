#include "font_store.h"
#include "config.h"
#include <SDL3_ttf/SDL_ttf.h>
#include <stdlib.h>

bool font_store_init(FontStore **font_store) {
    FontStore *fs = calloc(1, sizeof(*fs));

    fs->font_64 = TTF_OpenFont(GAME_FONT_PATH, 64);
    if (!fs->font_64) {
        font_store_destroy(&fs);
        return false;
    }

    fs->font_32 = TTF_OpenFont(GAME_FONT_PATH, 32);
    if (!fs->font_32) {
        font_store_destroy(&fs);
        return false;
    }

    fs->font_24 = TTF_OpenFont(GAME_FONT_PATH, 24);
    if (!fs->font_24) {
        font_store_destroy(&fs);
        return false;
    }

    fs->font_16 = TTF_OpenFont(GAME_FONT_PATH, 16);
    if (!fs->font_16) {
        font_store_destroy(&fs);
        return false;
    }

    fs->font_12 = TTF_OpenFont(GAME_FONT_PATH, 12);
    if (!fs->font_12) {
        font_store_destroy(&fs);
        return false;
    }

    *font_store = fs;
    return true;
}
void font_store_destroy(FontStore **font_store) {
    if (!font_store) {
        return;
    }

    FontStore *fs = *font_store;
    if (!fs) {
        return;
    }

    if (fs->font_64) {
        TTF_CloseFont(fs->font_64);
        fs->font_64 = NULL;
    }
    if (fs->font_32) {
        TTF_CloseFont(fs->font_32);
        fs->font_32 = NULL;
    }
    if (fs->font_24) {
        TTF_CloseFont(fs->font_24);
        fs->font_24 = NULL;
    }
    if (fs->font_16) {
        TTF_CloseFont(fs->font_16);
        fs->font_16 = NULL;
    }
    if (fs->font_12) {
        TTF_CloseFont(fs->font_12);
        fs->font_12 = NULL;
    }

    free(fs);
    fs = NULL;
    *font_store = NULL;
}
