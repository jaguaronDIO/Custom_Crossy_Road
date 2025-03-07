# include <stdio.h>
# include <stdlib.h>
# include <time.h>
# include <unistd.h>

# include "generate.h"
# include "update.h"
# include "create_print.h"

int usleep(__useconds_t microseconds);  


void print_array(int length, char array[length]){
    // affiche un tableau de caractères
    for (int i = 0; i < length; i++) {
        printf("%c ", array[i]);
    }
    printf("\n");
}

void print_matrix(int xlength, int ylength, char matrix[xlength][ylength]){
    // affiche une matrice de caractères
    for (int i = 0; i < xlength; i++) {
        print_array(ylength, matrix[i]);
    }
}

void print_array_digits(int length, char array[length]){
    // affiche un tableau de nombres
    for (int i = 0; i < length; i++) {
        printf("%d ", array[i]);
    }
    printf("\n");
}

void copy_array(int length, char array1[length], char array2[length]){
    // copie l'array1 dans l'array2
    for (int i = 0; i < length; i++) {
        array2[i] = array1[i];
    }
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
    int speed = 1;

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
    }
    else if (randint <= proba_forest+proba_road+proba_river) {
        generate_river(speed, direction, line);
    }
    else if (randint <= proba_river+proba_forest+proba_road+proba_train) {
        generate_train(line, direction, speed+2);
    }
    else {
        generate_waterlily(line);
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

void move_window(int xlength, int ylength, char game_state[xlength][ylength]){
    for (int i = 8; i >= 0; i = i-1) {
        copy_array(11, game_state[i], game_state[i+1]);
    }
    generate_new_line(game_state[1], game_state[0]);
}




void print_game_state(int xlength, int ylength, char game_state[xlength][ylength], char print_matrix[xlength][xlength]){
    // crée la matrice à afficher (print_matrix) à partir du game_state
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

void update_game_state(int xlength, int ylength, char game_state[xlength][ylength]){
    // met à jour l'entiereté du game_state
    for (int i = 0; i < xlength; i++){
        if (game_state[i][0] == 'd'){
            if (game_state[i][1] == 'r'){
                update_road(game_state[i]);
            }
            else if (game_state[i][1] == 'e') {
                update_river(game_state[i]);
            }
            else {
                update_train(game_state[i]);
            }
        }
    }
}

void refresh(int xlength, int ylength, char game_state[xlength][ylength], char p_matrix[xlength][xlength]){
    // s'occupe de mettre à jour et afficher le jeu
    update_game_state(xlength, ylength, game_state);
    print_game_state(xlength, ylength, game_state, p_matrix);
    printf("\n");
    print_matrix(xlength, xlength,  p_matrix);
}

int main(void){
    srand (time(NULL));
    char game_state[10][11];
    char p_matrix[10][10];
    generate_start_board(10, 11, game_state);
    print_game_state(10, 11, game_state, p_matrix);
    print_matrix(10,10,p_matrix);
    int i = 0;
    int time;
    while (2==2) {
        time = clock();
        if (time%500000 == 0) {
            refresh(10, 11, game_state, p_matrix);
            if (i == 10) {
                i = 0;
                move_window(10, 11, game_state);
            }
            else {
                i++;
            }
        }
    }
    return 0;
}
