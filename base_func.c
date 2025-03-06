#include <stdlib.h>
#include <unistd.h>

void generate_forest(char *line){
    // génère une ligne statique pour le game_state avec des arbres, de l'herbe et des pierres

    line[0] = 's'; // la ligne est statique pas besoin de l'update
    int randint;
    for (int i = 1; i < 11; i++){
        randint = rand() % 4;
        if (randint == 0){
            line[i] = '|'; // la case est un arbre
        }
        else if (randint >= 2) {
            line[i] = '#'; // la case est une herbe
        }
        else{
            line[i] = 'o'; // la case est une pierre
        }
    }
} 

void generate_waterlily(char *line){
    // génère une ligne statique pour le game_state avec de l'eau et des nénuphars

    line[0] = 's'; // la ligne est statique pas besoin de l'update
    int randint;
    for (int i = 1; i < 11; i++){
        randint = rand() % 3;
        if (randint <= 1){
            line[i] = '~'; // la case est de l'eau
        }
        else{
            line[i] = 'u'; // la case est un nénuphar
        }
    }
}


void create_print_static(char* stati, char* print_line){
    // créé à partir d'une ligne statique du game_state une ligne exploitable par la matrice finale (que l'on va afficher)

    for (int i = 1; i < 11; i++){
        print_line[i-1] = stati[i];
    }
}

void generate_road(int speed, int car_size, int car_number, char direction, int gap, char *line){
    // génère une route pour le game_state

    line[0] = 'd'; // spécifie que cette ligne est dynamique
    line[1] = 'r'; // spécifie que cette ligne est une route
    line[2] = speed; // vitesse des voitures
    line[3] = car_size; // taille des voitures
    line[4] = car_number; // nombre de voitures
    line[5] = direction; // sens des voitures (d pour droite et g pour gauche)
    line[6] = gap; // espace entre les voitures
    line[7] = rand() % 10; // position de la première voiture du pack

}

void place_cars(char *road, char* print_line){
    // positionne les voiture sur une route lors de sa création pour utilisation par la matrice à afficher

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
    // créé à partir d'une route du game_state une ligne exploitable par la matrice finale (que l'on va afficher)

    for (int i = 0; i < 10; i ++){
        print_line[i] = '-';
    }
    place_cars(road, print_line);

}

void update_road(char* road){
    // met à jour la route du game_state

    int new_position;
    if (road[5] == 'd'){
        new_position = (road[7] + road[2]) % 10;
        road[7] = new_position;
    }
    else{
        new_position = road[7] - road[2];
        if (new_position < 0){
            road[7] = 10 + new_position;
        }
        else {
            road[7] = new_position;
        }
    }
}

void generate_river(int speed, char direction, char* line){
    //  génère une rivière pour le game_state

    line[0] = 'd'; // spécifie que cette ligne est dynamique
    line[1] = 'e'; // spécifie que cette ligne est une rivière
    line[2] = speed; // vitesse des troncs
    line[3] = direction; // sens des troncs (d pour droite et g pour gauche)
    int randint = rand() % 2;
    if (randint == 0){
        line[4] = 2; // nombre de troncs

        randint = rand() % 5;
        line[5] = randint; // position d'un tronc
        line[6] = 1 + (rand() % 4); // taille du tronc

        line[7] = randint + 5; // position de l'autre tronc
        line[8] = 1 + (rand() % 4); // taille de l'autre tronc
    }
    else{
        line[4] = 3; // nombre de troncs

        randint = rand() % 10;
        line[5] = 0; // position d'un tronc
        line[6] = 1 + (rand() % 2); // taille du tronc
        
        line[7] = 3; // position d'un tronc
        line[8] = 1 + (rand() % 2); // taille du tronc

        line[9] = 6; // position d'un tronc
        line[10] = 1 + (rand() % 2); // taille du tronc
    }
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
    // crée à partir d'une rivière du game_state une ligne exploitable par la matrice finale (que l'on va afficher)

    for (int i = 0; i<10; i ++){
        print_line[i] = '~';
    }
    place_trunk(river, print_line);

}

void update_river(char* river){
    // met à jour la rivière du game_state

    if (river[4] == 2){
        river[5] = river[5] + river[2];
        
        int next_position = river[7] + river[2];
        if (next_position - river[8] >= 9){
            river[7] = river[5];
            river[8] = river[6];
            if (river[7] - river[8] < 1) {
                river[5] = river[7] - river[8] - 1; 
            }
            else {
                river[5] = 0;
            }
            river[6] = 1 + (rand() % 4);
        }
        else {
            river[7] = next_position;
            if (river[5] - river[6] > 1){
                int randint = rand()%3;
                if (randint == 0){
                    river[4] = 3;
                    river[10] = river[8];
                    river[9] = river[7];
                    river[8] = river[6];
                    river[7] = river[5];
                    if (river[7] - river[8] < 1) {
                        river[5] = river[7] - river[8] - 1; 
                    }
                    else {
                        river[5] = 0;
                    }
                    river[6] = 1 + (rand() % 4);
                }
            }
        }

    }
    else {
        river[5] = river[5] + river[2];
        river[7] = river[7] + river[2];
        int next_position = river[9] + river[2];
        if (next_position - river[10] >= 9){
            river[4] = 2;
        }
        else {
            river[9] = next_position;
        }
    }
}

void generate_train(char* line, char direction, int speed){
    //  génère un train pour le game_state

    line[0] = 'd'; // dynamique
    line[1] = 't'; // train
    line[2] = direction; // sens
    line[3] = rand() % 21; // timer
    line[4] = -1; // position de la tête du train
    line[5] = speed; // vitesse du train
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
    // crée à partir d'un train du game_state une ligne exploitable par la matrice finale (que l'on va afficher)
    for (int i = 0; i < 10; i ++){
        print_line[i] = '=';
    }
    place_train(train, print_line);

}

void update_train(char* train){
    // met à jour le train du game_state
    if (train[3] == 0){
        int next_position = train[4] + train[5];
        if (next_position > 30){
            train[4] = -1;
            train[3] = rand() % 21;
        } 
        else {
            train[4] = next_position;
        }
    }
    else {
        train[3] = train[3] - 1;
    }
}
