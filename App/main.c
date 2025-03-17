#define _POSIX_C_SOURCE 200112L
#include <ncurses.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <unistd.h>
#include <locale.h>

#include "array.h"
#include "create_print.h"
#include "generate.h"
#include "update.h"

void move_window(int xlength, int ylength, char game_state[xlength][ylength]) {
  // fait avancer la fenêtre
  for (int i = 8; i >= 0; i = i - 1) {
    copy_array(11, game_state[i], game_state[i + 1]);
  }
  generate_new_line(game_state[1], game_state[0]);
}

void rewrite(int xlength, int ylength, char game_state[xlength][ylength],
             char p_matrix[xlength][xlength], int x, int y) {

  // s'occupe de mettre à jour et afficher le jeu
  clear();
  update_game_state(xlength, ylength, game_state);
  create_print_game_state(xlength, ylength, game_state, p_matrix);
  p_matrix[x][y] = 'X';
  print_game(xlength, xlength, p_matrix);
}

typedef struct _game_board {
  int x;
  int y;
  char **game_state[10][10];
} game_board;

int main(void) {
  setlocale(LC_ALL, "en_US.UTF-8");
  setlocale(LC_CTYPE, "en_US.UTF-8");
  srand(time(NULL));
  char game_state[10][11];
  char p_matrix[10][10];

  int SIZE = 10;
  int x = SIZE / 2, y = SIZE / 2;
  int ch;

  initscr();             // met en plein écran
  start_color();         // active les couleurs
  raw();                 // récupère les caractères spéciaux
  noecho();              // cache ce qui se passe dans le terminal
  curs_set(0);           // chache la souris
  keypad(stdscr, TRUE);  // autorise les touches spéciales
  nodelay(stdscr, TRUE); // getch ne bloque pas le programme
  use_default_colors();  // utilise les couleurs par défaut

  setenv("NCURSES_NO_UTF8_ACS", "1", 1);
  refresh();

  generate_start_board(10, 11, game_state);
  create_print_game_state(10, 11, game_state, p_matrix);

  p_matrix[x][y] = 'X';
  print_game(10, 10, p_matrix);

  int i = 0;
  int time;
  while (2 == 2) {
    time = clock();

    ch = getch();
    switch (ch) { // récupère le caractère préssé
    case 'q':
      if (y > 0)
        y--;
      clear();
      create_print_game_state(10, 11, game_state, p_matrix);
      p_matrix[x][y] = 'X';
      print_game(10, 10, p_matrix);
      break;
    case 'd':
      if (y < SIZE - 1)
        y++;
      clear();
      create_print_game_state(10, 11, game_state, p_matrix);
      p_matrix[x][y] = 'X';
      print_game(10, 10, p_matrix);
      break;
    case 'z':
      if (x > 0)
        x--;
      clear();
      create_print_game_state(10, 11, game_state, p_matrix);
      p_matrix[x][y] = 'X';
      print_game(10, 10, p_matrix);
      break;
    case 's':
      if (x < SIZE - 1)
        x++;
      clear();
      create_print_game_state(10, 11, game_state, p_matrix);
      p_matrix[x][y] = 'X';
      print_game(10, 10, p_matrix);
      break;
    case 'x':
      endwin();
      return 0;
    }

    if (time % 500000 == 0) {

      if (i == 10) {
        i = 0;
        if (x == 9) {
          x = 9;
        } else {
          x++;
        }
        move_window(10, 11, game_state);
      } else {
        i++;
      }
      rewrite(10, 11, game_state, p_matrix, x, y);
    }
  }
  endwin();

  return 0;
}
