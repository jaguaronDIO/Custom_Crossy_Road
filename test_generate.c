#include "generate.h"
#include <stdio.h>

void test_generate_forest() {
  char line[11];
  generate_forest(line);
  printf("- Test de generate_forest:" );
  if (line[0] != 's') {
    printf("ERREUR1\n");
  } else {
    for (int i = 1; i < 11; i++) {
      if (line[i] != '|' && line[i] != '#' && line[i] != 'o') {
        printf("ERREUR2\n");
        break;
      }
    }
    printf("OK\n");
  }
}

void test_generate_waterlily() {
  char line[11];
  generate_waterlily(line);
  printf("- Test de generate_waterlily: %s\n",
         (line[0] == 's' && (line[1] == '~' || line[1] == 'u')) ? "OK"
                                                                : "ERREUR");
}

void test_generate_road() {
  char line[11];
  int speed = 2;
  int car_size = 2;
  int car_number = 2;
  char direction = 'd';
  int gap = 2;

  generate_road(speed, car_size, car_number, direction, gap, line);
  printf("- Test de generate_road: %s\n",
         (line[0] == 'd' && line[1] == 'r' && line[2] == speed &&
          line[3] == car_size && line[4] == car_number &&
          line[5] == direction && line[6] == gap)
             ? "OK"
             : "ERREUR");
}

void test_generate_river() {
  char line[11];
  int speed = 1;
  char direction = 'd';

  generate_river(speed, direction, line);
  printf("- Test de generate_river: %s\n",
         (line[0] == 'd' && line[1] == 'e' && line[2] == speed &&
          line[3] == direction && (line[4] == 2 || line[4] == 3))
             ? "OK"
             : "ERREUR");
}

void test_generate_train() {
  char line[11];
  char direction = 'd';
  int speed = 3;

  generate_train(line, direction, speed);
  printf("- Test de generate_train: %s\n",
         (line[0] == 'd' && line[1] == 't' && line[2] == direction &&
          line[3] >= 0 && line[3] <= 20 && line[4] == -1 && line[5] == speed)
             ? "OK"
             : "ERREUR");
}

void test_generate_line() {
  char line[11];
  generate_line(line, 25, 25, 25, 25);
  printf("- Test de generate_line: %s\n",
         (line[0] == 'd' || line[0] == 's') ? "OK" : "ERREUR");
}

void test_generate_new_line() {
  char under_line[11] = {'s', '#', '#', '#', '#', '#', '#', '#', '#', '#', '#'};
  char line[11];

  generate_new_line(under_line, line);
  printf("- Test de generate_new_line: %s\n",
         (line[0] == 'd' || line[0] == 's') ? "OK" : "ERREUR");
}

void test_generate_start_board() {
  int xlength = 6;
  int ylength = 11;
  char game_state[xlength][ylength];

  generate_start_board(xlength, ylength, game_state);
  printf("- Test de generate_start_board: %s\n",
         (game_state[4][0] == 's' && game_state[5][0] == 's' &&
          game_state[4][1] == '|' && game_state[4][10] == '|' &&
          game_state[5][1] == '|' && game_state[5][10] == '|')
             ? "OK"
             : "ERREUR");
}

int main() {
  printf("\nLancement de test_generate \n\n");

  test_generate_forest();
  test_generate_waterlily();
  test_generate_road();
  test_generate_river();
  test_generate_train();
  test_generate_line();
  test_generate_new_line();
  test_generate_start_board();

  printf("\nFin de test_generate\n");
  return 0;
}
