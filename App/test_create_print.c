#include "create_print.h"
#include "array.h"
#include <assert.h>
#include <stdio.h>

void test_create_print_static() {
    char static_line[11] = {'s', '*', 'x', 'x', '-', '~', 'v', 't', 'b', '*', '*'};
    char print_line[10];
    create_print_static(static_line, print_line);
    char expected[10] = {'*', 'x', 'x', '-', '~', 'v', 't', 'b', '*', '*'};
    assert(is_equal(print_line, expected, 10));
    printf("OK\n");
}

void test_place_cars() {
    printf("Test place_cars right direction: ");
    // Test right direction
    char road_right[11] = {'d', 'r', 1, 2, 2, 'd', 2, 3}; // 2 cars of length 2, spacing 2, starting at position 3
    char print_line[10] = {'-', '-', '-', '-', '-', '-', '-', '-', '-', '-'};
    place_cars(road_right, print_line);
    char expected_right[10] = {'-', '-', '-', 'v', 'v', '-', '-', 'v', 'v', '-'};
    assert(is_equal(print_line, expected_right, 10));
    printf("OK\n");

    printf("Test place_cars left direction: ");
    // Test left direction
    char road_left[11] = {'d', 'r', 1, 2, 2, 'g', 2, 3}; // 2 cars of length 2, spacing 2, starting at position 3
    char print_line_left[10] = {'-', '-', '-', '-', '-', '-', '-', '-', '-', '-'};
    place_cars(road_left, print_line_left);
    char expected_left[10] = {'-', '-', '-', 'v', 'v', '-', '-', 'v', 'v', '-'};
    assert(is_equal(print_line_left, expected_left, 10));
    printf("OK\n");
}

void test_create_print_road() {
    printf("Test create_print_road: ");
    char road[11] = {'d', 'r', 1, 2, 1, 'd', 2, 3}; // 1 car of length 2, starting at position 3
    char print_line[10];
    create_print_road(road, print_line);
    char expected[10] = {'-', '-', '-', 'v', 'v', '-', '-', '-', '-', '-'};
    assert(is_equal(print_line, expected, 10));
    printf("OK\n");
}

void test_place_trunk() {
    printf("Test place_trunk right direction: ");
    char river[11] = {'d', 'e', 1, 'd', 2, 3, 2, 6, 3}; // 2 trunks: pos 3 length 2, pos 6 length 3
    char print_line[10] = {'~', '~', '~', '~', '~', '~', '~', '~', '~', '~'};
    place_trunk(river, print_line);
    char expected[10] = {'~', '~', '~', 'b', 'b', '~', 'b', 'b', 'b', '~'};
    assert(is_equal(print_line, expected, 10));
    printf("OK\n");

    printf("Test place_trunk left direction: ");
    char river_left[11] = {'d', 'e', 1, 'g', 2, 3, 2, 6, 3}; // 2 trunks: pos 3 length 2, pos 6 length 3
    char print_line_left[10] = {'~', '~', '~', '~', '~', '~', '~', '~', '~', '~'};
    place_trunk(river_left, print_line_left);
    char expected_left[10] = {'~', 'b', 'b', '~', '~', '~', 'b', 'b', 'b', '~'};
    assert(is_equal(print_line_left, expected_left, 10));
    printf("OK\n");
}

void test_create_print_river() {
    printf("Test create_print_river: ");
    char river[11] = {'d', 'e', 1, 'd', 1, 3, 3}; // 1 trunk at position 3 of length 3
    char print_line[10];
    create_print_river(river, print_line);
    char expected[10] = {'~', '~', '~', 'b', 'b', 'b', '~', '~', '~', '~'};
    assert(is_equal(print_line, expected, 10));
    printf("OK\n");
}

void test_place_train() {
    printf("Test place_train right direction beginning: ");
    // Test train at beginning
    char train[11] = {'d', 't', 'd', 1, 3, 3};
    char print_line[10] = {'=', '=', '=', '=', '=', '=', '=', '=', '=', '='};
    place_train(train, print_line);
    char expected[10] = {'t', 't', 't', 't', '=', '=', '=', '=', '=', '='};
    assert(is_equal(print_line, expected, 10));
    printf("OK\n");

    printf("Test place_train left direction beginning: ");
    // Test train at beginning from left
    char train_left[11] = {'d', 't', 'g', 1, 3, 3};
    char print_line_left[10] = {'=', '=', '=', '=', '=', '=', '=', '=', '=', '='};
    place_train(train_left, print_line_left);
    char expected_left[10] = {'=', '=', '=', '=', '=', '=', 't', 't', 't', 't'};
    assert(is_equal(print_line_left, expected_left, 10));
    printf("OK\n");

    printf("Test place_train full line: ");
    // Test full train line
    char train_full[11] = {'d', 't', 'd', 1, 15, 3};
    char print_line_full[10] = {'=', '=', '=', '=', '=', '=', '=', '=', '=', '='};
    place_train(train_full, print_line_full);
    char expected_full[10] = {'t', 't', 't', 't', 't', 't', 't', 't', 't', 't'};
    assert(is_equal(print_line_full, expected_full, 10));
    printf("OK\n");
}

void test_create_print_train() {
    printf("Test create_print_train: ");
    char train[11] = {'d', 't', 'd', 1, 3, 3};
    char print_line[10];
    create_print_train(train, print_line);
    char expected[10] = {'t', 't', 't', 't', '=', '=', '=', '=', '=', '='};
    assert(is_equal(print_line, expected, 10));
    printf("OK\n");
}

void test_print_game_state() {
    printf("Test print_game_state: ");
    char game_state[4][11] = {
        {'s', '*', '*', '*', '*', '*', '*', '*', '*', '*', '*'}, // static line
        {'d', 'r', 1, 2, 1, 'd', 2, 3}, // road
        {'d', 'e', 1, 'd', 1, 3, 3}, // river
        {'d', 't', 'd', 1, 3, 3} // train
    };
    char print_matrix[4][10];
    print_game_state(4, 11, game_state, print_matrix);

    char expected[4][10] = {
        {'*', '*', '*', '*', '*', '*', '*', '*', '*', '*'}, // static line
        {'-', '-', '-', 'v', 'v', '-', '-', '-', '-', '-'}, // road with car
        {'~', '~', '~', 'b', 'b', 'b', '~', '~', '~', '~'}, // river with trunk
        {'t', 't', 't', 't', '=', '=', '=', '=', '=', '='} // train line
    };

    for(int i = 0; i < 4; i++) {
        assert(is_equal(print_matrix[i], expected[i], 10));
    }
    printf("OK\n");
}

int main() {
    printf("\nLancement de test_create_print...\n\n");

    printf("Test de create_print_static : ");
    test_create_print_static();

    printf("\nTest de place_cars :\n");
    test_place_cars();

    printf("\nTest de create_print_road : ");
    test_create_print_road();

    printf("\nTest de place_trunk :\n");
    test_place_trunk();

    printf("\nTest de create_print_river : ");
    test_create_print_river();

    printf("\nTest de place_train :\n");
    test_place_train();

    printf("\nTest de create_print_train : ");
    test_create_print_train();

    printf("\nTest de print_game_state : ");
    test_print_game_state();

    printf("\n...Fin de test_create_print\n\n");
    return 0;
}
