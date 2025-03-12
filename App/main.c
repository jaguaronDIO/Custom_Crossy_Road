# include <stdio.h>
# include <stdlib.h>
# include <time.h>
# include <unistd.h>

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
