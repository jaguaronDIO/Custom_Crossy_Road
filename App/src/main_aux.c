#include "dependencies.h"


void move_window(int xlength, int ylength, char game_state[MATRIX_HEIGHT_ACCESS][GS_WIDTH], int difficulty) {
    // fait avancer la fenêtre
    for (int i = MATRIX_HEIGHT_ACCESS - 2; i >= 0; i = i - 1) {
      copy_array(GS_WIDTH, game_state[i], game_state[i + 1]);
    }
    x++;
    generate_new_line(game_state[1], game_state[0], difficulty);
}
  
void player_on_trunk(int xlength, int ylength, char game_state[MATRIX_HEIGHT_ACCESS][GS_WIDTH], char p_matrix[MATRIX_HEIGHT_ACCESS][MATRIX_WIDTH_ACCESS]){
    // Met à jour la position du joueur s'il est sur une bûche
  if (IS_RIVER(game_state[x]) && CURRENT_SPEED(RIVER_SPEED(game_state[x])) == SPEED(RIVER_SPEED(game_state[x]))) {
    if (RIVER_DIRECTION(game_state[x]) == 'g' ) { // Si la direction est gauche
        if (y > 0) {
            y--;
        } else {
            game_over = 1; // Indique que le jeu doit se terminer
        }
    } else if (RIVER_DIRECTION(game_state[x]) == 'd') { // Si la direction est droite
        if (y < xlength - 1) {
            y++;
        } else {
            game_over = 1; // Indique que le jeu doit se terminer
        }
    }
  }
}
  
int valid_move(int new_x, int new_y, int xlength, int ylength, char p_matrix[MATRIX_HEIGHT_ACCESS][MATRIX_WIDTH_ACCESS]) {
    // vérifie si le mouvement est dans le terrain
    if (new_x < 0 || new_x >= xlength || new_y < 0 || new_y >= ylength) {
      return 0;
    }
  
      // Si c'est un arbre (|), un rocher (o), une voiture (v), un train (t) ou de l'eau (~) on ne peut pas se déplacer
      // renvoie 0 si on ne peut pas se déplacer
      // renvoie 1 si le coup est mortel
  
      if (p_matrix[new_x][new_y] == '|') {
          return 0;
      }
      if (p_matrix[new_x][new_y] == 'v') {
          return 1;
      }
      if (p_matrix[new_x][new_y] == 'o') {
          return 0;
      }
          if (p_matrix[new_x][new_y] == 't') {
          return 1;
      }
          if (p_matrix[new_x][new_y] == '~') {
          return 1;
      }
  
      return 10;
}
