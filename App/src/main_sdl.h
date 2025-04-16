#ifndef MAIN_SDL_H
#define MAIN_SDL_H

#include "main.h"

void initialization(struct Game *game);
void game_cleanup(struct Game *game, int exit_status);
bool sdl_initialize(struct Game *game);
bool load_media(struct Game *game);
void initialize_screen_resolution(void);

#endif
