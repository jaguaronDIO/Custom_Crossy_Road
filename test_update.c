#include "update.h"
#include <assert.h>
#include <stdio.h>
#include "array.h"

void test_update_road() {
  // à droite
  char road[11] = {'d', 'r', 1, 2, 2, 'd', 2, 0};
  for (int i = 1; i<11; i++) {
    update_road(road);
    char valid_road[11] = {'d', 'r', 1, 2, 2, 'd', 2, i%10};
    assert(is_equal(road, valid_road, 8));
  }
  for (int i = 9; i >= 0; i++) {
    update_road(road);
    char valid_road[11] = {'g', 'r', 1, 2, 2, 'd', 2, i};
    assert(is_equal(road, valid_road, 8));
  }

  printf("OK\n");
}

void test_update_river() {
  // Test movement with 2 logs
  char river[11] = {'d', 'e', 1, 'd', 2, 3, 2, 6, 2, 0, 0};
  update_river(river);
  assert(river[5] == 4 &&
         river[7] == 7); // Both positions should increment by 1

  // Test movement with 3 logs
  char river_three[11] = {'d', 'e', 1, 'd', 3, 0, 2, 3, 2, 6, 2};
  update_river(river_three);
  assert(river_three[5] == 1 && river_three[7] == 4 && river_three[9] == 7);

  // Test log reset when reaching end
  char river_reset[11] = {'d', 'e', 1, 'd', 2, 8, 2, 8, 2, 0, 0};
  update_river(river_reset);
  assert(river_reset[7] ==
         river_reset[5]); // Second log should reset to first log's position
  printf("OK\n");
}

void test_update_train() {
  // Test train movement
  char train[11] = {'d', 't', 'd', 0, 5, 3, 0, 0, 0, 0, 0};
  update_train(train);
  assert(train[4] == 8); // Position should be 5 + 3 = 8

  // Test train timer
  char train_timer[11] = {'d', 't', 'd', 5, -1, 3, 0, 0, 0, 0, 0};
  update_train(train_timer);
  assert(train_timer[3] == 4 &&
         train_timer[4] == -1); // Timer should decrease, position unchanged

  // Test train reset
  char train_reset[11] = {'d', 't', 'd', 0, 29, 3, 0, 0, 0, 0, 0};
  update_train(train_reset);
  assert(train_reset[4] == -1); // Train should reset when position > 30
  printf("OK\n");
}

void test_update_game_state() {
  int xlength = 3;
  int ylength = 11;
  char game_state[3][11] = {
      {'d', 'r', 1, 2, 2, 'd', 2, 5, 0, 0, 0}, // Road
      {'d', 'e', 1, 'd', 2, 3, 2, 6, 2, 0, 0}, // River
      {'d', 't', 'd', 0, 5, 3, 0, 0, 0, 0, 0}  // Train
  };

  update_game_state(xlength, ylength, game_state);

  assert(game_state[0][7] == 6 && // Road updated
         game_state[1][5] == 4 && // River updated
         game_state[2][4] == 8);  // Train updated
  printf("OK\n");
}

int main() {
  printf("\nLancement de test_update...\n\n");

  printf("Test de update_road : ");
  test_update_road();

  printf("Test de update_river : ");
  test_update_river();

  printf("Test de update_train : ");
  test_update_train();

  printf("Test de update_game_state : ");
  test_update_game_state();

  printf("\n...Fin de test_update\n\n");
  return 0;
}
