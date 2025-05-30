#include "generate.h"
#include "main_aux.h"

// fonctions pour générer le game_state

void generate_forest(char *line){
    // génère une ligne statique pour le game_state avec des arbres, de l'herbe et des pierres

    LINE_STATE(line) = 's'; // la ligne est statique pas besoin de l'update
    int randint;
    for (int i = 0; i < 10; i++){
        randint = rand() % 6;
        if (randint == 0){
            ITH_STATIC_ELEMENT(line, i) = '|'; // la case est un arbre
        }
        else if (randint == 1) {
            ITH_STATIC_ELEMENT(line, i) = 'o'; // la case est une pierre
        }
        else{
            ITH_STATIC_ELEMENT(line, i) = '#'; // la case est une herbe
        }
    }
}  

void generate_waterlily(char *line){
    // génère une ligne statique pour le game_state avec de l'eau et des nénuphars

    LINE_STATE(line) = 's'; // la ligne est statique pas besoin de l'update
    int randint;
    for (int i = 0; i < 10; i++){
        randint = rand() % 4;
        if (randint <= 2){
            ITH_STATIC_ELEMENT(line, i) = '~'; // la case est de l'eau
        }
        else{
            ITH_STATIC_ELEMENT(line, i) = 'u'; // la case est un nénuphar
        }
    }
}

void generate_road(int global_speed, int car_size, int car_number, char direction, int gap, char *line){
    // génère une route pour le game_state
    LINE_STATE(line) = 'd'; // spécifie que cette ligne est dynamique
    LINE_TYPE(line) = 'r'; // spécifie que cette ligne est une route
    ROAD_SPEED(line) = global_speed; // vitesse des voitures
    ROAD_CAR_SIZE(line) = car_size; // taille des voitures
    ROAD_CAR_NUMBER(line) = car_number; // nombre de voitures
    ROAD_DIRECTION(line) = direction; // sens des voitures (d pour droite et g pour gauche)
    ROAD_GAP(line) = gap; // espace entre les voitures
    ROAD_FIRST_CAR_POSITION(line) = rand() % 10; // position de la première voiture du pack

}

void generate_river(int global_speed, char direction, char* line){
    //  génère une rivière pour le game_state

    LINE_STATE(line) = 'd'; // spécifie que cette ligne est dynamique
    LINE_TYPE(line) = 'e'; // spécifie que cette ligne est une rivière
    RIVER_SPEED(line) = global_speed; // vitesse des troncs
    RIVER_DIRECTION(line) = direction; // sens des troncs (d pour droite et g pour gauche)
    int randint = rand() % 2;
    if (randint == 0){
        RIVER_TRUNK_NUMBER(line) = 2; // nombre de troncs

        randint = rand() % 5;
        RIVER_ITH_TRUNK_POSITION(line, 0) = randint; // position d'un tronc
        RIVER_ITH_TRUNK_SIZE(line, 0) = 1 + (rand() % 4); // taille du tronc

        RIVER_ITH_TRUNK_POSITION(line, 1) = randint + 5; // position de l'autre tronc
        RIVER_ITH_TRUNK_SIZE(line, 1) = 1 + (rand() % 4); // taille de l'autre tronc
    }
    else{
        RIVER_TRUNK_NUMBER(line) = 3; // nombre de troncs

        randint = rand() % 10;
        RIVER_ITH_TRUNK_POSITION(line, 0) = 0; // position d'un tronc
        RIVER_ITH_TRUNK_SIZE(line, 0) = 1 + (rand() % 2); // taille du tronc
        
        RIVER_ITH_TRUNK_POSITION(line, 1) = 3; // position d'un tronc
        RIVER_ITH_TRUNK_SIZE(line, 1) = 1 + (rand() % 2); // taille du tronc

        RIVER_ITH_TRUNK_POSITION(line, 2) = 6; // position d'un tronc
        RIVER_ITH_TRUNK_SIZE(line, 2) = 1 + (rand() % 2); // taille du tronc
    }
}

void generate_train(char* line, char direction, int global_speed){
    //  génère un train pour le game_state

    LINE_STATE(line) = 'd'; // dynamique
    LINE_TYPE(line) = 't'; // train
    TRAIN_DIRECTION(line) = direction; // sens
    if (mode_sdl == 1) {
        TRAIN_TIMER(line) = TRAIN_GENERATE_TIMER_SDL; // timer sdl
    }
    else {
        TRAIN_TIMER(line) = TRAIN_GENERATE_TIMER; // timer
    }
    TRAIN_HEAD_POSITION(line) = -1; // position de la tête du train
    TRAIN_SPEED(line) = global_speed; // vitesse du train
}

