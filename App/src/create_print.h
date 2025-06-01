#ifndef CREATE_PRINT_H
#define CREATE_PRINT_H
#include <unistd.h>

void create_print_static(char* stati, char* print_line);
void place_cars(char *road, char* print_line);
void create_print_road(char *road, char* print_line);
void place_trunk(char* river, char* print_line);
void create_print_river(char* river, char* print_line);
void place_train(char* train, char* print_line);
void create_print_train(char* train, char* print_line);
void create_print_game_state(int xlength, int ylength, char game_state[xlength][ylength], char print_matrix[xlength][xlength]);

#endif
