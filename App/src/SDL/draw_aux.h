#ifndef DRAW_AUX_H
#define DRAW_AUX_H
#include "main_sdl.h"

void DrawRectEmpty(SDL_Renderer *renderer, SDL_Rect rect, int h, int w);
void render_tiles(struct Game *game, int *tiles, int y_offset, int x_offset, char game_state[MATRIX_HEIGHT_ACCESS][GS_WIDTH], int clock);
void ground_edge_rect(struct Game *game);
void render_sprites(struct Game *game, int line, int col, int threshold, char game_state[MATRIX_HEIGHT_ACCESS][GS_WIDTH]);
#endif