void generate_line(char* line, int proba_road, int proba_river, int proba_train, int proba_forest, char direction){
    // génère complètement aléaoirement une ligne pour le game_state
    // les différentes proba correspondent aux probabiltés qu'une ligne de ce type soit générée
    // elles sont comprises entre 0 et 100 et ce qu'il reste de leur addition retirée à 100 est la proba_waterlily
    int randint = rand()%2;
    randint = rand()%3;
    int speed = 15 - 3*randint;
    int global_speed = 0;
    SET_SPEED(global_speed, speed);
    SET_CURRENT_SPEED(global_speed, 0);

    randint = rand()%100;
    if (randint <= proba_road) {
        int car_number = 1 + (rand()%3);
        int car_size;
        if (car_number < 3 && speed >= 10) {
            car_size = 1 + (rand()%3);
        }
        else {
            car_size = 1;
        }
        int gap = 2;
        
        
        generate_road(global_speed, car_size, car_number, direction, gap, line);
    }
    else if (randint <= proba_road + proba_forest) {
        generate_forest(line);
        ITH_STATIC_ELEMENT(line, 5) = '#';
    }
    else if (randint <= proba_forest+proba_road+proba_river) {
        generate_river(global_speed, direction, line);
    }
    else if (randint <= proba_river+proba_forest+proba_road+proba_train) {
        SET_SPEED(global_speed, 0);
        generate_train(line, direction, global_speed);
    }
    else {
        generate_waterlily(line);
        ITH_STATIC_ELEMENT(line, 5) = 'u';
    }
}

void generate_new_line(char* under_line, char* line, int difficulty, bool static_mode){
    // crée une nouvelle ligne en prenant en compte celle d'en dessous
    // et place éventuellement une pièce sur une ligne de forêt
    char direction = 'd'; // direction par défaut
    if (IS_DYNAMIC(under_line)) { // on prend la direction inverse
        if (IS_ROAD(under_line) && ROAD_DIRECTION(under_line) == 'd') {
            direction = 'g'; 
        }
        else if (IS_RIVER(under_line) && RIVER_DIRECTION(under_line) == 'd') {
            direction = 'g'; 
        }
        else if (IS_TRAIN(under_line) && TRAIN_DIRECTION(under_line) == 'd') {
            direction = 'g'; 
        }
    }

    if (static_mode) {
        generate_forest(line); // si on est en mode statique, on génère une ligne de forêt
        ITH_STATIC_ELEMENT(line, 5) = '#'; // on garanti qu'il y a de l'herbe au milieu
        LINE_STATE(line) = 's'; // la ligne est statique
        return;
    }

    // génération normale
    if (difficulty == 0) {
        if (IS_FOREST(under_line)) {
            generate_line(line, 35, 4, 4, 50, direction);
        }
        else if (IS_ROAD(under_line)) {
            generate_line(line, 40, 4, 4, 45, direction);
        }
        else if (IS_TRAIN(under_line)) {
            generate_line(line, 35, 4, 14, 40, direction);
        }
        else {
            generate_line(line, 5, 20, 5, 30, direction);
        }
    }
    else if (difficulty == 1) {
        if (IS_FOREST(under_line)) {
            generate_line(line, 50, 6, 6, 35, direction);
        }
        else if (IS_ROAD(under_line)) {
            generate_line(line, 45, 6, 6, 40, direction);
        }
        else if (IS_TRAIN(under_line)) {
            generate_line(line, 40, 4, 18, 35, direction);
        }
        else {
            generate_line(line, 30, 40, 5, 5, direction);
        }
    }
    else if (difficulty == 2) {
        if (IS_FOREST(under_line)) {
            generate_line(line, 80, 4, 4, 10, direction);
        }
        else if (IS_ROAD(under_line)) {
            generate_line(line, 90, 4, 3, 2, direction);
        }
        else if (IS_TRAIN(under_line)) {
            generate_line(line, 30, 15, 50, 4, direction);
        }
        else{
            generate_line(line, 10, 80, 5, 1, direction);
        }
    }

}

void generate_start_board(int xlength, int ylength, char game_state[xlength][ylength], int difficulty, int coin_map[MATRIX_HEIGHT_ACCESS][MATRIX_WIDTH_ACCESS]){
    // génère le game_state de départ
    for (int i = xlength-1; i >= 0; i = i-1 ) {
        if (i >= 4) {
            LINE_STATE(game_state[i]) = 's';
            ITH_STATIC_ELEMENT(game_state[i], 0) = '|';
            for (int j = 1; j <= 8; j++) {
                ITH_STATIC_ELEMENT(game_state[i], j) = '#';
            }
            ITH_STATIC_ELEMENT(game_state[i], 9) = '|';
            

        }
        else {
            generate_new_line(game_state[i+1], game_state[i], difficulty, false);
        }
    }

    for (int i = 0; i < MATRIX_HEIGHT_ACCESS; i++) {
        try_generate_coin_line(i, game_state[i], coin_map);
    }
}







