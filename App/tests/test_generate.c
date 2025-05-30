#include "test_generate.h"







void test_generate_forest(void) {
  char line[11];
  generate_forest(line);

  assert(line[0] == 's');
  for (int i = 1; i < 11; i++) {
    assert(line[i] == '|' || line[i] == '#' || line[i] == 'o');
  }
} 

void test_generate_waterlily(void) {
  char line[11];
  generate_waterlily(line);

  assert(line[0] == 's');
  for (int i = 1; i < 11; i++) {
    assert(line[i] == '~' || line[i] == 'u');
  }
}

void test_generate_road(void) {
  char line[11];
  int speed = 2;
  int car_size = 2;
  int car_number = 2;
  char direction = 'd';
  int gap = 2;

  generate_road(speed, car_size, car_number, direction, gap, line);

  assert(line[0] == 'd' && line[1] == 'r' && line[2] == speed &&
         line[3] == car_size && line[4] == car_number &&
         line[5] == direction && line[6] == gap && line[7] >= 0 &&
         line[7] <= 9); // Position première voiture valide
}

void test_generate_river(void) {
  char line[11];
  int speed = 1;
  char direction = 'd';

  generate_river(speed, direction, line);

  assert(line[0] == 'd' && line[1] == 'e' && line[2] == speed &&
         line[3] == direction);

  if (line[4] == 2) {
    assert(line[5] >= 0 && line[5] <= 9); // Position premier tronc
    assert(line[6] >= 1 && line[6] <= 4); // Taille premier tronc
    assert(line[7] >= 0 && line[7] <= 9); // Position deuxième tronc
    assert(line[8] >= 1 && line[8] <= 4); // Taille deuxième tronc
  } else if (line[4] == 3) {
    assert(line[5] == 0);                 // Position premier tronc
    assert(line[6] >= 1 && line[6] <= 2); // Taille premier tronc
    assert(line[7] == 3);                 // Position deuxième tronc
    assert(line[8] >= 1 && line[8] <= 2); // Taille deuxième tronc
    assert(line[9] == 6);                 // Position troisième tronc
    assert(line[10] >= 1 && line[10] <= 2); // Taille troisième tronc
  } else {
    assert(0); // pas le bon nombre de troncs
  }
}

void test_generate_train(void) {
  char line[11];
  char direction = 'd';
  int speed = 3;

  generate_train(line, direction, speed);

  assert(line[0] == 'd' && line[1] == 't' && line[2] == direction &&
         line[3] >= 0 &&                  // Timer valide (plus que 20 sinon la ligne change)
         line[4] == -1 &&                 // Position initiale
         line[5] == speed);               // Vitesse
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

void test_generate_new_line(void) {
  char under_line[11];
  generate_line(under_line, 20, 20, 20, 20, 'd'); 
  char line[11];
  generate_new_line(under_line, line, 1, false);
  test_generate_line(line);
}

void test_generate_start_board(void) {
  int xlength = 10;
  int ylength = 11;
  char game_state[xlength][ylength];
  int coin_map[MATRIX_HEIGHT_ACCESS][MATRIX_WIDTH_ACCESS] = {{0}};

  generate_start_board(xlength, ylength, game_state, 1, coin_map);
  char first_line[] = {'s', '|', '#', '#', '#', '#', '#', '#', '#', '#', '|'};

  for (int i = 0; i < 10; i++) {
    if (i < 4) {
      test_generate_line(game_state[i]);
    } else {
      assert(is_equal(game_state[i], first_line, 11));
    }
  }
  
}

void test_generate(void) {
  printf("\nLancement de test_generate...\n");

  printf("- Test de generate_forest : ");
  test_generate_forest();
  printf("OK\n");
  printf("- Test de generate_waterlily : ");
  test_generate_waterlily();
  printf("OK\n");
  printf("- Test de generate_road : ");
  test_generate_road();
  printf("OK\n");
  printf("- Test de generate_river : ");
  test_generate_river();
  printf("OK\n");
  printf("- Test de generate_train : ");
  test_generate_train();
  printf("OK\n");
  printf("- Test de generate_line : ");
  char line[11];
  generate_line(line, 20, 20, 20, 20,'d');
  test_generate_line(line);
  printf("OK\n");
  printf("- Test de generate_new_line : ");
  test_generate_new_line();
  printf("OK\n");
  printf("- Test de generate_start_board :");
  test_generate_start_board();
  printf("OK\n");

  printf("...Fin de test_generate\n\n");
}
