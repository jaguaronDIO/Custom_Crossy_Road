#include "main_loop.h"

void sprite_update(struct Game *game) {

    // mode QWERTY ...
    if ((game->keystate[SDL_SCANCODE_UP] || game->keystate[SDL_SCANCODE_W]) && game->sprite_rect.y > 0) {
        game->sprite_rect.y -= game->sprite_vel;
    }
    if ((game->keystate[SDL_SCANCODE_DOWN] || game->keystate[SDL_SCANCODE_S]) && game->sprite_rect.y + game->sprite_rect.h < SCREEN_HEIGHT) {
        game->sprite_rect.y += game->sprite_vel;
    }
    if ((game->keystate[SDL_SCANCODE_LEFT] || game->keystate[SDL_SCANCODE_A]) && game->sprite_rect.x > 0) {
        game->sprite_rect.x -= game->sprite_vel;
    }
    if ((game->keystate[SDL_SCANCODE_RIGHT] || game->keystate[SDL_SCANCODE_D]) && game->sprite_rect.x + game->sprite_rect.w < SCREEN_WIDTH) {
        game->sprite_rect.x += game->sprite_vel;
    }
}

// Conversion du game_state en matrice de nombres
int* conversion(char game_state[MATRIX_HEIGHT][GS_WIDTH]) {
    static int ground_matrix[MATRIX_HEIGHT][MATRIX_WIDTH];
    
    int grass_modulo = 0;  // pour alterner les textures de l'herbe
    int road_modulo = 0;  // pour alterner les textures de la route

    for (int i = 0; i < MATRIX_HEIGHT; i++) {  // pour chaque ligne du game_state on va la convertir en texture de sol
        if (game_state[i][1] == 'r'){  // si la ligne est une route
            for (int j = 0; j < MATRIX_WIDTH; j++) {
                if (road_modulo == 0) {
                    ground_matrix[i][j] = ROAD_1;
                }
                else {
                    ground_matrix[i][j] = ROAD_2;
                    road_modulo = 0;
                }
                road_modulo ++;
                
            }
        }
        else if (game_state[i][1] == 'e') {  // une rivière
            for (int j = 0; j < MATRIX_WIDTH; j++) {
                ground_matrix[i][j] = WATER;
            }
        }
        else if (game_state[i][1] == 't') {  // une voie ferrée
            for (int j = 0; j < MATRIX_WIDTH; j++) {
                ground_matrix[i][j] = TRACK;
            }
        }
        else {  // parcourir pour lignes non dynamiques
                if (game_state[i][1] == 'o' || game_state[i][1] == '|' || game_state[i][1] == '#') {  // pour l'herbe
                    for (int j = 0; j < MATRIX_WIDTH; j++) {
                        if (grass_modulo == 0) {
                            ground_matrix[i][j] = GRASS;
                            
                        }
                        else {
                            ground_matrix[i][j] = GRASS_bis;
                        }
                    }
                }
                else if (game_state[i][1] == 'u' || game_state[i][1] == '~') {  // pour les rivières statiques
                    for (int j = 0; j < MATRIX_WIDTH; j++) {
                        ground_matrix[i][j] = WATER;
                    }
                }
                else {  // si on ne trouve pas de correspondance, on met la texture par défaut
                    for (int j = 0; j < MATRIX_WIDTH; j++) {
                        ground_matrix[i][j] = DEFAULT;
                    }
                }
                grass_modulo = (grass_modulo + 1) % 2;  // on alterne les textures de l'herbe
        }
        road_modulo = 0; // on réinitialise le modulo pour les routes sinon bug graphique à la prochaine ligne de route
    }
    return (int*)ground_matrix;
}
