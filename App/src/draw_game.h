#ifndef MAIN_SDL_H

#include "main_sdl.h"

#endif

#ifndef DRAW_GAME_H
#define DRAW_GAME_H

void render_all(struct Game *game, int *tiles, int y_offset, int x_offset, char game_state[MATRIX_HEIGHT_ACCESS][GS_WIDTH], int clock_line[GS_HEIGHT]);
void render_sprites(struct Game *game, int line, int col, int threshold, char game_state[MATRIX_HEIGHT_ACCESS][GS_WIDTH]);
void render_sprite_mv(struct Game *game, char game_line[GS_WIDTH], int i_line, int clock_line[GS_HEIGHT]);
void render_main_sprite(struct Game *game, int threshold);
float speed_sprite(int global_speed, int  i_line, int clock_line[GS_HEIGHT]);
void switch_clocks(int clock_line[GS_HEIGHT], int clock_sprite);
void increase_clock(int clock_line[GS_HEIGHT], int *clock_sprite);
bool check_collision_joueur(struct Game *game, SDL_Rect *rect);
#endif
