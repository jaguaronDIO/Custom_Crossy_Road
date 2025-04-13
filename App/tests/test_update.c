#include "../src/update.h"
#include <assert.h>
#include <stdio.h>
#include "../src/array.h"
#include "test_update.h"

void test_update_road(void) {
  // à droite
  char road_right[11] = {'d', 'r', 1, 2, 2, 'd', 2, 0};
  for (int i = 1; i<11; i++) {
    update_road(road_right);
    char valid_road[11] = {'d', 'r', 1, 2, 2, 'd', 2, i%10};
    assert(is_equal(road_right, valid_road, 8));
  }
  // à gauche
  char road_left[11] = {'d', 'r', 1, 2, 2, 'g', 2, 0};
  for (int i = 9; i >= 0; i--) {
    update_road(road_left);
    char valid_road[11] = {'d', 'r', 1, 2, 2, 'g', 2, i};
    assert(is_equal(road_left, valid_road, 8));
  }

}

void test_update_river(void) {
  // à droite
  char river_right[11] = {'d', 'e', 1, 'd', 3, 0, 2, 3,2, 6, 2 };
  for (int i = 0; i < 10; i++) {
    update_river(river_right);
    char valid_river[11] = {'d', 'e', 1, 'd'};
    assert(is_equal(river_right, valid_river, 4));
    assert(river_right[4] == 2 || river_right[4] == 3);
    assert(river_right[5] < 10 && river_right[5] >= 0);
    assert(river_right[6] < 5 && river_right[6] >= 1);
    assert(river_right[7] < 13 && river_right[7] >= 0);
    assert(river_right[8] < 5 && river_right[8] >= 1);
    assert(river_right[9] < 13 && river_right[9] >= 0);
  }

  // à gauche
  char river_left[11] = {'d', 'e', 1, 'g', 3, 0, 2, 3,2, 6, 2 };
  for (int i = 0; i < 10; i++) {
    update_river(river_left);
    char valid_river[11] = {'d', 'e', 1, 'g'};
    assert(is_equal(river_left, valid_river, 4));
    assert(river_left[4] == 2 || river_left[4] == 3);
    assert(river_left[5] < 10 && river_left[5] >= 0);
    assert(river_left[6] < 5 && river_left[6] >= 1);
    assert(river_left[7] < 13 && river_left[7] >= 0);
    assert(river_left[8] < 5 && river_left[8] >= 1);
    assert(river_left[9] < 13 && river_left[9] >= 0);
  }

}

void test_update_train(void) {
  // à droite
  char train_right[11] = {'d', 't', 'd', 1, 0, 3};
  for (int i = 0; i < 12; i++) {
    update_train(train_right);
    char valid_train[11] = {'d', 't', 'd', 0, i * 3, 3};
    if (valid_train[4] > 30) {
      valid_train[4] = -1;
      assert(train_right[3] >= 0 && train_right[3] < 21);
      valid_train[3] = train_right[3];
    }
    assert(is_equal(train_right, valid_train, 6));
  }

  // à gauche
  char train_left[11] = {'d', 't', 'g', 1, 0, 3};
  for (int i = 0; i < 12; i++) {
    update_train(train_left);
    char valid_train[11] = {'d', 't', 'g', 0, i * 3, 3};
    if (valid_train[4] > 30) {
      valid_train[4] = -1;
      assert(train_left[3] >= 0 && train_left[3] < 21);
      valid_train[3] = train_left[3];
    }
    assert(is_equal(train_left, valid_train, 6));
  }


}

void test_update(void) {
  printf("\nLancement de test_update...\n");

  printf("Test de update_road : ");
  test_update_road();
  printf("OK\n");

  printf("Test de update_river : ");
  test_update_river();
  printf("OK\n");

  printf("Test de update_train : ");
  test_update_train();
  printf("OK\n");

  printf("...Fin de test_update\n\n");
}
