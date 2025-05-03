#ifndef MENU_H
#define MENU_H
#include <ncurses.h>
#include <stdlib.h>
#include "string.h"

// Déclarations externes des variables globales
extern int game_over;
extern int exit_game;
extern int start_game;
extern int paused;

char print_death_screen(int best_score, int current_score, int start_game);
char print_start_menu(void);
char print_pause_menu(void);
int print_mode_menu(void);
#endif
