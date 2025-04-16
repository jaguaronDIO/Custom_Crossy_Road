#include "create_print.h"
#include "generate.h"

// fonctions pour passer du game_state à la matrice à afficher


void create_print_static(char* stati, char* print_line){
    // créer à partir d'une ligne statique du game_state une ligne exploitable par la matrice finale (que l'on va afficher)

    for (int i = 0; i < 10; i++){
        print_line[i] = ITH_STATIC_ELEMENT(stati, i);
    }
}

void place_cars(char *road, char* print_line){
    // positionne les voitures sur une route lors de sa création pour utilisation par la matrice à afficher

    if (ROAD_DIRECTION(road) == 'd'){
        int iter = ROAD_FIRST_CAR_POSITION(road);
        for (int i = 0; i < ROAD_CAR_NUMBER(road); i++){
            for (int j = 0; j < ROAD_CAR_SIZE(road); j++){
                if (iter < 0 ){
                    iter = 10 + iter;
                }
                print_line[iter] = 'v'; // on place la voiture
                iter = iter - 1; 
            }
            iter = iter - ROAD_GAP(road);
        }
    }
    else{
        int iter = ROAD_FIRST_CAR_POSITION(road);
        for (int i = 0; i < ROAD_CAR_NUMBER(road); i++){
            for (int j = 0; j < ROAD_CAR_SIZE(road); j++){
                if (iter > 9 ){
                    iter = iter - 10;
                }
                print_line[iter] = 'v'; // on place la voiture
                iter = iter + 1; 
            }
            iter = iter + ROAD_GAP(road);
        }
    }
}


void create_print_road(char *road, char* print_line){
    // créer à partir d'une route du game_state une ligne exploitable par la matrice finale (que l'on va afficher)

    for (int i = 0; i < 10; i ++){
        print_line[i] = '-';
    }
    place_cars(road, print_line);

}

void place_trunk(char* river, char* print_line){
    // positionne les troncs sur une rivière lors de sa création pour utilisation par la matrice à afficher
        int iter;
        for (int i = 0; i < RIVER_TRUNK_NUMBER(river); i++){
            iter = RIVER_ITH_TRUNK_POSITION(river, i);
            for (int j = 0; j < RIVER_ITH_TRUNK_SIZE(river, i); j++){
                if (iter < 0){
                    break;
                }
                if (iter <= 9){
                    if (RIVER_DIRECTION(river) == 'd'){
                        print_line[iter] = 'b';
                    }
                    else {
                        print_line[9-iter] = 'b';
                    }
                }
                iter = iter - 1; 
            }
        }
}
    

void create_print_river(char* river, char* print_line){
    // créer à partir d'une rivière du game_state une ligne exploitable par la matrice finale (que l'on va afficher)

    for (int i = 0; i<10; i ++){
        print_line[i] = '~';
    }
    place_trunk(river, print_line);

}

void place_train(char* train, char* print_line){
    // positionne le train sur les rails lors de sa création pour utilisation par la matrice à afficher

    if (TRAIN_HEAD_POSITION(train) != -1){
        if ((TRAIN_HEAD_POSITION(train) >= 0) && (TRAIN_HEAD_POSITION(train) < 10)){
            if (TRAIN_DIRECTION(train) == 'd'){
                for (int i = 0; i <= TRAIN_HEAD_POSITION(train); i++){
                    print_line[i] = 't';
                }
            }
            else{
                int indice;
                for (int i = 0; i <= TRAIN_HEAD_POSITION(train); i++){
                    indice = 9 - i;
                    print_line[indice] = 't';
                }
            }
        }
        else if (TRAIN_HEAD_POSITION(train) < 20){
            for (int i = 0; i < 10; i++){
                print_line[i] = 't';
            }
        }
        else {
            if (TRAIN_DIRECTION(train) == 'd'){
                for (int i = TRAIN_HEAD_POSITION(train)-20; i <= 9; i++){
                    print_line[i] = 't';
                }
            }
            else{
                int indice;
                for (int i = TRAIN_HEAD_POSITION(train)-20; i <= 9; i++){
                    indice = 9 - i;
                    print_line[indice] = 't';
                }
            } 
        }
    }
}

void create_print_train(char* train, char* print_line){
    // créer à partir d'un train du game_state une ligne exploitable par la matrice finale (que l'on va afficher)
    if (TRAIN_TIMER(train) > 0 && TRAIN_TIMER(train) <= 20) {
        for (int i = 0; i < 10; i++) {
            print_line[i] = 'a';
        }
    }
    else {
        for (int i = 0; i < 10; i ++){
            print_line[i] = '=';
        }
        place_train(train, print_line);
    }


}

void create_print_game_state(int xlength, int ylength, char game_state[xlength][ylength], char print_matrix[xlength][xlength]){
    // créer la matrice à afficher (print_matrix) à partir du game_state
    for (int i = 0; i < xlength; i++){
        if (IS_STATIC(game_state[i])){
            create_print_static(game_state[i], print_matrix[i]);
        }
        else {
            if (IS_ROAD(game_state[i])){
                create_print_road(game_state[i], print_matrix[i]);
            }
            else if (IS_RIVER(game_state[i])) {
                create_print_river(game_state[i], print_matrix[i]);
            }
            else {
                create_print_train(game_state[i], print_matrix[i]);
            }
        }
    }
}
