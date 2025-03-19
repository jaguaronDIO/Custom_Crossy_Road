#ifndef MAIN_LOOP_H
#define MAIN_LOOP_H

#include "main_sdl.h"

// à chaque boucle de jeu
void sprite_update(struct Game *game);
int* conversion(char game_state[MATRIX_HEIGHT][GS_WIDTH]);
#endif
