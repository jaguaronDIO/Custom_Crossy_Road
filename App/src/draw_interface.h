#ifndef MAIN_SDL_H

#include "main_sdl.h"

#endif

#ifndef DRAW_INTERFACE_H
#define DRAW_INTERFACE_H

void DrawRectEmpty(SDL_Renderer *renderer, SDL_Rect rect, int h, int w);
void render_score(struct Game *game, int current_score_max, int best_score);
void render_title(struct Game *game, bool doom);
void render_interface(struct Game *game, int current_score_max, int best_score, bool doom);
void initialize_interface(struct Game *game);
void initialize_menu(struct Game *game);
void initialize_skin_menu(struct Game *game);


#endif
