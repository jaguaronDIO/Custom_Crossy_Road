#include "array.h"
#include "dependencies.h"
#include "generate.h"
#include "main_sdl.h"

int possible_plays[5][2] = {{-1, 0}, {0, 1}, {0, -1},{0, 0}, {1, 0}}; // haut, droite, gauche, attendre, bas
char possible_moves[5] = {'z', 'd', 'q', ' ', 's'}; // haut, droite, gauche, attendre, bas
char new_line[GS_WIDTH] = {'s', '|', '|', '|', '|', '|', '|', '|', '|', '|', '|'}; // ligne d'arbre pour bloquer les prédictions de l'IA vu que la génération est aléatoire

void ai_update_river(char* river){
    // met à jour la rivière du game_state
    if (CURRENT_SPEED(RIVER_SPEED(river)) == SPEED(RIVER_SPEED(river))) {
        SET_CURRENT_SPEED(RIVER_SPEED(river), 0);
        if (RIVER_TRUNK_NUMBER(river) == 2){
            RIVER_ITH_TRUNK_POSITION(river, 0) = RIVER_ITH_TRUNK_POSITION(river, 0) + 1;
            
            int next_position = RIVER_ITH_TRUNK_POSITION(river, 1) + 1;
            if (next_position - RIVER_ITH_TRUNK_SIZE(river, 1) >= 9){
                RIVER_ITH_TRUNK_POSITION(river, 1) = RIVER_ITH_TRUNK_POSITION(river, 0);
                RIVER_ITH_TRUNK_SIZE(river, 1) = RIVER_ITH_TRUNK_SIZE(river, 0);
                if (RIVER_ITH_TRUNK_POSITION(river, 1) - RIVER_ITH_TRUNK_SIZE(river, 1) < 1) {
                    RIVER_ITH_TRUNK_POSITION(river, 0) = RIVER_ITH_TRUNK_POSITION(river, 1) - RIVER_ITH_TRUNK_SIZE(river, 1) - 1; 
                }
                else {
                    RIVER_ITH_TRUNK_POSITION(river, 0) = 0;
                }
                RIVER_ITH_TRUNK_SIZE(river, 0) = 1;
            }
            else {
                RIVER_ITH_TRUNK_POSITION(river, 1) = next_position;
            }

        }
        else {
            RIVER_ITH_TRUNK_POSITION(river, 0) = RIVER_ITH_TRUNK_POSITION(river, 0) + 1;
            RIVER_ITH_TRUNK_POSITION(river, 1) = RIVER_ITH_TRUNK_POSITION(river, 1) + 1;
            int next_position = RIVER_ITH_TRUNK_POSITION(river, 2) + 1;
            if (next_position - RIVER_ITH_TRUNK_SIZE(river, 2) >= 9){
                RIVER_TRUNK_NUMBER(river) = 2;
            }
            else {
                RIVER_ITH_TRUNK_POSITION(river, 2) = next_position;
            }
        }
    }
    else {
        SET_CURRENT_SPEED(RIVER_SPEED(river), CURRENT_SPEED(RIVER_SPEED(river))+1);
    }
}


void ai_update_game_state(int xlength, int ylength, char game_state[xlength][ylength]){
    // met à jour l'entiereté du game_state
    for (int i = 0; i < xlength; i++){
        if (IS_DYNAMIC(game_state[i])){
            if (IS_ROAD(game_state[i])){
                update_road(game_state[i]);
            }
            else if (IS_RIVER(game_state[i])) {
                ai_update_river(game_state[i]);
            }
            else {
                update_train(game_state[i]);
            }
        }
    }

}

// fonction d'évaluation du minimax
int eval_score(int x, int y, int depth){
    
    // conversion de x matriciel à x jeu : 0 -> 9 ... 9 -> 0
    int score = x+9 - 2*x; 
     // se mettre au centre = + de points
    if (y == 5){
        score += 9;
    } 
    else if (y == 4 || y == 6) { 
        score += 6;
    }
    else if (y == 3 || y == 7) { 
        score += 3;
    }
    else if (y == 2 || y == 8) { 
        score += 1;
    }
    // plus on est profond moins on a de points (et on reste avec un score positif)
    score += MAX_DEPTH - depth; 
    return score;
}

