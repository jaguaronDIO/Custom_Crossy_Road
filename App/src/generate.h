#pragma once

#define SPEED(speed) ((speed >> 4) & 0x0F)
#define CURRENT_SPEED(speed) (speed & 0x0F)
#define SET_SPEED(current_speed, new_speed) (current_speed = ((new_speed << 4) | (current_speed & 0x0F)))
#define SET_CURRENT_SPEED(current_speed, new_current_speed) (current_speed = ((current_speed & 0xF0) | (new_current_speed & 0x0F)))

#define IS_DYNAMIC(line) (line[0] == 'd')
#define IS_STATIC(line) (line[0] == 's')
#define GET_IEME_ELEMENT_STATIC(static_line, i) (static_line[i+1])

#define IS_FOREST(line) (line[1] == '#' || line[1] == '|' || line[1] == 'o')
#define IS_WATERLILY(line) (line[0] == 's' && (line[1] == '~' || line[1] == 'u'))
#define IS_TRAIN(line) (line[1] == 't')
#define IS_ROAD(line) (line[1] == 'r')
#define IS_RIVER(line) (line[1] == 'e')

#define ROAD_SPEED(road) (road[2])
#define ROAD_CAR_SIZE(road) (road[3])
#define ROAD_CAR_NUMBER(road) (road[4])
#define ROAD_DIRECTION(road) (road[5])
#define ROAD_GAP(road) (road[6])
#define ROAD_FIRST_CAR_POSITION(road) (road[7])

#define RIVER_SPEED(river) (river[2])
#define RIVER_DIRECTION(river) (river[3])
#define RIVER_TRUNK_NUMBER(river) (river[4])
#define RIVER_FIRST_TRUNK_POSITION(river) (river[5])
#define RIVER_FIRST_TRUNK_SIZE(river) (river[6])
#define RIVER_SECOND_TRUNK_POSITION(river) (river[7])
#define RIVER_SECOND_TRUNK_SIZE(river) (river[8])
#define RIVER_THIRD_TRUNK_POSITION(river) (river[9])
#define RIVER_THIRD_TRUNK_SIZE(river) (river[10])

#define TRAIN_DIRECTION(train) (train[2])
#define TRAIN_TIMER(train) (train[3])
#define TRAIN_HEAD_POSITION(train) (train[4])
#define TRAIN_SPEED(train) (train[5])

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
