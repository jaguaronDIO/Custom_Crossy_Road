#ifndef ARRAY_H
#define ARRAY_H
#include <ncurses.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h> 
#include "string.h"
#include <sys/ioctl.h> // Pour ioctl et TIOCGWINSZ, utilisé pour obtenir la taille du terminal


void print_array(int length, char array[length]);
void print_matrix(int xlength, int ylength, char matrix[xlength][ylength]);
void print_arrayw(int length, char array[length]);
void print_matrixw(int xlength, int ylength, char matrix[xlength][ylength],int current_score, int best_score);
void print_array_digits(int length, char array[length]);
void copy_array(int length, char array1[length], char array2[length]);
void int_copy_array(int length, int array1[length], int array2[length]);
void set_zero_array(int length, int array[length]);
void set_zero_3d_matrix(int xlength, int ylength, int zlength, int matrix[xlength][ylength][zlength]);
void copy_matrix(int xlength, int ylength, char matrix1[xlength][ylength], char matrix2[xlength][ylength]);
int is_equal(char array1[], char array2[], int length);
void print_game(int xlength, int ylength, char print_matrix[xlength][ylength], int current_score, int best_score, int player_skin,int coin_collected);
void enable_alternate_screen(void);
void disable_alternate_screen(void) ;
int command_exists(const char *cmd) ;
void get_terminal_size(int *rows, int *cols);
int is_probably_fullscreen(void);
void try_fullscreen(void);
void exit_fullscreen(void);
void leave_game(void);

#endif
