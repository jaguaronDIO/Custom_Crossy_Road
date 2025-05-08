#ifndef MENU_H
#define MENU_H
#include <ncurses.h>
#include <stdlib.h>
#include "string.h"

char print_death_screen(int best_score, int current_score, int start_game);
int print_start_menu(void);
char print_pause_menu(void);
int print_mode_menu(void);
#endif
