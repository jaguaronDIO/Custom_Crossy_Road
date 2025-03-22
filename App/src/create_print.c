#include <unistd.h>

// fonctions pour passer du game_state à la matrice à afficher


void create_print_static(char* stati, char* print_line){
    // créer à partir d'une ligne statique du game_state une ligne exploitable par la matrice finale (que l'on va afficher)

    for (int i = 1; i < 11; i++){
        print_line[i-1] = stati[i];
    }
}

void place_cars(char *road, char* print_line){
    // positionne les voitures sur une route lors de sa création pour utilisation par la matrice à afficher

    if (road[5] == 'd'){
        int iter = road[7];
        for (int i = 0; i < road[4]; i++){
            for (int i = 0; i < road[3]; i++){
                if (iter < 0 ){
                    iter = 10 + iter;
                }
                print_line[iter] = 'v'; // on place la voiture
                iter = iter - 1; 
            }
            iter = iter - road[6];
        }
    }
    else{
        int iter = road[7];
        for (int i = 0; i < road[4]; i++){
            for (int i = 0; i < road[3]; i++){
                if (iter > 9 ){
                    iter = iter - 10;
                }
                print_line[iter] = 'v'; // on place la voiture
                iter = iter + 1; 
            }
            iter = iter + road[6];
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
        int indice;
        for (int i = 0; i < river[4]; i++){
            indice = 2*i+5;
            iter = river[indice];
            indice++;
            for (int j = 0; j < river[indice]; j++){
                if (iter < 0){
                    break;
                }
                if (iter <= 9){
                    if (river[3] == 'd'){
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

    if (train[4] != -1){
        if ((train[4] >= 0) && (train[4] < 10)){
            if (train[2] == 'd'){
                for (int i = 0; i <= train[4]; i++){
                    print_line[i] = 't';
                }
            }
            else{
                int indice;
                for (int i = 0; i <= train[4]; i++){
                    indice = 9 - i;
                    print_line[indice] = 't';
                }
            }
        }
        else if (train[4] < 20){
            for (int i = 0; i < 10; i++){
                print_line[i] = 't';
            }
        }
        else {
            if (train[2] == 'd'){
                for (int i = train[4]-20; i <= 9; i++){
                    print_line[i] = 't';
                }
            }
            else{
                int indice;
                for (int i = train[4]-20; i <= 9; i++){
                    indice = 9 - i;
                    print_line[indice] = 't';
                }
            } 
        }
    }
}

void create_print_train(char* train, char* print_line){
    // créer à partir d'un train du game_state une ligne exploitable par la matrice finale (que l'on va afficher)
    for (int i = 0; i < 10; i ++){
        print_line[i] = '=';
    }
    place_train(train, print_line);

}

void create_print_game_state(int xlength, int ylength, char game_state[xlength][ylength], char print_matrix[xlength][xlength]){
    // créer la matrice à afficher (print_matrix) à partir du game_state
    for (int i = 0; i < xlength; i++){
        if (game_state[i][0] == 's'){
            create_print_static(game_state[i], print_matrix[i]);
        }
        else {
            if (game_state[i][1] == 'r'){
                create_print_road(game_state[i], print_matrix[i]);
            }
            else if (game_state[i][1] == 'e') {
                create_print_river(game_state[i], print_matrix[i]);
            }
            else {
                create_print_train(game_state[i], print_matrix[i]);
            }
        }
    }
}