void ai_player_on_trunk(char game_state[MATRIX_HEIGHT_ACCESS][GS_WIDTH], int x, int *y){
    // Met à jour la position du joueur s'il est sur une bûche
  if (IS_RIVER(game_state[x]) && CURRENT_SPEED(RIVER_SPEED(game_state[x])) == SPEED(RIVER_SPEED(game_state[x]))) {
    if (RIVER_DIRECTION(game_state[x]) == 'g' ) { // Si la direction est gauche
        *y = *y-1;
    } else if (RIVER_DIRECTION(game_state[x]) == 'd') { // Si la direction est droite
        *y = *y+1;
    }
  }
}

void ai_move_window(char game_state[MATRIX_HEIGHT_ACCESS][GS_WIDTH], int difficulty, int* x) {
    // fait avancer la fenêtre
    for (int i = MATRIX_HEIGHT_ACCESS - 2; i >= 0; i = i - 1) {
      copy_array(GS_WIDTH, game_state[i], game_state[i + 1]);
    }
    *x += 1;
    copy_array(GS_WIDTH, new_line, game_state[0]); // l'ia ne sait pas ce qu'il y a elle ne doit donc pas prévoir d'y aller
}


// -------------------------------------------------------Partie terminal---------------------------------------------------------------------

int minimax_aux(char game_state[MATRIX_HEIGHT_ACCESS][GS_WIDTH], int x, int y, int depth, int max_depth, int clock, int background_speed, int current_player_score, int player_best_score, char p_matrix[MATRIX_HEIGHT_ACCESS][MATRIX_WIDTH_ACCESS], int i, int difficulty, int true_x, int mem_matrix[MATRIX_HEIGHT_ACCESS][MATRIX_WIDTH_ACCESS][max_depth]){
    // renvoie le score associé à la position (x,y) 

    // on est arrivé au bout de la simulation sans mourir (cas de base) 
    if (depth == max_depth || true_x == 0){
        return eval_score(true_x, y, depth);
    }

    // on a déjà fait ce coup
    if (mem_matrix[x][y][depth] == 1){
        return -1;
    }

    // on se souvient des positions d'appel de la fonction pour pouvoir les stocker ensuite dans la mem matrix si le chemin est valide
    int call_x = x;
    int call_y = y;
    // copies pour éviter de modifier les vrais/ceux des autres appels
    char game_state_copy[MATRIX_HEIGHT_ACCESS][GS_WIDTH];
    char p_matrix_copy[MATRIX_HEIGHT_ACCESS][MATRIX_WIDTH_ACCESS];
    copy_matrix(MATRIX_HEIGHT_ACCESS, GS_WIDTH, game_state, game_state_copy);
    copy_matrix(MATRIX_HEIGHT_ACCESS, MATRIX_WIDTH_ACCESS, p_matrix, p_matrix_copy);

    if (x < 3) {  // on ne le fait qu'une seule fois vu qu'après on ne bouge plus
        ai_move_window(game_state_copy, difficulty, &x);
        create_print_game_state(MATRIX_HEIGHT_ACCESS, GS_WIDTH, game_state_copy, p_matrix_copy);
    }

    // met à jour l'arrière plan AI_SPEED fois (simule l'attente de l'IA)
    for (int j = 0; j < AI_SPEED; j++) {
        if (clock % background_speed == 0) {
            if (i == 60) {
                if (x == 9) {
                    return -1; // le joueur meurt à cause du déplacement de la fenêtre
                }
                i = 0;
                ai_move_window(game_state_copy, difficulty, &x);
            } else {
                i++;
            }
            ai_player_on_trunk(game_state_copy, x, &y);
            ai_update_game_state(MATRIX_HEIGHT_ACCESS, GS_WIDTH, game_state_copy);
            create_print_game_state(MATRIX_HEIGHT_ACCESS, GS_WIDTH, game_state_copy, p_matrix_copy);
        }
        if(valid_move(x, y, MATRIX_HEIGHT_ACCESS, MATRIX_WIDTH_ACCESS, p_matrix_copy) != 10){
            return -1; // coup non valide
        }
        if (j == 0){ // vu qu'on ne va pas bouger ensuite inutile d'essayer de calculer le score à chaque fois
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

    mem_matrix[call_x][call_y][depth] = 1; // le chemin est valide on le stocke donc dans la matrice de mémoisation

    int best_score = -1;
    int current_score = 0;
    int new_x;
    int new_y;
    int new_true_x; // position de l'IA une fois qu'elle à fini ses simualtions (peut être en dehors de la map)
    int new_current_player_score;
    for (int j = 0; j < 5; j++) {
        // tour du joueur
        new_x = x + possible_plays[j][0];
        new_true_x = true_x + possible_plays[j][0];
        new_current_player_score = current_player_score - possible_plays[j][0]; // calcul du score global du jeu (pas le score du minimax)
        new_y = y + possible_plays[j][1];
        if (!((possible_plays[j][1] != 0)&&(valid_move(new_x, new_y, MATRIX_HEIGHT_ACCESS, MATRIX_WIDTH_ACCESS, p_matrix_copy) != 10))){// il n'y a pas de voiture quand on va à droite/gauche 
            current_score = minimax_aux(game_state_copy, new_x, new_y, depth+1, max_depth, clock, background_speed, new_current_player_score, player_best_score, p_matrix_copy, i, difficulty, new_true_x, mem_matrix);
            if (current_score > best_score) {
                best_score = current_score;
            }
        }
    }
    return best_score;
    
    
}

char minimax(char game_state[MATRIX_HEIGHT_ACCESS][GS_WIDTH], int *x, int *y, int max_depth, int clock, int background_speed, int current_player_score, int current_player_best_score, char p_matrix[MATRIX_HEIGHT_ACCESS][MATRIX_WIDTH_ACCESS], int i, int difficulty){
    int best_score = -1;
    int current_score = 0;
    int best_x = *x;
    int best_y = *y;
    int true_x; // position de l'IA une fois qu'elle à fini ses simualtions (peut être en dehors de la map)
    int new_x;
    int new_y;
    int best_index = 3; // attendre par défaut si il n'y a aucun coup valide
    int new_current_player_score;
    int mem_matrix[MATRIX_HEIGHT_ACCESS][MATRIX_WIDTH_ACCESS][max_depth]; // matrice de mémoisation pour le minimax
    while (best_score == -1 && max_depth >= 0) { // tant qu'on a pas trouvé de coup valide
        for (int j = 0; j < 5; j++) {
            new_x = *x + possible_plays[j][0];
            new_y = *y + possible_plays[j][1];
            if (!((possible_plays[j][1] != 0)&&(valid_move(new_x, new_y, MATRIX_HEIGHT_ACCESS, MATRIX_WIDTH_ACCESS, p_matrix) != 10))){// il n'y a pas de voiture/eau quand on va à droite/gauche 
                true_x = new_x;
                new_current_player_score = current_player_score - possible_plays[j][0]; // calcul du score global du jeu (pas le score du minimax)
                set_zero_3d_matrix(MATRIX_HEIGHT_ACCESS, MATRIX_WIDTH_ACCESS, max_depth, mem_matrix); // réinitialise la matrice de mémoisation
                current_score = minimax_aux(game_state, new_x, new_y, 0, max_depth, clock, background_speed, new_current_player_score, current_player_best_score, p_matrix, i, difficulty, true_x, mem_matrix);
                if (current_score > best_score) {
                    best_score = current_score;
                    best_x = new_x;
                    best_y = new_y;
                    best_index = j;
                }
            }
        }
        max_depth -= 1; // on diminue la profondeur de recherche jusqu'à ce qu'on trouve un coup valide
    }
    
    *x = best_x;
    *y = best_y;
    return possible_moves[best_index]; // renvoie le meilleur coup
}


// --------------------------------------------------------------Partie SDL-------------------------------------------------------------


void follow_sdl_display(char game_state[GS_HEIGHT][GS_WIDTH], char p_matrix[MATRIX_HEIGHT_ACCESS][MATRIX_WIDTH_ACCESS]) {
    // rajoute des voitures si besoin est, pour suivre ce qui se passe sur l'affichage sdl
    int clock_diff = 3;
    int indices[MATRIX_WIDTH_ACCESS];
    for(int i = 0 ; i < GS_HEIGHT; i++){
        set_zero_array(MATRIX_HEIGHT_ACCESS, indices); // on réinitialise le tableau d'indices à chaque toutr de boucle
        if ( IS_ROAD(game_state[i]) && 
        (CURRENT_SPEED(ROAD_SPEED(game_state[i])) >= SPEED(ROAD_SPEED(game_state[i])) - clock_diff)  ) {
            for (int j = 0 ; j<MATRIX_WIDTH_ACCESS; j++) {
                if (p_matrix[i][j] == 'v') {
                    if (ROAD_DIRECTION(game_state[i]) == 'd') {
                        indices[(j+1)%MATRIX_WIDTH_ACCESS] = 1; // on marque les indices où il va falloir mettre une nouvelle voiture
                    }
                    else {
                        if (j == 0) {
                            indices[MATRIX_WIDTH_ACCESS-1] = 1; // on marque les indices où il va falloir mettre une nouvelle voiture
                        }
                        else {
                            indices[j-1] = 1; // on marque les indices où il va falloir mettre une nouvelle voiture
                        }
                    }
                }
            }
        }
        else if ( IS_ROAD(game_state[i]) && 
        ((CURRENT_SPEED(ROAD_SPEED(game_state[i])) <= clock_diff)) ) {
            for (int j = 0 ; j<MATRIX_WIDTH_ACCESS; j++) {
                if (p_matrix[i][j] == 'v') {
                    if (ROAD_DIRECTION(game_state[i]) == 'g') {
                        indices[(j+1)%MATRIX_WIDTH_ACCESS] = 1; // on marque les indices où il va falloir mettre une nouvelle voiture
                    }
                    else {
                        if (j == 0) {
                            indices[MATRIX_WIDTH_ACCESS-1] = 1; // on marque les indices où il va falloir mettre une nouvelle voiture
                        }
                        else {
                            indices[j-1] = 1; // on marque les indices où il va falloir mettre une nouvelle voiture
                        }
                    }
                }
            }
        }
        for (int k = 0; k<MATRIX_WIDTH_ACCESS; k++) {
            if (indices[k] == 1 || i == 8 || i == 9) { // les deux premières lignes signifient la mort en sdl
                p_matrix[i][k] = 'v'; // on place les voitures à ajouter
            }
        }
    }
}






int sdl_minimax_aux(char game_state[MATRIX_HEIGHT_ACCESS][GS_WIDTH], int x, int y, int depth, int max_depth, int clock, int background_speed, int current_player_score, int player_best_score, char p_matrix[MATRIX_HEIGHT_ACCESS][MATRIX_WIDTH_ACCESS], int i, int difficulty, int true_x, int mem_matrix[MATRIX_HEIGHT_ACCESS][MATRIX_WIDTH_ACCESS][max_depth]){
    // renvoie le score associé à la position (x,y) 

    // on est arrivé au bout de la simulation sans mourir (cas de base) 
    if (depth == max_depth || true_x == 0){
        return eval_score(true_x, y, depth);
    }

    // on a déjà fait ce coup
    if (mem_matrix[x][y][depth] == 1){
        return -1;
    }

    // on se souvient des positions d'appel de la fonction pour pouvoir les stocker ensuite dans la mem matrix si le chemin est valide
    int call_x = x;
    int call_y = y;
    // copies pour éviter de modifier les vrais/ceux des autres appels
    char game_state_copy[MATRIX_HEIGHT_ACCESS][GS_WIDTH];
    char p_matrix_copy[MATRIX_HEIGHT_ACCESS][MATRIX_WIDTH_ACCESS];
    copy_matrix(MATRIX_HEIGHT_ACCESS, GS_WIDTH, game_state, game_state_copy);
    copy_matrix(MATRIX_HEIGHT_ACCESS, MATRIX_WIDTH_ACCESS, p_matrix, p_matrix_copy);

    if (x < 3) {  // on ne le fait qu'une seule fois vu qu'après on ne bouge plus
        ai_move_window(game_state_copy, difficulty, &x);
        create_print_game_state(MATRIX_HEIGHT_ACCESS, GS_WIDTH, game_state_copy, p_matrix_copy);
        follow_sdl_display(game_state_copy, p_matrix_copy); // met à jour les voitures pour suivre ce qui se passe sur l'affichage sdl

    }

    // met à jour l'arrière plan AI_SPEED fois (simule l'attente de l'IA)
    for (int j = 0; j < AI_SPEED; j++) {
        if (clock % background_speed == 0) {
            if (i == 60) {
                if (x == 9) {
                    return -1; // le joueur meurt à cause du déplacement de la fenêtre
                }
                i = 0;
                ai_move_window(game_state_copy, difficulty, &x);
            } else {
                i++;
            }
            ai_player_on_trunk(game_state_copy, x, &y);
            ai_update_game_state(MATRIX_HEIGHT_ACCESS, GS_WIDTH, game_state_copy);
            create_print_game_state(MATRIX_HEIGHT_ACCESS, GS_WIDTH, game_state_copy, p_matrix_copy);
            follow_sdl_display(game_state_copy, p_matrix_copy); // met à jour les voitures pour suivre ce qui se passe sur l'affichage sdl
        }
        if(valid_move(x, y, MATRIX_HEIGHT_ACCESS, MATRIX_WIDTH_ACCESS, p_matrix_copy) != 10){
            return -1; // coup non valide
        }
        if (j == 0){ // vu qu'on ne va pas bouger ensuite inutile d'essayer de calculer le score à chaque fois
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

    mem_matrix[call_x][call_y][depth] = 1; // le chemin est valide on le stocke donc dans la matrice de mémoisation

    int best_score = -1;
    int current_score = 0;
    int new_x;
    int new_y;
    int new_true_x; // position de l'IA une fois qu'elle à fini ses simualtions (peut être en dehors de la map)
    int new_current_player_score;
    for (int j = 0; j < 5; j++) {
        // tour du joueur
        new_x = x + possible_plays[j][0];
        new_true_x = true_x + possible_plays[j][0];
        new_current_player_score = current_player_score - possible_plays[j][0]; // calcul du score global du jeu (pas le score du minimax)
        new_y = y + possible_plays[j][1];
        if (!((possible_plays[j][1] != 0)&&(valid_move(new_x, new_y, MATRIX_HEIGHT_ACCESS, MATRIX_WIDTH_ACCESS, p_matrix_copy) != 10))){// il n'y a pas de voiture quand on va à droite/gauche 
            current_score = sdl_minimax_aux(game_state_copy, new_x, new_y, depth+1, max_depth, clock, background_speed, new_current_player_score, player_best_score, p_matrix_copy, i, difficulty, new_true_x, mem_matrix);
            if (current_score > best_score) {
                best_score = current_score;
            }
        }
    }
    return best_score;
    
    
}









char sdl_minimax(char game_state[MATRIX_HEIGHT_ACCESS][GS_WIDTH], int x, int y, int max_depth, int clock, int background_speed, int current_player_score, int current_player_best_score, char p_matrix[MATRIX_HEIGHT_ACCESS][MATRIX_WIDTH_ACCESS], int i, int difficulty){
    int best_score = -1;
    int current_score = 0;
    int best_x = x;
    int best_y = y;
    int true_x; // position de l'IA une fois qu'elle à fini ses simualtions (peut être en dehors de la map)
    int new_x;
    int new_y;
    int best_index = 3; // attendre par défaut si il n'y a aucun coup valide
    int new_current_player_score;
    int mem_matrix[MATRIX_HEIGHT_ACCESS][MATRIX_WIDTH_ACCESS][max_depth]; // matrice de mémoisation pour le minimax
    while (best_score == -1 && max_depth >= 0) { // tant qu'on a pas trouvé de coup valide
        for (int j = 0; j < 5; j++) {
            new_x = x + possible_plays[j][0];
            new_y = y + possible_plays[j][1];
            if (!((possible_plays[j][1] != 0)&&(valid_move(new_x, new_y, MATRIX_HEIGHT_ACCESS, MATRIX_WIDTH_ACCESS, p_matrix) != 10))){// il n'y a pas de voiture/eau quand on va à droite/gauche 
                true_x = new_x;
                new_current_player_score = current_player_score - possible_plays[j][0]; // calcul du score global du jeu (pas le score du minimax)
                set_zero_3d_matrix(MATRIX_HEIGHT_ACCESS, MATRIX_WIDTH_ACCESS, max_depth, mem_matrix); // réinitialise la matrice de mémoisation
                current_score = sdl_minimax_aux(game_state, new_x, new_y, 0, max_depth, clock, background_speed, new_current_player_score, current_player_best_score, p_matrix, i, difficulty, true_x, mem_matrix);
                if (current_score > best_score) {
                    best_score = current_score;
                    best_x = new_x;
                    best_y = new_y;
                    best_index = j;
                }
            }
        }
        max_depth -= 1; // on diminue la profondeur de recherche jusqu'à ce qu'on trouve un coup valide
    }
    return possible_moves[best_index]; // renvoie le meilleur coup
}