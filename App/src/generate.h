#ifndef GENERATE_H
#define GENERATE_H
#include <stdlib.h>
#include <unistd.h>
#include "dependencies.h"

#define SPEED(speed) (((speed) >> 4) & 0x0F)
#define CURRENT_SPEED(speed) ((speed) & 0x0F)
#define SET_SPEED(current_speed, new_speed) ((current_speed) = (((new_speed) << 4) | ((current_speed) & 0x0F)))
#define SET_CURRENT_SPEED(current_speed, new_current_speed) ((current_speed) = (((current_speed) & 0xF0) | ((new_current_speed) & 0x0F)))

#define LINE_STATE(line) (line[0])
#define LINE_TYPE(line) (line[1])
#define IS_DYNAMIC(line) (LINE_STATE(line) == 'd')
#define IS_STATIC(line) (LINE_STATE(line) == 's')
#define ITH_STATIC_ELEMENT(static_line, i) (static_line[(i)+1])

#define IS_FOREST(line) (line[1] == '#' || line[1] == '|' || line[1] == 'o')
#define IS_WATERLILY(line) (IS_STATIC(line) && (line[1] == '~' || line[1] == 'u'))
#define IS_TRAIN(line) (LINE_TYPE(line) == 't')
#define IS_ROAD(line) (LINE_TYPE(line) == 'r')
#define IS_RIVER(line) (LINE_TYPE(line) == 'e')

#define ROAD_SPEED(road) (road[2])
#define ROAD_CAR_SIZE(road) (road[3])
#define ROAD_CAR_NUMBER(road) (road[4])
#define ROAD_DIRECTION(road) (road[5])
#define ROAD_GAP(road) (road[6])
#define ROAD_FIRST_CAR_POSITION(road) (road[7])

#define RIVER_SPEED(river) (river[2])
#define RIVER_DIRECTION(river) (river[3])
#define RIVER_TRUNK_NUMBER(river) (river[4])
#define RIVER_ITH_TRUNK_POSITION(river, i) (river[5+2*i])
#define RIVER_ITH_TRUNK_SIZE(river, i) (river[6+2*i])

#define TRAIN_DIRECTION(train) (train[2])
#define TRAIN_TIMER(train) (train[3])
#define TRAIN_HEAD_POSITION(train) (train[4])
#define TRAIN_SPEED(train) (train[5])
#define TRAIN_GENERATE_TIMER ((rand() % 20) + 80)
#define TRAIN_GENERATE_TIMER_SDL ((rand() % 20) + 35)

void generate_forest(char *line);
void generate_waterlily(char *line);
void generate_road(int speed, int car_size, int car_number, char direction,
                   int gap, char *line);
void generate_river(int speed, char direction, char *line);
void generate_train(char *line, char direction, int speed);
void generate_line(char *line, int proba_road, int proba_river, int proba_train,
                   int proba_forest, char direction);
void generate_new_line(char *under_line, char *line, int difficulty, bool static_mode);
void generate_start_board(int xlength, int ylength,
                          char game_state[xlength][ylength],int difficulty, int coin_map[MATRIX_HEIGHT_ACCESS][MATRIX_WIDTH_ACCESS]);
#endif
