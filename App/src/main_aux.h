#ifndef MAIN_SDL_H

#include "main_sdl.h"
#include "dependencies.h"
#include "generate.h"

#endif

#ifndef MAIN_AUX_H
#define MAIN_AUX_H

// Déclarations externes des variables globales
extern int game_over;
extern int exit_game;
extern int start_game;
extern int mode_sdl;
extern int possessed_skin[AMOUNT_OF_SKIN];     //seront actualisés avec log.txt au lancement en terminal
extern int coin_collected;
extern bool sdl_is_running;

void move_window(int xlength, int ylength, char game_state[MATRIX_HEIGHT_ACCESS][GS_WIDTH], int difficulty, int coin_map[MATRIX_HEIGHT_ACCESS][MATRIX_WIDTH_ACCESS], bool static_mode);
void player_on_trunk(int xlength, int ylength, char game_state[MATRIX_HEIGHT_ACCESS][GS_WIDTH]);
int valid_move(int new_x, int new_y, int xlength, int ylength, char p_matrix[MATRIX_HEIGHT_ACCESS][MATRIX_WIDTH_ACCESS]);
void try_generate_coin_line(int row_index, char* line, int coin_map[MATRIX_HEIGHT_ACCESS][MATRIX_WIDTH_ACCESS]);
void clear_coin_map(int coin_map[MATRIX_HEIGHT_ACCESS][MATRIX_WIDTH_ACCESS]);
int load_best_score(void);
void save_best_score(int best_score);
void save_data(const char* filename, int* coins, int possessed_skin[AMOUNT_OF_SKIN],int* best_score);
void load_or_init_data(const char* filename, int possessed_skin[], int* coins, int* best_score);



 


#endif
