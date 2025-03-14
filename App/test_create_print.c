#include "create_print.h"
#include "array.h"
#include <assert.h>
#include <stdio.h>

void test_create_print_static() {
    char static_line[11] = {'s', '|', '#', '~', 'u', 'o', '#', '#', '#', '#', '#'}; // ligne statique avec tous les éléments possibles
    char print_line[10];
    create_print_static(static_line, print_line);
    char expected[10] = {'|', '#', '~', 'u', 'o', '#', '#', '#', '#', '#'};
    assert(is_equal(print_line, expected, 10));

    printf("OK\n");
}

void test_place_cars() {
    // à droite
    char road_right[11] = {'d', 'r', 1, 2, 2, 'd', 2, 3}; // 2 voitures de taille 2, espacées de 2, commençant à la position 3, route vers la droite
    char print_line[10] = {'-', '-', '-', '-', '-', '-', '-', '-', '-', '-'};
    place_cars(road_right, print_line);
    char expected_right[10] = {'-', '-', 'v', 'v', '-', '-', '-', '-', 'v', 'v'};
    assert(is_equal(print_line, expected_right, 10));

    // à gauche
    char road_left[11] = {'d', 'r', 1, 2, 2, 'g', 2, 3}; // 2 voitures de taille 2, espacées de 2, commençant à la position 3, route vers la gauche
    char print_line_left[10] = {'-', '-', '-', '-', '-', '-', '-', '-', '-', '-'};
    place_cars(road_left, print_line_left);
    char expected_left[10] = {'-', '-', '-', 'v', 'v', '-', '-', 'v', 'v', '-'};
    assert(is_equal(print_line_left, expected_left, 10));
    printf("OK\n");
}

void test_create_print_road() {
    char road[11] = {'d', 'r', 1, 2, 1, 'd', 2, 3}; // 1 voitures de taille 2, espacement sans importance, commençant à la position 3, route vers la droite
    char print_line[10];
    create_print_road(road, print_line);
    char expected[10] = {'-', '-', 'v', 'v', '-', '-', '-', '-', '-', '-'};
    assert(is_equal(print_line, expected, 10));
    printf("OK\n");
}

void test_place_trunk() {
    char river[11] = {'d', 'e', 1, 'd', 2, 3, 2, 8, 3}; // 2 troncs: position 3 longueur 2, position 8 longueur 3 en mettant le 0 à gauche
    char print_line[10] = {'~', '~', '~', '~', '~', '~', '~', '~', '~', '~'};
    place_trunk(river, print_line);
    char expected[10] = {'~', '~', 'b', 'b', '~', '~', 'b', 'b', 'b', '~'};
    assert(is_equal(print_line, expected, 10));

    char river_left[11] = {'d', 'e', 1, 'g', 2, 3, 2, 8, 3}; // 2 troncs: position 3 longueur 2, position 8 longueur 3 en mettant le 0 à droite
    char print_line_left[10] = {'~', '~', '~', '~', '~', '~', '~', '~', '~', '~'};
    place_trunk(river_left, print_line_left);
    char expected_left[10] = {'~', 'b', 'b', 'b', '~', '~', 'b', 'b', '~', '~'};
    assert(is_equal(print_line_left, expected_left, 10));
    printf("OK\n");
}

void test_create_print_river() {
    char river[11] = {'d', 'e', 1, 'd', 3, 1, 2, 4, 2, 8, 2};
    char print_line[10];
    create_print_river(river, print_line);
    char expected[10] = {'b', 'b', '~', 'b', 'b', '~', '~', 'b', 'b', '~'};
    assert(is_equal(print_line, expected, 10));
    printf("OK\n");
}

void test_place_train() {
    // Test train at beginning
    char train[11] = {'d', 't', 'd', 1, 3, 3};
    char print_line[10] = {'=', '=', '=', '=', '=', '=', '=', '=', '=', '='};
    place_train(train, print_line);
    char expected[10] = {'t', 't', 't', 't', '=', '=', '=', '=', '=', '='};
    assert(is_equal(print_line, expected, 10));

    // Test train at beginning from left
    char train_left[11] = {'d', 't', 'g', 1, 3, 3};
    char print_line_left[10] = {'=', '=', '=', '=', '=', '=', '=', '=', '=', '='};
    place_train(train_left, print_line_left);
    char expected_left[10] = {'=', '=', '=', '=', '=', '=', 't', 't', 't', 't'};
    assert(is_equal(print_line_left, expected_left, 10));

    // Test full train line
    char train_full[11] = {'d', 't', 'd', 1, 15, 3};
    char print_line_full[10] = {'=', '=', '=', '=', '=', '=', '=', '=', '=', '='};
    place_train(train_full, print_line_full);
    char expected_full[10] = {'t', 't', 't', 't', 't', 't', 't', 't', 't', 't'};
    assert(is_equal(print_line_full, expected_full, 10));
    printf("OK\n");
}

void test_create_print_train() {
    char train[11] = {'d', 't', 'd', 1, 3, 3};
    char print_line[10];
    create_print_train(train, print_line);
    char expected[10] = {'t', 't', 't', 't', '=', '=', '=', '=', '=', '='};
    assert(is_equal(print_line, expected, 10));
    printf("OK\n");
}

int main() {
    printf("\nLancement de test_create_print...\n\n");

    printf("Test de create_print_static : ");
    test_create_print_static();

    printf("Test de place_cars : ");
    test_place_cars();

    printf("Test de create_print_road : ");
    test_create_print_road();

    printf("Test de place_trunk : ");
    test_place_trunk();

    printf("Test de create_print_river : ");
    test_create_print_river();

    printf("Test de place_train : ");
    test_place_train();

    printf("Test de create_print_train : ");
    test_create_print_train();


    printf("\n...Fin de test_create_print\n\n");
    return 0;
}
