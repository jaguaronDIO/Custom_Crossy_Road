#ifndef MAIN_SDL_H

#include "main_sdl.h"

#endif

#ifndef MAIN_AUX_H
#define MAIN_AUX_H

void move_window(int xlength, int ylength, char game_state[MATRIX_HEIGHT_ACCESS][GS_WIDTH], int difficulty, char coin_map[MATRIX_HEIGHT_ACCESS][MATRIX_WIDTH_ACCESS]);
void player_on_trunk(int xlength, int ylength, char game_state[MATRIX_HEIGHT_ACCESS][GS_WIDTH]);
int valid_move(int new_x, int new_y, int xlength, int ylength, char p_matrix[MATRIX_HEIGHT_ACCESS][MATRIX_WIDTH_ACCESS]);
void try_generate_coin_line(int row_index, char* line, char coin_map[MATRIX_HEIGHT_ACCESS][MATRIX_WIDTH_ACCESS]);
void clear_coin_map(char coin_map[MATRIX_HEIGHT_ACCESS][MATRIX_WIDTH_ACCESS]);
int load_best_score(void);
void save_best_score(int best_score);
#endif
