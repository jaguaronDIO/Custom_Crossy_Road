#include <stdlib.h>
#include <unistd.h>

// fonctions pour mettre à jour le game_state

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

