#ifndef MAIN_LOOP_H
#define MAIN_LOOP_H

#include "main_sdl.h"

// à chaque boucle de jeu
void sprites_update_collide(struct Game *game);
void check_if_move(struct Game *game);
bool check_collision(struct Game *game);
int* conversion(char game_state[MATRIX_HEIGHT][GS_WIDTH]);
void render_rect_sprites_debug(SDL_Renderer *renderer, struct Game *game);  // temporaire
#endif
