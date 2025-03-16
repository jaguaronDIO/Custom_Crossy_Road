#ifndef DRAW_AUX_H
#define DRAW_AUX_H
#include "main_sdl.h"

void DrawRectThick(SDL_Renderer *renderer, SDL_Rect rect, int thickness);
void render_tiles(struct Game *game, int *tiles);
#endif
