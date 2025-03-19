# include <stdio.h>
# include <stdlib.h>
# include <time.h>
# include <unistd.h>
#include <ncurses.h>

# include "generate.h"
# include "update.h"
# include "create_print.h"
#include "array.h"




void move_window(int xlength, int ylength, char game_state[xlength][ylength]){
    // fait avancer la fenêtre
    for (int i = 8; i >= 0; i = i-1) {
        copy_array(11, game_state[i], game_state[i+1]);
    }
    generate_new_line(game_state[1], game_state[0]);
}

void rewrite(int xlength, int ylength, char game_state[xlength][ylength], char p_matrix[xlength][xlength],int x , int y,int current_score, int best_score){

    // s'occupe de mettre à jour et afficher le jeu
    clear();
    update_game_state(xlength, ylength, game_state);
    print_game_state(xlength, ylength, game_state, p_matrix);
    p_matrix[x][y]='X';
    // printw("\n");
    print_matrixw(xlength, xlength,  p_matrix, current_score, best_score);

}

int valid_move(int new_x, int new_y, int xlength, int ylength, char p_matrix[xlength][xlength]){

    // vérifie si le mouvement est dans le terrain
    if (new_x < 0 || new_x >= xlength || new_y < 0 || new_y >= ylength) {
        return 0;
    }

    //Si c'est un arbre (|), un rocher (o), une voiture (v), un train (t) ou de l'eau (~) on ne peut pas se déplacer
    if (p_matrix[new_x][new_y] == '|') {
        return 0;
    }
    if (p_matrix[new_x][new_y] == 'v') {
        return 0;
    }
    if (p_matrix[new_x][new_y] == 'o') {
        return 0;
    }
        if (p_matrix[new_x][new_y] == 't') {
        return 0;
    }
        if (p_matrix[new_x][new_y] == '~') {
        return 0;
    }

    return 1;
}



int main(void){
    srand (time(NULL));
    char game_state[10][11];
    char p_matrix[10][10];


    int SIZE=10;
    int x = SIZE / 2, y = SIZE / 2;
    int ch;  


    initscr();                                              // met en plein écran
    noecho();                                               // cache ce qui se passe dans le terminal
    curs_set(0);                                            // chache la souris
    keypad(stdscr, TRUE);                                   // autorise les touches spéciales
    nodelay(stdscr, TRUE);                                  // Non-blocking getch



    generate_start_board(10, 11, game_state);
    print_game_state(10, 11, game_state, p_matrix);


    int score = 0; // Variable pour le score
    int high_score = 0; // Variable pour le meilleur score
    p_matrix[x][y]='X';
    print_matrixw(10,10,p_matrix, score, high_score);


    
    int i = 0;
    int time;
    while (2==2) {
        time = clock();

        ch = getch();
        switch (ch) {                                     // récupère le caractère préssé

            // GAUCHE
            case 'q': if (y > 0) 
                if (valid_move(x, y-1, 10, 10, p_matrix)) {
                    y--;
                }
            clear();
            print_game_state(10, 11, game_state, p_matrix);
            p_matrix[x][y]='X';
            print_matrixw(10,10,p_matrix, score, high_score);
            break;

            // DROITE
            case 'd': if (y < SIZE - 1) 
                if (valid_move(x, y+1, 10, 10, p_matrix)) {
                    y++;
                }
            clear();
            print_game_state(10, 11, game_state, p_matrix);
            p_matrix[x][y]='X';
            print_matrixw(10,10,p_matrix, score, high_score);
            break;

            // HAUT
            case 'z': if (x > 0) 
                if (valid_move(x-1, y, 10, 10, p_matrix)) {
                    x--;
                    score++;
                    if (score > high_score) {
                        high_score = score;
                    }
                }
            clear();
            print_game_state(10, 11, game_state, p_matrix);
            p_matrix[x][y]='X';
            print_matrixw(10,10,p_matrix, score, high_score);
            break;

            // BAS
            case 's': if (x < SIZE - 1) 
                if (valid_move(x+1, y, 10, 10, p_matrix)) {
                    x++;
                    score--;
                }
            clear();
            print_game_state(10, 11, game_state, p_matrix);
            p_matrix[x][y]='X';
            print_matrixw(10,10,p_matrix, score, high_score );
            break;
            case 'x': endwin(); return 0;   

        }


  

        if (time%500000 == 0) {

            if (i == 10) {
                i = 0;
                if (x == 9) {
                    x = 9;
                }
                else {
                    x++;
                }
                move_window(10, 11, game_state);
            }
            else {
                i++;
            }
            rewrite(10, 11, game_state, p_matrix, x, y, score, high_score);
        }
    }
    endwin(); 

    return 0;
}

