#ifndef MENU_H
#define MENU_H
#include <ncurses.h>
#include <stdlib.h>
#include "string.h"

// Déclarations externes des variables globales
extern int game_over;
extern int exit_game;
extern int start_game;

char print_death_screen(int best_score, int current_score, int start_game);
int print_start_menu(int* coins, int possessed_skin[3]);
char print_pause_menu(void);
int print_mode_menu(void);
int print_shop_menu(int* coins, int possessed_skin[3]);


#endif
