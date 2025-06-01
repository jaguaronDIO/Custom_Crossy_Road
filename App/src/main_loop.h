#ifndef MAIN_SDL_H

#include "main_sdl.h"

#endif

#ifndef MAIN_LOOP_H
#define MAIN_LOOP_H

void adapt_main_sprite_collision(struct Game *game);
void adapt_main_sprite_display(struct Game *game);
void initialize_move(struct Game *game, int dy, int dx);
void check_if_move(struct Game *game, char game_state[MATRIX_HEIGHT_ACCESS][GS_WIDTH], int ai, char ch);
void check_collision_window(struct Game *game);
int* conversion(char game_state[MATRIX_HEIGHT][GS_WIDTH]);
int check_move_sdl(struct Game *game, int new_x, int new_y,  char game_state[MATRIX_HEIGHT_ACCESS][GS_WIDTH]);
void switch_clocks(int clock_line[GS_HEIGHT], int clock_sprite, int background_speed);
void switch_lines(int train_exit_pos_line[GS_HEIGHT], SaveRectList save_exit_rects[GS_HEIGHT]);
void increase_clock(int clock_line[GS_HEIGHT], int *clock_sprite);
bool check_collision_with_player(struct Game *game, SDL_Rect *rect);
float speed_sprite(int global_speed, int i_line, int clock_line[GS_HEIGHT], int background_speed);
void player_on_trunk_SDL(struct Game *game, int xlength, int ylength, char game_state[MATRIX_HEIGHT_ACCESS][GS_WIDTH], int clock_line[GS_HEIGHT], int background_speed);
void adapt_main_sprite_collision_after_display(struct Game *game);

#endif
