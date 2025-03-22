#include "main_loop.h"

// Variables pour les déplacements : pour éviter de bouger plusieurs fois en une seule pression
bool move_up_auth;
bool move_down_auth;
bool move_left_auth;
bool move_right_auth;
// coordonnées de la case où commence le sprite (0 0 = en haut à gauche)
int sprite_x_matrix = (int)(MATRIX_WIDTH_ACCESS / 2);
int sprite_y_matrix = MATRIX_HEIGHT_ACCESS - 2;

// Fonction gestionnaire des déplacements
void check_if_move(struct Game *game) {
    
    if ((game->keystate[SDL_SCANCODE_UP] || game->keystate[SDL_SCANCODE_W])) {
        if (move_up_auth) {
            sprite_y_matrix --;  // on monte d'une case mais normalement c'est la version du terminal qui gère ça (à adapter)
            move_up_auth = false;
        }
    }
    else {
        move_up_auth = true;
    }
    if ((game->keystate[SDL_SCANCODE_DOWN] || game->keystate[SDL_SCANCODE_S])) {
        if (move_down_auth) {
            sprite_y_matrix ++;
            move_down_auth = false;
        }
    }
    else {
        move_down_auth = true;
    }
    if ((game->keystate[SDL_SCANCODE_LEFT] || game->keystate[SDL_SCANCODE_A])) {
        if (move_left_auth) {
            sprite_x_matrix --;
            move_left_auth = false;
        }
    }
    else {
        move_left_auth = true;
    }
    if ((game->keystate[SDL_SCANCODE_RIGHT] || game->keystate[SDL_SCANCODE_D])) {
        if (move_right_auth) {
            sprite_x_matrix ++;
            move_right_auth = false;
        }
    }
    else {
        move_right_auth = true;
    }
}


void sprites_update(struct Game *game) {
    // mise à jour du sprite principal (le poulet)
    game->sprite_rect.x = (sprite_x_matrix * TILE_MOD_WIDTH) - ((SPRITE_WIDTH - TILE_MOD_WIDTH) / 2); // Centrage horizontal
    game->sprite_rect.y = (sprite_y_matrix * TILE_MOD_HEIGHT) - ((SPRITE_HEIGHT - TILE_MOD_HEIGHT) / 2); // Centrage vertical
    game->sprite_rect.w = SPRITE_WIDTH;
    game->sprite_rect.h = SPRITE_HEIGHT;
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
