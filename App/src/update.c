#include <stdlib.h>
#include <unistd.h>
#include "generate.h"

// fonctions pour mettre à jour le game_state

void update_road(char* road){
    // met à jour la route du game_state
    if (CURRENT_SPEED(ROAD_SPEED(road)) == SPEED(ROAD_SPEED(road))) {
        SET_CURRENT_SPEED(ROAD_SPEED(road), 0);
        int new_position;
        if (road[5] == 'd'){
            new_position = (road[7] + 1) % 10;
            road[7] = new_position;
        }
        else{
            new_position = road[7] - 1;
            if (new_position < 0){
                road[7] = 10 + new_position;
            }
            else {
                road[7] = new_position;
            }
        }
    }
    else {
        SET_CURRENT_SPEED(ROAD_SPEED(road), CURRENT_SPEED(ROAD_SPEED(road))+1);
    }
    
}

void update_river(char* river){
    // met à jour la rivière du game_state
    if (CURRENT_SPEED(river[2]) == SPEED(river[2])) {
        SET_CURRENT_SPEED(river[2], 0);
        if (river[4] == 2){
            river[5] = river[5] + 1;
            
            int next_position = river[7] + 1;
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
            river[5] = river[5] + 1;
            river[7] = river[7] + 1;
            int next_position = river[9] + 1;
            if (next_position - river[10] >= 9){
                river[4] = 2;
            }
            else {
                river[9] = next_position;
            }
        }
    }
    else {
        SET_CURRENT_SPEED(river[2], CURRENT_SPEED(river[2])+1);
    }
}

void update_train(char* train){
    // met à jour le train du game_state
    if (CURRENT_SPEED(train[5]) == SPEED(train[5])) {
        SET_CURRENT_SPEED(train[5], 0);
        if (train[3] == 0){
            int next_position = train[4] + 1;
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
    else {
        SET_CURRENT_SPEED(train[5], CURRENT_SPEED(train[5])+1);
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

