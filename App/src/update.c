#include "generate.h"
#include "update.h"
#include "main_aux.h"
#include "dependencies.h"

// fonctions pour mettre à jour le game_state

void update_road(char* road){
    // met à jour la route du game_state
    if (CURRENT_SPEED(ROAD_SPEED(road)) == SPEED(ROAD_SPEED(road))) {
        SET_CURRENT_SPEED(ROAD_SPEED(road), 0);
        int new_position;
        if (ROAD_DIRECTION(road) == 'd'){
            new_position = (ROAD_FIRST_CAR_POSITION(road) + 1) % 10;
            ROAD_FIRST_CAR_POSITION(road) = new_position;
        }
        else{
            new_position = ROAD_FIRST_CAR_POSITION(road) - 1;
            if (new_position < 0){
                ROAD_FIRST_CAR_POSITION(road) = 10 + new_position;
            }
            else {
                ROAD_FIRST_CAR_POSITION(road) = new_position;
            }
        }
    }
    else {
        SET_CURRENT_SPEED(ROAD_SPEED(road), CURRENT_SPEED(ROAD_SPEED(road))+1);
    }
    
}

void update_river(char* river){
    // met à jour la rivière du game_state
    if (CURRENT_SPEED(RIVER_SPEED(river)) == SPEED(RIVER_SPEED(river))) {
        SET_CURRENT_SPEED(RIVER_SPEED(river), 0);
        if (RIVER_TRUNK_NUMBER(river) == 2){
            RIVER_ITH_TRUNK_POSITION(river, 0) = RIVER_ITH_TRUNK_POSITION(river, 0) + 1;
            
            int next_position = RIVER_ITH_TRUNK_POSITION(river, 1) + 1;
            if (next_position - RIVER_ITH_TRUNK_SIZE(river, 1) >= 9){
                RIVER_ITH_TRUNK_POSITION(river, 1) = RIVER_ITH_TRUNK_POSITION(river, 0);
                RIVER_ITH_TRUNK_SIZE(river, 1) = RIVER_ITH_TRUNK_SIZE(river, 0);
                if (RIVER_ITH_TRUNK_POSITION(river, 1) - RIVER_ITH_TRUNK_SIZE(river, 1) < 1) {
                    RIVER_ITH_TRUNK_POSITION(river, 0) = RIVER_ITH_TRUNK_POSITION(river, 1) - RIVER_ITH_TRUNK_SIZE(river, 1) - 1; 
                }
                else {
                    RIVER_ITH_TRUNK_POSITION(river, 0) = 0;
                }
                RIVER_ITH_TRUNK_SIZE(river, 0) = 1 + (rand() % 4);
            }
            else {
                RIVER_ITH_TRUNK_POSITION(river, 1) = next_position;
                if (RIVER_ITH_TRUNK_POSITION(river, 0) - RIVER_ITH_TRUNK_SIZE(river, 0) > 1){
                    int randint = rand()%3;
                    if (randint == 0){
                        RIVER_TRUNK_NUMBER(river) = 3;
                        RIVER_ITH_TRUNK_SIZE(river, 2) = RIVER_ITH_TRUNK_SIZE(river, 1);
                        RIVER_ITH_TRUNK_POSITION(river, 2) = RIVER_ITH_TRUNK_POSITION(river, 1);
                        RIVER_ITH_TRUNK_SIZE(river, 1) = RIVER_ITH_TRUNK_SIZE(river, 0);
                        RIVER_ITH_TRUNK_POSITION(river, 1) = RIVER_ITH_TRUNK_POSITION(river, 0);
                        if (RIVER_ITH_TRUNK_POSITION(river, 1) - RIVER_ITH_TRUNK_SIZE(river, 1) < 1) {
                            RIVER_ITH_TRUNK_POSITION(river, 0) = RIVER_ITH_TRUNK_POSITION(river, 1) - RIVER_ITH_TRUNK_SIZE(river, 1) - 1; 
                        }
                        else {
                            RIVER_ITH_TRUNK_POSITION(river, 0) = 0;
                        }
                        RIVER_ITH_TRUNK_SIZE(river, 0) = 1 + (rand() % 4);
                    }
                }
            }

        }
        else {
            RIVER_ITH_TRUNK_POSITION(river, 0) = RIVER_ITH_TRUNK_POSITION(river, 0) + 1;
            RIVER_ITH_TRUNK_POSITION(river, 1) = RIVER_ITH_TRUNK_POSITION(river, 1) + 1;
            int next_position = RIVER_ITH_TRUNK_POSITION(river, 2) + 1;
            if (next_position - RIVER_ITH_TRUNK_SIZE(river, 2) >= 9){
                RIVER_TRUNK_NUMBER(river) = 2;
            }
            else {
                RIVER_ITH_TRUNK_POSITION(river, 2) = next_position;
            }
        }
    }
    else {
        SET_CURRENT_SPEED(RIVER_SPEED(river), CURRENT_SPEED(RIVER_SPEED(river))+1);
    }
}

void update_train(char* train){
    // met à jour le train du game_state
    if (CURRENT_SPEED(TRAIN_SPEED(train)) == SPEED(TRAIN_SPEED(train))) {
        SET_CURRENT_SPEED(TRAIN_SPEED(train), 0);
        if (TRAIN_TIMER(train) == 0){
            int next_position = TRAIN_HEAD_POSITION(train) + 2;
            if (next_position > 30){
                TRAIN_HEAD_POSITION(train) = -1;
                if (mode_sdl == 1) {
                    TRAIN_TIMER(train) = TRAIN_GENERATE_TIMER_SDL;
                }
                else {
                    TRAIN_TIMER(train) = TRAIN_GENERATE_TIMER;
                }
            } 
            else {
                TRAIN_HEAD_POSITION(train) = next_position;
            }
        }
        else {
            TRAIN_TIMER(train) = TRAIN_TIMER(train) - 1;
        }
    }
    else {
        SET_CURRENT_SPEED(TRAIN_SPEED(train), CURRENT_SPEED(TRAIN_SPEED(train))+1);
    }
}

void update_game_state(int xlength, int ylength, char game_state[xlength][ylength]){
    // met à jour l'entiereté du game_state
    for (int i = 0; i < xlength; i++){
        if (IS_DYNAMIC(game_state[i])){
            if (IS_ROAD(game_state[i])){
                update_road(game_state[i]);
            }
            else if (IS_RIVER(game_state[i])) {
                update_river(game_state[i]);
            }
            else {
                update_train(game_state[i]);
            }
        }
    }
}
