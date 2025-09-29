#include "main_menu.h"
#include "config.h"
#include "text.h"
#include <SDL3/SDL_render.h>
#include <stdlib.h>

bool main_menu_init(MainMenu **main_menu, FontStore *font_store,
                    SDL_Renderer *renderer) {

    MainMenu *m = calloc(1, sizeof(*m));
    if (!m) {
        return false;
    }

    char *title = "SNAKE";
    if (!text_init(&m->title_text, title, strlen(title), FG_COLOUR,
                   font_store->font_64, renderer)) {
        main_menu_destroy(&m);
        return false;
    }

    char *instructions = "Press 's' to start";
    if (!text_init(&m->instruction_text, instructions, strlen(instructions),
                   FG_COLOUR, font_store->font_16, renderer)) {
        main_menu_destroy(&m);
        return false;
    }

    *main_menu = m;
    return true;
}

void main_menu_handle_input(MainMenu *m, SDL_Event e) {
    m->selected_action = MAIN_MENU_SELECTED_ACTION_NONE;
    switch (e.type) {
    case SDL_EVENT_KEY_DOWN:
        switch (e.key.scancode) {
        case SDL_SCANCODE_S:
            m->selected_action = MAIN_MENU_SELECTED_ACTION_NEW_GAME;
        default:
            break;
        }
        break;
    default:
        break;
    }
};

void main_menu_render(MainMenu *m, SDL_Renderer *r) {

    SDL_FRect tr = {.w = m->title_text->w,
                    .h = m->title_text->h,
                    .x = ((float)WINDOW_WIDTH - m->title_text->w) / 2,
                    .y = ((float)WINDOW_HEIGHT - m->title_text->h) / 3};
    if (!SDL_RenderTexture(r, m->title_text, NULL, &tr)) {
        SDL_LogError(1, "Unable to render title: %s", SDL_GetError());
    };

    uint8_t padding = 24;
    SDL_FRect ir = {.w = m->instruction_text->w,
                    .h = m->instruction_text->h,
                    .x = ((float)WINDOW_WIDTH - m->instruction_text->w) / 2,
                    .y = tr.y + tr.h + padding};
    if (!SDL_RenderTexture(r, m->instruction_text, NULL, &ir)) {
        SDL_LogError(1, "Unable to render instruction text: %s",
                     SDL_GetError());
    };
}

void main_menu_destroy(MainMenu **menu) {
    if (!menu) {
        return;
    }

    MainMenu *m = *menu;
    if (!m) {
        return;
    }

    if (m->title_text) {
        SDL_DestroyTexture(m->title_text);
        m->title_text = NULL;
    }

    if (m->instruction_text) {
        SDL_DestroyTexture(m->instruction_text);
        m->instruction_text = NULL;
    }

    free(m);
    m = NULL;
    *menu = NULL;
}
