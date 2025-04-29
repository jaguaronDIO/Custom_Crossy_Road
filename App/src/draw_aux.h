#ifndef MAIN_SDL_H

#include "main_sdl.h"

#endif

#ifndef DRAW_AUX_H
#define DRAW_AUX_H


void DrawRectEmpty(SDL_Renderer *renderer, SDL_Rect rect, int h, int w);
void render_all(struct Game *game, int *tiles, int y_offset, int x_offset, char game_state[MATRIX_HEIGHT_ACCESS][GS_WIDTH], int clock_line[GS_HEIGHT]);
void render_sprites(struct Game *game, int line, int col, int threshold, char game_state[MATRIX_HEIGHT_ACCESS][GS_WIDTH]);
void render_sprite_mv(struct Game *game, char game_line[GS_WIDTH], int i_line, int clock_line[GS_HEIGHT]);
float speed_sprite(int global_speed, int  i_line, int clock_line[GS_HEIGHT]);
void switch_clocks(int clock_line[GS_HEIGHT], int clock_sprite);
void increase_clock(int clock_line[GS_HEIGHT], int *clock_sprite);
bool check_collision_joueur(struct Game *game, SDL_Rect *rect);
void render_score(struct Game *game, int current_score_max, int best_score);
void render_title(struct Game *game, bool init);
void render_interface(struct Game *game);
void initialize_interface(struct Game *game);
#endif
