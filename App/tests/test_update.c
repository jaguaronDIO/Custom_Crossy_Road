#include "test_update.h"



void test_update_road(void) {


  // vers la droite 


  char road_right[11] = {'d', 'r', 0x11, 2, 2, 'd', 2, 0};

  int expected_pos_right = 0;
  char speed_encoded_right = 0x11; 

  for (int i = 1; i < 11; i++) {
    update_road(road_right);
    char valid_road[11] = {'d', 'r', 0, 2, 2, 'd', 2, 0};

    if ((i % 2) == 1) {                  
      speed_encoded_right = 0x10;
      expected_pos_right = (expected_pos_right + 1) % 10;
    } else {                             
      speed_encoded_right = 0x11;
    }

    valid_road[2] = speed_encoded_right;
    valid_road[7] = expected_pos_right;

    assert(is_equal(road_right, valid_road, 8));
  }


  // vers la gauche 


  char road_left[11] = {'d', 'r', 0x11, 2, 2, 'g', 2, 0};

  int expected_pos_left = 0;
  char speed_encoded_left = 0x11;

  for (int i = 1; i < 11; i++) {
    update_road(road_left);

    char valid_road[11] = {'d', 'r', 0, 2, 2, 'g', 2, 0};

    if ((i % 2) == 1) {
      speed_encoded_left = 0x10;
      expected_pos_left = expected_pos_left - 1;
      if (expected_pos_left < 0) expected_pos_left += 10;
    } else {
      speed_encoded_left = 0x11;
    }

    valid_road[2] = speed_encoded_left;
    valid_road[7] = expected_pos_left;

    assert(is_equal(road_left, valid_road, 8));
  }
}

void test_update_river(void) {
 

  // Vers la droite


  char river_right[11] = {'d', 'e', 0x11, 'd', 2, 0, 2, 3, 2, 6, 2};
  int tick = 0;

  for (int i = 0; i < 10; i++) {
    update_river(river_right);

    if (tick % 2 == 0) {
      assert(CURRENT_SPEED(RIVER_SPEED(river_right)) == 0);
    } else {
      assert(CURRENT_SPEED(RIVER_SPEED(river_right)) == 1);
    }

    assert(RIVER_TRUNK_NUMBER(river_right) == 2 || RIVER_TRUNK_NUMBER(river_right) == 3);

    for (int t = 0; t < RIVER_TRUNK_NUMBER(river_right); t++) {
      int pos = RIVER_ITH_TRUNK_POSITION(river_right, t);
      int size = RIVER_ITH_TRUNK_SIZE(river_right, t);
      assert(pos >= 0 && pos < 13);
      assert(size >= 1 && size <= 4);
    }
    tick++;
  }

  // Vers la gauche


  char river_left[11] = {'d', 'e', 0x11, 'g', 2, 0, 2, 3, 2, 6, 2};
  tick = 0;

  for (int i = 0; i < 10; i++) {
    update_river(river_left);

    if (tick % 2 == 0) {
      assert(CURRENT_SPEED(RIVER_SPEED(river_left)) == 0);
    } else {
      assert(CURRENT_SPEED(RIVER_SPEED(river_left)) == 1);
    }

    assert(RIVER_TRUNK_NUMBER(river_left) == 2 || RIVER_TRUNK_NUMBER(river_left) == 3);

    for (int t = 0; t < RIVER_TRUNK_NUMBER(river_left); t++) {
      int pos = RIVER_ITH_TRUNK_POSITION(river_left, t);
      int size = RIVER_ITH_TRUNK_SIZE(river_left, t);
      assert(pos >= 0 && pos < 13);
      assert(size >= 1 && size <= 4);
    }
    tick++;
  }
}

void test_update_train(void) {


  // à droite
  char train_right[11] = {'d', 't', 'd', 1, 0, 3};
  for (int i = 0; i < 12; i++) {
    update_train(train_right);
    char valid_train[11] = {'d', 't', 'd', 1, 0, 3};
    
    if (CURRENT_SPEED(train_right[5]) == 0) {
      valid_train[5] = 3;  // SPEED=0, CURRENT_SPEED=3
      
      // Si timer == 0, on avance de 2, sinon on décremente le timer
      if (train_right[3] == 0) {
        if (train_right[4] + 2 > 30) {
          valid_train[4] = -1;
          assert(train_right[3] >= 0 && train_right[3] < 40);
          valid_train[3] = train_right[3];
        } else {
          valid_train[4] = train_right[4];  // Position actuelle
        }
      } else {
        valid_train[3] = train_right[3];  // Timer actuel
        valid_train[4] = train_right[4];  // Position actuelle
      }
    } else {
      valid_train[5] = train_right[5];  // La valeur après incrémentation
    }
    
    assert(is_equal(train_right, valid_train, 6));
  }


  // vers la gauche


  char train_left[11] = {'d', 't', 'g', 1, 0, 3};
  for (int i = 0; i < 12; i++) {
    update_train(train_left);
    char valid_train[11] = {'d', 't', 'g', 1, 0, 3};
    
    if (CURRENT_SPEED(train_left[5]) == 0) {
      valid_train[5] = 3; 
      
      if (train_left[3] == 0) {
        if (train_left[4] + 2 > 30) {
          valid_train[4] = -1;
          assert(train_left[3] >= 0 && train_left[3] < 40);
          valid_train[3] = train_left[3];
        } else {
          valid_train[4] = train_left[4];  
        }
      } else {
        valid_train[3] = train_left[3];  
        valid_train[4] = train_left[4]; 
      }
    } else {
      valid_train[5] = train_left[5];  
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
