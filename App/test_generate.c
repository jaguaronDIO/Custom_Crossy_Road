#include "generate.h"
#include <stdio.h>
#include "array.h"

void test_generate_forest() {
  char line[11];
  generate_forest(line);

  int valid = 1;
  if (line[0] != 's')
    valid = 0;
  for (int i = 1; i < 11; i++) {
    if (line[i] != '|' && line[i] != '#' && line[i] != 'o') {
      valid = 0;
      break;
    }
  }
  printf("%s\n", valid ? "OK" : "ERREUR");
}

void test_generate_waterlily() {
  char line[11];
  generate_waterlily(line);

  int valid = 1;
  if (line[0] != 's')
    valid = 0;
  for (int i = 1; i < 11; i++) {
    if (line[i] != '~' && line[i] != 'u') {
      valid = 0;
      break;
    }
  }
  printf("%s\n", valid ? "OK" : "ERREUR");
}

void test_generate_road() {
  char line[11];
  int speed = 2;
  int car_size = 2;
  int car_number = 2;
  char direction = 'd';
  int gap = 2;

  generate_road(speed, car_size, car_number, direction, gap, line);

  int valid = (line[0] == 'd' && line[1] == 'r' && line[2] == speed &&
               line[3] == car_size && line[4] == car_number &&
               line[5] == direction && line[6] == gap && line[7] >= 0 &&
               line[7] <= 9); // Position première voiture valide

  printf("%s\n", valid ? "OK" : "ERREUR");
}

void test_generate_river() {
  char line[11];
  int speed = 1;
  char direction = 'd';

  generate_river(speed, direction, line);

  int valid = (line[0] == 'd' && line[1] == 'e' && line[2] == speed &&
               line[3] == direction);

  if (line[4] == 2) {
    valid = valid && (line[5] >= 0 && line[5] <= 9) && // Position premier tronc
            (line[6] >= 1 && line[6] <= 4) &&          // Taille premier tronc
            (line[7] >= 0 && line[7] <= 9) && // Position deuxième tronc
            (line[8] >= 1 && line[8] <= 4);   // Taille deuxième tronc
  } else if (line[4] == 3) {
    valid = valid && (line[5] == 0) &&        // Position premier tronc
            (line[6] >= 1 && line[6] <= 2) && // Taille premier tronc
            (line[7] == 3) &&                 // Position deuxième tronc
            (line[8] >= 1 && line[8] <= 2) && // Taille deuxième tronc
            (line[9] == 6) &&                 // Position troisième tronc
            (line[10] >= 1 && line[10] <= 2); // Taille troisième tronc
  } else {
    valid = 0;
  }

  printf("%s\n", valid ? "OK" : "ERREUR");
}

void test_generate_train() {
  char line[11];
  char direction = 'd';
  int speed = 3;

  generate_train(line, direction, speed);

  int valid = (line[0] == 'd' && line[1] == 't' && line[2] == direction &&
               line[3] >= 0 && line[3] <= 20 && // Timer valide
               line[4] == -1 &&                 // Position initiale
               line[5] == speed);               // Vitesse

  printf("%s\n", valid ? "OK" : "ERREUR");
}

void test_generate_line(char line[11]) {

  if (line[1] == '#' || line[1] == '|' || line[1] == 'o') {
    test_generate_forest();
  } else if (line[1] == '~' || line[1] == 'u') {
    test_generate_waterlily();
  } else if (line[1] == 'r') {
    test_generate_road();
  } else if (line[1] == 'e') {
    test_generate_river();
  } else if (line[1] == 't') {
    test_generate_train();
  }
}

void test_generate_new_line() {
  char under_line[11];
  generate_line(under_line, 20, 20, 20, 20);
  char line[11];
  generate_new_line(under_line, line);
  test_generate_line(line);
}

void test_generate_start_board() {
  int xlength = 10;
  int ylength = 11;
  char game_state[xlength][ylength];

  generate_start_board(xlength, ylength, game_state);
  char first_line[] = {'s', '|', '#', '#', '#', '#', '#', '#', '#', '#', '|'};

  for (int i = 0; i<10; i++) {
    if (i < 4) {
      printf("Ligne %d : ", i);
      test_generate_line(game_state[i]);
    }
    else {
      if (is_equal(game_state[i], first_line, 11)) {
        printf("Ligne %d : ", i);
        printf("OK\n");
      }
      else {
        printf("Ligne %d : ", i);
        printf("ERREUR\n");
      
      }
    }
  }
  
}

int main() {
  printf("\nLancement de test_generate...\n");

  printf("- Test de generate_forest : ");
  test_generate_forest();
  printf("- Test de generate_waterlily : ");
  test_generate_waterlily();
  printf("- Test de generate_road : ");
  test_generate_road();
  printf("- Test de generate_river : ");
  test_generate_river();
  printf("- Test de generate_train : ");
  test_generate_train();
  printf("- Test de generate_line : ");
  char line[11];
  generate_line(line, 20, 20, 20, 20);
  test_generate_line(line);
  printf("- Test de generate_new_line : ");
  test_generate_new_line();
  printf("- Test de generate_start_board :\n");
  test_generate_start_board();

  printf("...Fin de test_generate\n\n");
  return 0;
}
