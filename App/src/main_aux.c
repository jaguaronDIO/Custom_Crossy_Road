#include "main_aux.h"
#include "main_sdl.h"




void try_generate_coin_line(int row_index, char* line, int coin_map[MATRIX_HEIGHT_ACCESS][MATRIX_WIDTH_ACCESS]) {
    if (!IS_STATIC(line)) return; 


    if (IS_FOREST(line)) {
        if (rand() % 2 == 0) { // 50% chance
            int tries = 5;
            while (tries--) {
                int coin_pos = 1 + (rand() % 10); // entre 1 et 10
                if (line[coin_pos] == '#') {
                    coin_map[row_index][coin_pos-1] = 1;
                    break;
                }
            }
        }
    }

    if (IS_WATERLILY(line)) {
        if (rand() % 2 == 0) { // 50% chance
            int tries = 5;
            while (tries--) {
                int coin_pos = 1 + (rand() % 10); // entre 1 et 10
                if (line[coin_pos] == 'u') {
                    coin_map[row_index][coin_pos-1] = 1;
                    break;
                }
            }
        }
    }


}

void clear_coin_map(int coin_map[MATRIX_HEIGHT_ACCESS][MATRIX_WIDTH_ACCESS]) {
    for (int i = 0; i < MATRIX_HEIGHT_ACCESS; i++) {
        for (int j = 0; j < MATRIX_WIDTH_ACCESS; j++) {
            coin_map[i][j] = 0;
        }
    }
}

void move_window(int xlength, int ylength, char game_state[MATRIX_HEIGHT_ACCESS][GS_WIDTH], int difficulty, int coin_map[MATRIX_HEIGHT_ACCESS][MATRIX_WIDTH_ACCESS], bool static_mode) {
    // fait avancer la fenêtre
    for (int i = MATRIX_HEIGHT_ACCESS - 2; i >= 0; i = i - 1) {
      copy_array(GS_WIDTH, game_state[i], game_state[i + 1]);
      int_copy_array(MATRIX_WIDTH_ACCESS, coin_map[i], coin_map[i + 1]);
    }
    x++;

    for (int j = 0; j < MATRIX_WIDTH_ACCESS; j++) {
        coin_map[0][j] = 0;             // Réinitialisation de la première ligne
    }

    generate_new_line(game_state[1], game_state[0], difficulty, static_mode);
    try_generate_coin_line(0, game_state[0], coin_map); 

}

void player_on_trunk(int xlength, int ylength, char game_state[MATRIX_HEIGHT_ACCESS][GS_WIDTH]){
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




void save_data(const char* filename, int* coins, int possessed_skin[AMOUNT_OF_SKIN],int* best_score) {
    FILE* file = fopen(filename, "w");
    if (file == NULL) return;
    for (int i = 0; i < AMOUNT_OF_SKIN; i++) {
        fprintf(file, "%d\n", possessed_skin[i]);
    }
    fprintf(file, "%d\n", *coins);
    fprintf(file, "%d", *best_score);
    fclose(file);
}


void load_or_init_data(const char* filename, int possessed_skin[], int* coin_collected, int* best_score) {
    FILE* file = fopen(filename, "r");

    if (file == NULL) {
        // Valeurs par défaut
        for (int i = 0; i < AMOUNT_OF_SKIN; i++) {
            possessed_skin[i] = 0;
        }
        possessed_skin[0] = 1;  // Skin de base débloqué
        *coin_collected = 0;
        *best_score = 0;

        // Écriture des valeurs par défaut dans le fichier
        file = fopen(filename, "w");
        if (file == NULL) return; // fail-safe

        for (int i = 0; i < AMOUNT_OF_SKIN; i++) {
            fprintf(file, "%d\n", possessed_skin[i]);
        }
        fprintf(file, "%d\n", *coin_collected);
        fprintf(file, "%d", *best_score); // PAS de \n à la fin pour éviter ligne vide
        fclose(file);
    } else {
        for (int i = 0; i < AMOUNT_OF_SKIN; i++) {
            fscanf(file, "%d", &possessed_skin[i]);
        }
        fscanf(file, "%d", coin_collected);
        fscanf(file, "%d", best_score);
        fclose(file);
    }
}



 


// ----------------------------------------------------

void save_best_score(int best_score) {
    FILE *file = fopen("bin/save.txt", "w");
    if (file == NULL) {
        printf("Erreur création fichier\n");
        return;
    }
    fprintf(file, "%d\n", best_score);
    if (fclose(file) != 0) {
        perror("Erreur lors de la fermeture du fichier");
        return;
    }
}

int load_best_score(void) {
    FILE *file = fopen("bin/save.txt", "r");
    if (file == NULL) {
        printf("Erreur chargement fichier\n");
        return 0;
    }
    int best_score = 0;
    fscanf(file, "%d", &best_score);
    if (fclose(file) != 0) {
        perror("Erreur lors de la fermeture du fichier");
        return 0;
    }
    if (best_score < 0) {
        best_score = 0;
    }
    return best_score;
}
