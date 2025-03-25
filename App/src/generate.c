#include "generate.h"
#include <ncurses.h>
#include <stdlib.h>
#include <unistd.h>

// fonctions pour générer le game_state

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

void generate_train(char* line, char direction, int speed){
    //  génère un train pour le game_state

    line[0] = 'd'; // dynamique
    line[1] = 't'; // train
    line[2] = direction; // sens
    line[3] = rand() % 21; // timer
    line[4] = -1; // position de la tête du train
    line[5] = speed; // vitesse du train
}

void generate_line(char* line, int proba_road, int proba_river, int proba_train, int proba_forest){
    // génère complètement aléaoirement une ligne pour le game_state
    // les différentes proba correspondent aux probabiltés qu'une ligne de ce type soit générée
    // elles sont comprises entre 0 et 100 et ce qu'il reste de leur addition retirée à 100 est la proba_waterlily
    int randint = rand()%2;
    char direction;
    if (randint == 0){
        direction = 'd';
    }
    else {
        direction = 'g';
    }
    int speed = 0;
    SET_SPEED(speed, 10);
    SET_CURRENT_SPEED(speed, 0);

    randint = rand()%100;
    if (randint <= proba_road) {
        int car_number = 1 + (rand()%3);
        int car_size;
        if (car_number < 3) {
            car_size = 1 + (rand()%3);
        }
        else {
            car_size = 1 + (rand()%2);
        }
        int gap;
        if ((car_number < 3)||(car_size < 2)) {
            gap = 1 + rand()%2;
        }
        else {
            gap = 1;
        }
        
        generate_road(speed, car_size, car_number, direction, gap, line);
    }
    else if (randint <= proba_road + proba_forest) {
        generate_forest(line);
        line[6] = '#';
    }
    else if (randint <= proba_forest+proba_road+proba_river) {
        generate_river(speed, direction, line);
    }
    else if (randint <= proba_river+proba_forest+proba_road+proba_train) {
        SET_SPEED(speed, 1);
        generate_train(line, direction, speed);
    }
    else {
        generate_waterlily(line);
        line[6] = 'u';
    }
}

void generate_new_line(char* under_line, char* line){
    // crée une nouvelle ligne en prennant en compte celle d'en dessous
    if ((under_line[1] == '#')||(under_line[1] == '|')||(under_line[1] == 'o')) {
        generate_line(line, 40, 6, 6, 45);
    }
    else if (under_line[1] == 'r') {
        generate_line(line, 60, 4, 4, 30);
    }
    else if (under_line[1] == 't') {
        generate_line(line, 60, 4, 24, 10);
    }
    else {
        generate_line(line, 20, 30, 5, 20);
    }
}

void generate_start_board(int xlength, int ylength, char game_state[xlength][ylength]){
    // génère le game_state de départ
    for (int i = xlength-1; i >= 0; i = i-1 ) {
        if (i >= 4) {
            game_state[i][0] = 's';
            game_state[i][1] = '|';
            for (int j = 2; j <= 9; j++) {
                game_state[i][j] = '#';
            }
            game_state[i][10] = '|';
            

        }
        else {
            generate_new_line(game_state[i+1], game_state[i]);
        }
    }


}
