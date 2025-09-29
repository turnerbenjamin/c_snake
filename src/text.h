#ifndef TEXT_H
#define TEXT_H

#include "font_store.h"
#include <SDL3/SDL.h>
#include <SDL3_ttf/SDL_ttf.h>

bool text_init(SDL_Texture **text_texture, char *text, int text_len,
               SDL_Color colour, TTF_Font *font, SDL_Renderer *renderer);

#endif
