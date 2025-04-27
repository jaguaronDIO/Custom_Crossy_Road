#ifndef ARRAY_H
#define ARRAY_H
#include <ncurses.h>
#include <stdio.h>
#include <stdlib.h>
void print_array(int length, char array[length]);
void print_matrix(int xlength, int ylength, char matrix[xlength][ylength]);
void print_arrayw(int length, char array[length]);
void print_matrixw(int xlength, int ylength, char matrix[xlength][ylength],int current_score, int best_score);
void print_array_digits(int length, char array[length]);
void copy_array(int length, char array1[length], char array2[length]);
void copy_matrix(int xlength, int ylength, char matrix1[xlength][ylength], char matrix2[xlength][ylength]);
int is_equal(char array1[], char array2[], int length);
void print_game(int xlength, int ylength, char print_matrix[xlength][ylength], int current_score, int best_score,int mac);
#endif
