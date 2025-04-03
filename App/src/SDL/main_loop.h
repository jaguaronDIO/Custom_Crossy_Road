#ifndef MAIN_LOOP_H
#define MAIN_LOOP_H

#include "main_sdl.h"

// ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~TEMPORAIRE~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
extern int sprite_x_matrix;  // pour savoir sur quelle case se trouve le sprite principal
extern int sprite_y_matrix;

// à chaque boucle de jeu
void sprites_update(struct Game *game);
void check_if_move(struct Game *game);
int* conversion(char game_state[MATRIX_HEIGHT][GS_WIDTH]);
#endif
