#ifndef MENU_H
#define MENU_H
#include <ncurses.h>

// Déclarations externes des variables globales
extern int game_over;
extern int exit_game;
extern int start_game;
extern int paused;

void print_death_screen(int best_score, int current_score, int start_game);
void print_start_menu(void);
void print_pause_menu(void);
#endif
