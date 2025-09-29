#ifndef MAIN_MENU_H
#define MAIN_MENU_H

#include "font_store.h"
#include <SDL3/SDL.h>
#include <SDL3_ttf/SDL_ttf.h>

typedef enum MAIN_MENU_SELECTED_ACTION {
    MAIN_MENU_SELECTED_ACTION_NONE,
    MAIN_MENU_SELECTED_ACTION_NEW_GAME,
} MAIN_MENU_SELECTED_ACTION;

typedef struct MainMenu {
    SDL_Texture *title_text;
    SDL_Texture *instruction_text;
    MAIN_MENU_SELECTED_ACTION selected_action;
} MainMenu;

bool main_menu_init(MainMenu **main_menu, FontStore *font_store,
                    SDL_Renderer *renderer);
void main_menu_handle_input(MainMenu *m, SDL_Event e);
void main_menu_render(MainMenu *m, SDL_Renderer *r);
void main_menu_destroy(MainMenu **m);

#endif
