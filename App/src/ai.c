#include "dependencies.h"
#include <assert.h>

// int true_x = 0; // position de l'IA une fois qu'elle à fini ses simualtions (peut être en dehors de la map)

// fonction d'évaluation du minimax
int eval_score(int x, int y){
    // position x + points pour le centre
    int score = x+9 - 2*x; // conversion de x matriciel à x jeu : 0 -> 9 ... 9 -> 0
    if (y == 5 || y == 4){ // se mettre au centre = + de points
        return score + 2;
    } 
    else if (y == 3 || y == 6) { // se mettre a peu près au centre = + de points
        return score + 1;
    }
    else {
        return score;
    }
}

void ai_player_on_trunk(char game_state[MATRIX_HEIGHT_ACCESS][GS_WIDTH], char p_matrix[MATRIX_HEIGHT_ACCESS][MATRIX_WIDTH_ACCESS], int *x, int *y){
    // Met à jour la position du joueur s'il est sur une bûche
  if (IS_RIVER(game_state[*x]) && CURRENT_SPEED(RIVER_SPEED(game_state[*x])) == SPEED(RIVER_SPEED(game_state[*x]))) {
    if (RIVER_DIRECTION(game_state[*x]) == 'g' ) { // Si la direction est gauche
        *y = *y-1;
    } else if (RIVER_DIRECTION(game_state[*x]) == 'd') { // Si la direction est droite
        *y = *y+1;
    }
  }
}

int minimax_aux(int xlength, int ylength, char game_state[xlength][ylength], int x, int y, int depth, int max_depth, int clock, int background_speed, int current_player_score, int player_best_score, char p_matrix[MATRIX_HEIGHT_ACCESS][MATRIX_WIDTH_ACCESS], int i, int difficulty){
    // renvoie le score associé à la position (x,y) 

    if(valid_move(x, y, MATRIX_HEIGHT_ACCESS, MATRIX_WIDTH_ACCESS, p_matrix) != 10){
        return -1; // coup non valide
    }

    // cas de base
    if (depth == max_depth){ 
        return eval_score(x, y);
    }

    char game_state_copy[xlength][ylength];
    char p_matrix_copy[MATRIX_HEIGHT_ACCESS][MATRIX_WIDTH_ACCESS];
    copy_matrix(xlength, ylength, game_state, game_state_copy);
    copy_matrix(xlength, ylength, p_matrix, p_matrix_copy);
    unsigned int saved_random_seed = get_random_seed(); // pour retourner à la seed d'avant la simulation une fois celle-ci terminée

    // met à jour l'arrière plan AI_SPEED fois (simule l'attente de l'IA)
    for (int i = 0; i < AI_SPEED; i++) {
        increase_random_seed();
        if (clock % background_speed == 0) {
            if (i == 60) {
                i = 0;
                move_window(MATRIX_HEIGHT_ACCESS, GS_WIDTH, game_state_copy, difficulty);
            } else {
                i++;
            }
            ai_player_on_trunk(game_state_copy, p_matrix_copy, &x, &y);
            update_game_state(xlength, ylength, game_state_copy);
            create_print_game_state(MATRIX_HEIGHT_ACCESS, GS_WIDTH, game_state_copy, p_matrix_copy);
            if (x < 3) {  // Si le joueur est en haut de l'écran afin qu'il puisse toujours avancer sans être freiner par le défilement automatique
                move_window(MATRIX_HEIGHT_ACCESS, GS_WIDTH, game_state_copy, difficulty);
                create_print_game_state(MATRIX_HEIGHT_ACCESS, GS_WIDTH, game_state_copy, p_matrix_copy);
            }
            if(valid_move(x, y, MATRIX_HEIGHT_ACCESS, MATRIX_WIDTH_ACCESS, p_matrix_copy) != 10){
                set_random_seed(saved_random_seed); // on retourne à la seed d'avant la simulation
                return -1; // coup non valide
            }
            // calcul du score global du jeu (pas le score du minimax) 
            if (current_player_score > player_best_score) {
                player_best_score = current_player_score;
            }
            // gestion de la difficulté
            if (player_best_score > 250) {
                background_speed = 1;
            }
            else if (player_best_score > 200) {
                difficulty = 2;
            }
            else if (player_best_score > 150) {
                background_speed = 2;
            }
            else if (player_best_score > 100) {
                difficulty = 1;
            }
            else if (player_best_score > 50) {
                background_speed = 3;
            }
        }
        clock++;
    }

    create_print_game_state(MATRIX_HEIGHT_ACCESS, GS_WIDTH, game_state_copy, p_matrix_copy);

    if(valid_move(x, y, MATRIX_HEIGHT_ACCESS, MATRIX_WIDTH_ACCESS, p_matrix_copy) == 10){ // collisions

        int possible_plays[5][2] = {{-1, 0}, {0, 1}, {0, -1},{0, 0}, {1, 0}}; // haut, droite, gauche, attendre, bas
        int best_score = -1;
        int current_score = 0;
        int new_x;
        int new_y;
        for (int i = 0; i < 5; i++) {
            new_x = x + possible_plays[i][0]; // tour du joueur
            current_player_score += possible_plays[i][0]; // ajout au score global
            new_y = y + possible_plays[i][1];
            if (!((possible_plays[i][1] != 0)&&(valid_move(new_x, new_y, MATRIX_HEIGHT_ACCESS, MATRIX_WIDTH_ACCESS, p_matrix_copy) != 10))){// il n'y a pas de voiture quand on va à droite/gauche 
                current_score = minimax_aux(xlength, ylength, game_state_copy, new_x, new_y, depth+1, max_depth, clock, background_speed, current_player_score, player_best_score, p_matrix_copy, i, difficulty);
                if (current_score > best_score) {
                    best_score = current_score;
                }
            }
        }
        set_random_seed(saved_random_seed); // on retourne à la seed d'avant la simulation
        return best_score;
    }
    else {
        set_random_seed(saved_random_seed); // on retourne à la seed d'avant la simulation
        return -1; // coup non valide
    }
    
}

