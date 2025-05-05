#ifndef MAIN_SDL_H

#include "main_sdl.h"

#endif

#ifndef MAIN_LOOP_H
#define MAIN_LOOP_H

void sprites_update_collide(struct Game *game);
void initialize_move(struct Game *game, int dy, int dx);
void check_if_move(struct Game *game, char game_state[MATRIX_HEIGHT_ACCESS][GS_WIDTH]);
void check_collision_window(struct Game *game);
int* conversion(char game_state[MATRIX_HEIGHT][GS_WIDTH]);
int check_move_sdl(struct Game *game, int new_x, int new_y,  char game_state[MATRIX_HEIGHT_ACCESS][GS_WIDTH]);
void render_rect_sprites_debug(SDL_Renderer *renderer, struct Game *game);  // temporaire (sert à visualiser le rectangle des sprites)
void switch_clocks(int clock_line[GS_HEIGHT], int clock_sprite);
void increase_clock(int clock_line[GS_HEIGHT], int *clock_sprite);
bool check_collision_joueur(struct Game *game, SDL_Rect *rect);
float speed_sprite(int global_speed, int i_line, int clock_line[GS_HEIGHT]);
#endif
