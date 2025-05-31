#ifndef MENU_SDL_H
#define MENU_SDL_H

#include <SDL2/SDL_rect.h>

void initialize_menu(struct Game *game);
void initialize_skin_menu(struct Game *game);
void render_skin_menu(struct Game *game, int chosen);
void render_main_menu(struct Game *game, int mute, int doom, int pos_souris, int ia);
void adapt_hover_rect(struct Game *game, int pos_souris);

#endif
