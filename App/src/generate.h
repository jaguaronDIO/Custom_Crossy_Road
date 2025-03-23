#pragma once

#define SPEED(speed) ((speed >> 16) & 0x0000FFFF)
#define CURRENT_SPEED(speed) (speed & 0x0000FFFF)
#define SET_SPEED(current_speed, new_speed) (current_speed = ((new_speed << 16) | (current_speed & 0x0000FFFF)))
#define SET_CURRENT_SPEED(current_speed, new_current_speed) (current_speed = ((current_speed & 0xFFFF0000) | (new_current_speed & 0x0000FFFF)))

void generate_forest(char *line);
void generate_waterlily(char *line);
void generate_road(int speed, int car_size, int car_number, char direction,
                   int gap, char *line);
void generate_river(int speed, char direction, char *line);
void generate_train(char *line, char direction, int speed);
void generate_line(char *line, int proba_road, int proba_river, int proba_train,
                   int proba_forest);
void generate_new_line(char *under_line, char *line);
void generate_start_board(int xlength, int ylength,
                          char game_state[xlength][ylength]);
