#ifndef MENU_SDL_H
#define MENU_SDL_H

void initialize_menu(struct Game *game);
void initialize_skin_menu(struct Game *game);
void render_skin_menu(struct Game *game, int chosen);
void render_main_menu(struct Game *game, int mute);

#endif
