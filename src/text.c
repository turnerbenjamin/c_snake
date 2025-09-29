#include "text.h"
#include <SDL3/SDL_render.h>
#include <stdlib.h>

bool text_init(SDL_Texture **text_texture, char *text, int text_len,
               SDL_Color colour, TTF_Font *font, SDL_Renderer *renderer) {

    SDL_Surface *ts = TTF_RenderText_Blended(font, text, text_len, colour);
    if (!ts) {
        SDL_LogError(1, "Error rendering text to surface: %s", SDL_GetError());
        return false;
    }

    SDL_Texture *t = SDL_CreateTextureFromSurface(renderer, ts);
    SDL_DestroySurface(ts);
    ts = NULL;

    if (!t) {
        SDL_LogError(1, "Error creating text texture from surface: %s",
                     SDL_GetError());
        return false;
    }

    *text_texture = t;
    return true;
}
