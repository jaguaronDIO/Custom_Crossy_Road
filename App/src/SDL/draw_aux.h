#ifndef DRAW_AUX_H
#define DRAW_AUX_H
#include "main_sdl.h"

void DrawRectEmpty(SDL_Renderer *renderer, SDL_Rect rect, int h, int w);
void render_tiles(struct Game *game, int *tiles, int y_offset, int x_offset, int clock);
void render_sprite_mv(struct Game *game, char gamestate[MATRIX_HEIGHT_ACCESS][GS_WIDTH]);
void ground_edge_rect(struct Game *game);
#endif
