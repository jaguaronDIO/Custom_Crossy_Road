#ifndef AI_H
#define AI_H

#include "main_sdl.h" // dependencies

#define AI_SPEED 10 // vitesse de l'IA
#define MAX_DEPTH 30 // profondeur maximale du minimax

char minimax(char game_state[MATRIX_HEIGHT_ACCESS][GS_WIDTH], int *x, int *y, int max_depth, int clock, int background_speed, int current_player_score, int current_player_best_score, char p_matrix[MATRIX_HEIGHT_ACCESS][MATRIX_WIDTH_ACCESS], int i, int difficulty);
char sdl_minimax(char game_state[MATRIX_HEIGHT_ACCESS][GS_WIDTH], int x, int y, int max_depth, int clock, int background_speed, int current_player_score, int current_player_best_score, char p_matrix[MATRIX_HEIGHT_ACCESS][MATRIX_WIDTH_ACCESS], int i, int difficulty, int doom);
void follow_sdl_display(char game_state[GS_HEIGHT][GS_WIDTH], char p_matrix[MATRIX_HEIGHT_ACCESS][MATRIX_WIDTH_ACCESS]);

#endif
