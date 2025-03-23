#define _POSIX_C_SOURCE 200112L
#include <locale.h>
#include <ncurses.h>
#include <stdio.h>
#include <stdlib.h>
#include <sys/time.h>
#include <time.h>
#include <unistd.h>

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
             char p_matrix[xlength][xlength], int x, int y, int current_score,
             int best_score, int mac) {

  // s'occupe de mettre à jour et afficher le jeu
  clear();
  update_game_state(xlength, ylength, game_state);
  create_print_game_state(xlength, ylength, game_state, p_matrix);
  p_matrix[x][y] = 'X';
  print_game(xlength, xlength, p_matrix, current_score, best_score, mac);
}

int valid_move(int new_x, int new_y, int xlength, int ylength,
               char p_matrix[xlength][xlength]) {

  // vérifie si le mouvement est dans le terrain
  if (new_x < 0 || new_x >= xlength || new_y < 0 || new_y >= ylength) {
    return 0;
  }

  // Si c'est un arbre (|), un rocher (o), une voiture (v), un train (t) ou de
  // l'eau (~) on ne peut pas se déplacer
  if (p_matrix[new_x][new_y] == '|') {
    return 0;
  }
  if (p_matrix[new_x][new_y] == 'v') {
    return 0;
  }
  if (p_matrix[new_x][new_y] == 'o') {
    return 0;
  }
  if (p_matrix[new_x][new_y] == 't') {
    return 0;
  }
  if (p_matrix[new_x][new_y] == '~') {
    return 0;
  }

  return 1;
}

int main(void) {
  int mac = 0;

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

  int current_score = 0; // Variable pour le score
  int best_score = 0;    // Variable pour le meilleur score

  p_matrix[x][y] = 'X';
  print_game(10, 10, p_matrix, current_score, best_score, mac);

  int i = 0;
  struct timeval last_update, current_time;
  gettimeofday(&last_update, NULL);

  while (2 == 2) {
    gettimeofday(&current_time, NULL);

    // calcule le temps passé depuis la dernière update en microsecondes
    long time_diff = (current_time.tv_sec - last_update.tv_sec) *
                         1000000 + // tv_sec est en secondes d'où le *1000000
                     (current_time.tv_usec -
                      last_update.tv_usec); // u_sec est en microsecondes donc
                                            // là rien besoin de changer

    ch = getch();
    switch (ch) { // récupère le caractère préssé

    // Gauche
    case 'q':
      if (y > 0)
        if (valid_move(x, y - 1, 10, 10, p_matrix)) {
          y--;
        }
      clear();
      create_print_game_state(10, 11, game_state, p_matrix);
      p_matrix[x][y] = 'X';
      print_game(10, 10, p_matrix, current_score, best_score, mac);
      break;

    // Droite
    case 'd':
      if (y < SIZE - 1)
        if (valid_move(x, y + 1, 10, 10, p_matrix)) {
          y++;
        }
      clear();
      create_print_game_state(10, 11, game_state, p_matrix);
      p_matrix[x][y] = 'X';
      print_game(10, 10, p_matrix, current_score, best_score, mac);
      break;

    // Haut
    case 'z':
      if (x > 0)
        if (valid_move(x - 1, y, 10, 10, p_matrix)) {
          x--;
          current_score++;
          if (current_score > best_score) {
            best_score = current_score;
          }
        }
      clear();
      create_print_game_state(10, 11, game_state, p_matrix);
      p_matrix[x][y] = 'X';
      print_game(10, 10, p_matrix, current_score, best_score, mac);
      break;

    // Bas
    case 's':
      if (x < SIZE - 1)
        if (valid_move(x + 1, y, 10, 10, p_matrix)) {
          x++;
          current_score--;
        }
      clear();
      create_print_game_state(10, 11, game_state, p_matrix);
      p_matrix[x][y] = 'X';
      print_game(10, 10, p_matrix, current_score, best_score, mac);
      break;
    case 'x':
      endwin();
      return 0;
    }

    if (time_diff >=
        300000) { // si le temps depuis la dernière update est supérieur à ce
                  // nombre (en microsecondes toujours)
      last_update = current_time;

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
      rewrite(10, 11, game_state, p_matrix, x, y, current_score, best_score,
              mac);
    }
  }
  endwin();

  return 0;
}
