#ifndef AI_H
#define AI_H

#include "main_sdl.h" // dependencies

#define AI_SPEED 20 // vitesse de l'IA

char minimax(int xlength, int ylength, char game_state[xlength][ylength], int *x, int *y, int max_depth, int clock, int background_speed, int current_player_score, int current_player_best_score, char p_matrix[MATRIX_HEIGHT_ACCESS][MATRIX_WIDTH_ACCESS], int i, int difficulty);
#endif