char minimax(int xlength, int ylength, char game_state[xlength][ylength], int *x, int *y, int max_depth, int clock, int background_speed, int current_player_score, int current_player_best_score, char p_matrix[MATRIX_HEIGHT_ACCESS][MATRIX_WIDTH_ACCESS], int i, int difficulty){
    int possible_plays[5][2] = {{-1, 0}, {0, 1}, {0, -1},{0, 0}, {1, 0}}; // haut, droite, gauche, attendre, bas
    char possible_moves[5] = {'z', 'd', 'q', ' ', 's'}; // haut, droite, gauche, attendre, bas
    int best_score = -1;
    int current_score = 0;
    int best_x = *x;
    int best_y = *y;
    int new_x;
    int new_y;
    int best_index = 0;
    for (int i = 0; i < 5; i++) {
        new_x = *x + possible_plays[i][0];
        new_y = *y + possible_plays[i][1];
        if (!((possible_plays[i][1] != 0)&&(valid_move(new_x, new_y, MATRIX_HEIGHT_ACCESS, MATRIX_WIDTH_ACCESS, p_matrix) != 10))){// il n'y a pas de voiture/eau quand on va à droite/gauche 
            current_score = minimax_aux(xlength, ylength, game_state, new_x, new_y, 0, max_depth, clock, background_speed, current_player_score, current_player_best_score, p_matrix, i, difficulty);
            FILE *file = fopen("log.txt", "a");
            fprintf(file, "score[%c] : %d\n", possible_moves[i], current_score);
            fclose(file);
            if (current_score > best_score) {
                best_score = current_score;
                best_x = new_x;
                best_y = new_y;
                best_index = i;
            }
        }
    }
    *x = best_x;
    *y = best_y;
    assert(abs(*x - best_x) <= 1 && abs(*y - best_y) <= 1); // vérifie que le coup est valide
    return possible_moves[best_index]; // renvoie le meilleur coup
}
