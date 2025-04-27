#include "main.h" // dependencies

// void game_state_to_collision_matrix(int xlength, int ylength, char game_state[xlength][ylength], char p_matrix[MATRIX_HEIGHT_ACCESS][MATRIX_WIDTH_ACCESS], int collision_matrix[MATRIX_HEIGHT_ACCESS][MATRIX_WIDTH_ACCESS]) {
//     // Convertit le game_state en matrice de collision
//     create_print_game_state(MATRIX_HEIGHT_ACCESS, GS_WIDTH, game_state, p_matrix);
//     for (int i = 0; i < MATRIX_HEIGHT_ACCESS; i++) {
//         for (int j = 0; j < MATRIX_WIDTH_ACCESS; j++) {
//             if (p_matrix[i][j] == '|' || p_matrix[i][j] == 'o' || p_matrix[i][j] == 'v' || p_matrix[i][j] == 't' || p_matrix[i][j] == '~') {
//                 collision_matrix[i][j] = 1; // obstacle
//             }
//             else {
//                 collision_matrix[i][j] = 0; // case accessible
//             }
//         }
//     }
// }

int eval_score(int x, int y){
    if (y == 5 || y == 4){
        return x + 2;
    }
    else if (y == 3 || y == 6) {
        return x + 1;
    }
    else {
        return x;
    }
}

// int simulation(int x, int y, int xlength, int ylength, char game_state[xlength][ylength], char p_matrix[MATRIX_HEIGHT_ACCESS][MATRIX_WIDTH_ACCESS]) {
//     // Simule le mouvement du joueur
//     if (valid_move(x, y, MATRIX_HEIGHT_ACCESS, MATRIX_WIDTH_ACCESS, p_matrix) == 10) {
//         return 1; // valide
//     }
//     else {
//         return 0; // non valide
//     }
// }

void ai_player_on_trunk(int xlength, int ylength, char game_state[MATRIX_HEIGHT_ACCESS][GS_WIDTH], char p_matrix[MATRIX_HEIGHT_ACCESS][MATRIX_WIDTH_ACCESS], int *x, int *y){
    // Met à jour la position du joueur s'il est sur une bûche
  if (IS_RIVER(game_state[*x]) && CURRENT_SPEED(RIVER_SPEED(game_state[*x])) == SPEED(RIVER_SPEED(game_state[*x]))) {
    if (RIVER_DIRECTION(game_state[*x]) == 'g' ) { // Si la direction est gauche
        if (*y > 0) {
            *y = *y-1;
        } else {
            game_over = 1; // Indique que le jeu doit se terminer
        }
    } else if (RIVER_DIRECTION(game_state[*x]) == 'd') { // Si la direction est droite
        if (*y < xlength - 1) {
            *y = *y+1;
        } else {
            game_over = 1; // Indique que le jeu doit se terminer
        }
    }
  }
}

int minimax_aux(int xlength, int ylength, char game_state[xlength][ylength], int x, int y, int depth, int max_depth, int clock, int background_speed, int current_player_score, int player_best_score, char p_matrix[MATRIX_HEIGHT_ACCESS][MATRIX_WIDTH_ACCESS]){
    // renvoie le score associé à la position (x,y) 

    // cas de base
    if (depth == max_depth){ 
        return eval_score(x, y);
    }

    // met à jour l'arrière plan (tour de l'arrière plan)
    if (clock % background_speed == 0) {
        ai_player_on_trunk(MATRIX_HEIGHT_ACCESS, GS_WIDTH, game_state, p_matrix, &x, &y);
        update_game_state(xlength, ylength, game_state);
    }

    create_print_game_state(MATRIX_HEIGHT_ACCESS, GS_WIDTH, game_state, p_matrix);

    if(valid_move(x, y, MATRIX_HEIGHT_ACCESS, MATRIX_WIDTH_ACCESS, p_matrix) == 10){ // collisions

        // calcul du score global du jeu (pas le score du minimax) 
        if (current_player_score > player_best_score) {
            player_best_score = current_player_score;
        }

        // gestion de la difficulté
        if (player_best_score > 250) {
            background_speed = 1;
        }
        else if (best_score > 150) {
            background_speed = 2;
        }
        else if (best_score > 50) {
            background_speed = 3;
        }

        int possible_plays[5][2] = {{1, 0}, {-1, 0}, {0, 1}, {0, -1}, {0, 0}}; // bas, haut, droite, gauche, attendre
        int best_score = -1;
        int current_score = 0;
        int new_x;
        int new_y;
        for (int i = 0; i < 5; i++) {
            new_x = x + possible_plays[i][0]; // tour du joueur
            player_best_score = current_player_score + possible_plays[i][0]; // ajout au score global
            new_y = y + possible_plays[i][1];
            current_score = minimax_aux(xlength, ylength, game_state, new_x, new_y, depth+1, max_depth, clock+1, background_speed, current_player_score, player_best_score, p_matrix);
            if (current_score > best_score) {
                best_score = current_score;
            }
        }

        return best_score;
    }
    else {
        return -1; // coup non valide
    }
    
}

void minimax(int xlength, int ylength, char game_state[xlength][ylength], int *x, int *y, int max_depth, int clock, int background_speed, int current_player_score, int current_player_best_score, char p_matrix[MATRIX_HEIGHT_ACCESS][MATRIX_WIDTH_ACCESS]){
    int possible_plays[5][2] = {{1, 0}, {-1, 0}, {0, 1}, {0, -1}, {0, 0}}; // bas, haut, droite, gauche, attendre
    int best_score = -1;
    int current_score = 0;
    int best_x = *x;
    int best_y = *y;
    int new_x;
    int new_y;
    create_print_game_state(MATRIX_HEIGHT_ACCESS, GS_WIDTH, game_state, p_matrix);
    for (int i = 0; i < 5; i++) {
        new_x = *x + possible_plays[i][0];
        new_y = *y + possible_plays[i][1];
        current_score = minimax_aux(xlength, ylength, game_state, new_x, new_y, 0, max_depth, clock, background_speed, current_player_score, current_player_best_score, p_matrix);
        if (current_score > best_score) {
            best_score = current_score;
            best_x = new_x;
            best_y = new_y;
        }
    }
    *x = best_x;
    *y = best_y;
}
