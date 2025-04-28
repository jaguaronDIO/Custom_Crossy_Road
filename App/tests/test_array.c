#include <stdio.h>
#include "../src/array.h"
#include "test_array.h"

void test_print_array(void) {
    printf("- Test de print_array:\n");
    char array[] = {'a', 'b', 'c'};
    printf("Résultat attendu : a b c\n");
    printf("Résultat obtenu : ");
    print_array(3, array);
}

void test_print_matrix(void) {
    printf("- Test de print_matrix:\n");
    char matrix[2][2] = {
        {'1', '2'},
        {'3', '4'}
    };
    printf("Résultat attendu :\n");
    printf("1 2\n");
    printf("3 4\n");
    printf("Résultat obtenu : \n");
    print_matrix(2, 2, matrix);
}

void test_print_array_digits(void) {
    printf("- Test de print_array_digits:\n");
    char digits[] = {1, 2, 3};
    printf("Résultat attendu : 1 2 3\n");
    printf("Résultat obtenu : ");
    print_array_digits(3, digits);
}

void test_copy_array(void) {
    printf("- Test de copy_array:\n");
    char source[] = {'x', 'y', 'z'};
    char dest[3];
    
    printf("Tableau à copier : ");
    print_array(3, source);
    
    copy_array(3, source, dest);
    
    printf("Tableau copié : ");
    print_array(3, dest);
}

void test_is_equal(void) {
    printf("- Test de is_equal:\n");
    char array1[] = {'a', 'b', 'c'};
    char array2[] = {'a', 'b', 'c'};
    char array3[] = {'a', 'b', 'd'};
    
    printf("Résultat attendu : 1 0\n");
    printf("Résultat obtenu : %d %d\n", is_equal(array1, array2, 3), is_equal(array1, array3, 3));
}

void test_array(void) {
    printf("\nLancement de test_array...\n");
    
    test_print_array();
    test_print_matrix();
    test_print_array_digits();
    test_copy_array();
    test_is_equal();
    
    printf("...Fin de test_array\n\n");
}
