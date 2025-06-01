#ifndef UPDATE_H
#define UPDATE_H
#include <stdlib.h>
#include <unistd.h>

void update_road(char* road);
void update_river(char* river);
void update_train(char* train);
void update_game_state(int xlength, int ylength, char game_state[xlength][ylength]);

#endif
