#ifndef MAIN_SDL_H

#include "main_sdl.h"

#endif

#ifndef DRAW_GAME_H
#define DRAW_GAME_H

void render_ground(struct Game *game, int *tiles, int y_offset, int x_offset);
void render_static_sprite(struct Game *game, int line, int col, char game_state[MATRIX_HEIGHT_ACCESS][GS_WIDTH], int coin_map[MATRIX_HEIGHT_ACCESS][MATRIX_WIDTH_ACCESS]);
void render_sprites_and_collide(struct Game *game, int *tiles, int y_offset, int x_offset, char game_state[GS_HEIGHT][GS_WIDTH], int clock_line[GS_HEIGHT], int train_exit_pos_line[GS_HEIGHT], SaveRectList save_exit_rects[GS_HEIGHT], int background_speed, int coin_map[MATRIX_HEIGHT_ACCESS][MATRIX_WIDTH_ACCESS]);
void render_main_sprite(struct Game *game);
void render_dynamics_sprite_and_collisions(struct Game *game, char game_line[GS_WIDTH], int i_line, int clock_line[GS_HEIGHT], int train_exit_pos_line[GS_HEIGHT], SaveRectList save_exit_rects[GS_HEIGHT], int background_speed);
void render_light(struct Game *game, int i_line, int timer);
void render_rect_sprites_debug(SDL_Renderer *renderer, struct Game *game, int color);  // temporaire (sert à visualiser le rectangle des sprites)

#endif
