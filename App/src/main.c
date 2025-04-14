#define _POSIX_C_SOURCE 200112L
#define MATRIX_WIDTH_ACCESS 10  // Laisser 10
#define MATRIX_HEIGHT_ACCESS 10  // Laisser 10
#define GS_WIDTH 11  // Laisser 11
#include <stdio.h>
#include <stdlib.h>
#include <sys/time.h>
#include <time.h>
#include <unistd.h>
#include <locale.h>

#include "array.h"
#include "create_print.h"
#include "generate.h"
#include "update.h"
#include "menu.h"


void move_window(int xlength, int ylength, char game_state[xlength][ylength], int *x, int difficulty) {
  // fait avancer la fenêtre
  for (int i = MATRIX_HEIGHT_ACCESS - 2; i >= 0; i = i - 1) {
    copy_array(GS_WIDTH, game_state[i], game_state[i + 1]);
  }
  (*x)++;
  generate_new_line(game_state[1], game_state[0], difficulty);
}

void player_on_trunk(int xlength, int ylength, char game_state[xlength][ylength], char p_matrix[xlength][xlength], int *x, int *y, int current_score, int best_score, int mac){
  // Met à jour la position du joueur s'il est sur une bûche
if (IS_RIVER(game_state[*x]) && CURRENT_SPEED(RIVER_SPEED(game_state[*x])) == SPEED(RIVER_SPEED(game_state[*x]))) {
  if (RIVER_DIRECTION(game_state[*x]) == 'g' ) { // Si la direction est gauche
      if (*y > 0) {
          (*y)--;
      } else {
          game_over = 1; // Indique que le jeu doit se terminer
      }
  } else if (RIVER_DIRECTION(game_state[*x]) == 'd') { // Si la direction est droite
      if (*y < xlength - 1) {
          (*y)++;
      } else {
          game_over = 1; // Indique que le jeu doit se terminer
      }
  }
}
}

int valid_move(int new_x, int new_y, int xlength, int ylength, char p_matrix[xlength][xlength]) {

  // vérifie si le mouvement est dans le terrain
  if (new_x < 0 || new_x >= xlength || new_y < 0 || new_y >= ylength) {
    return 0;
  }

    // Si c'est un arbre (|), un rocher (o), une voiture (v), un train (t) ou de l'eau (~) on ne peut pas se déplacer
    // renvoie 0 si on ne peut pas se déplacer
    // renvoie 1 si le coup est mortel

    if (p_matrix[new_x][new_y] == '|') {
        return 0;
    }
    if (p_matrix[new_x][new_y] == 'v') {
        return 1;
    }
    if (p_matrix[new_x][new_y] == 'o') {
        return 0;
    }
        if (p_matrix[new_x][new_y] == 't') {
        return 1;
    }
        if (p_matrix[new_x][new_y] == '~') {
        return 1;
    }

    return 10;
}



int main(void) {

  int mode_sdl = 0;  // Variable pour savoir si on utilise la version graphique ou la version terminal
  printf("Voulez-vous utiliser le mode SDL (graphique) ? (1 pour Oui, 0 pour Non) [0 par défaut] : ");
  if (scanf("%d", &mode_sdl) != 1 && (mode_sdl != 0)) {
    mode_sdl = 0;  // Définit 0 par défaut si l'entrée est invalide
  }

  if (!mode_sdl) {
    int mac = 0;                     // Variable pour savoir si on est sur un mac (pour les problèmes de librairie et émojis)

    int clock = 0;                   // Variable pour savoir si on utilise la clock
    int x = MATRIX_WIDTH_ACCESS / 2, y = MATRIX_HEIGHT_ACCESS / 2;   // Position initiale du joueur
    int ch;                           // Variable pour les entrées
    int current_score = 0;            // Variable pour le score
    int best_score = 0;               // Variable pour le meilleur score
    int i = 0;                        // Compteur pour l'auto scrolling
    int difficulty = 0;               // Variable pour la difficulté
    int background_speed = 4;          // nombres de clocks avant d'updater l'arrière plan
      


    setlocale(LC_ALL, "en_US.UTF-8");
    srand(time(NULL));
    char game_state[MATRIX_HEIGHT_ACCESS][GS_WIDTH];
    char p_matrix[MATRIX_HEIGHT_ACCESS][MATRIX_WIDTH_ACCESS];



    initscr();             // met en plein écran
    start_color();         // active les couleurs
    raw();                 // récupère les caractères spéciaux
    noecho();              // cache ce qui se passe dans le terminal
    curs_set(0);           // cache la souris
    keypad(stdscr, TRUE);  // autorise les touches spéciales
    nodelay(stdscr, TRUE); // getch ne bloque pas le programme
    use_default_colors();  // utilise les couleurs par défaut
    setenv("NCURSES_NO_UTF8_ACS", "1", 1);

    while (!start_game){
      print_start_menu();
    }

    clear();
    generate_start_board(MATRIX_HEIGHT_ACCESS, GS_WIDTH, game_state, difficulty);
    create_print_game_state(MATRIX_HEIGHT_ACCESS, GS_WIDTH, game_state, p_matrix);
    p_matrix[x][y] = 'X';
    print_game(MATRIX_HEIGHT_ACCESS, MATRIX_WIDTH_ACCESS, p_matrix, current_score, best_score, mac);
    struct timeval last_update, current_time;
    gettimeofday(&last_update, NULL);
    long time_diff = 0;

    while (!exit_game) {

      gettimeofday(&current_time, NULL);

      // calcule le temps passé depuis la dernière update en microsecondes
      time_diff = (current_time.tv_sec - last_update.tv_sec) *
                          1000000 + // tv_sec est en secondes d'où le *1 000 000
                      (current_time.tv_usec -
                        last_update.tv_usec); // u_sec est en microsecondes donc
                                              // là rien besoin de changer
      if (time_diff > 16000) { // 16ms = 60fps
        // récupère le caractère préssé (tour du joueur)
        ch = getch();
        switch (ch) {
          // PAUSE 
          case ' ': 
            paused = 1; // Mettre le jeu en pause
            break;
          // Gauche
          case 'q':
            y--;
            break;
          // Droite
          case 'd':
            y++;
            break;
          //Haut
          case 'z':
            x--;
            break;
          //Bas
          case 's':
            x++;
            break;
          case 'x':
            endwin();
            return 0;
        }



        // met à jour l'arrière plan (tour de l'arrière plan)
        if (clock % background_speed == 0) {
          if (i == 60) {
            i = 0;
            move_window(MATRIX_HEIGHT_ACCESS, GS_WIDTH, game_state, &x, difficulty);
          } else {
            i++;
          }
          player_on_trunk(MATRIX_HEIGHT_ACCESS, GS_WIDTH, game_state, p_matrix, &x, &y,current_score,best_score,mac);
          update_game_state(MATRIX_HEIGHT_ACCESS, GS_WIDTH, game_state);
          create_print_game_state(MATRIX_HEIGHT_ACCESS, GS_WIDTH, game_state, p_matrix);
        }
        if (x < 3) {  // Si le joueur est en haut de l'écran afin qu'il puisse toujours avancer sans être freiner par le défilement automatique
          move_window(MATRIX_HEIGHT_ACCESS, GS_WIDTH, game_state, &x, difficulty);
          create_print_game_state(MATRIX_HEIGHT_ACCESS, GS_WIDTH, game_state, p_matrix);
        }



        // collisions + calcul score
        if (valid_move(x, y, MATRIX_HEIGHT_ACCESS, MATRIX_WIDTH_ACCESS, p_matrix) == 0) { // n'est pas valide, on annule le déplacement
          if (ch == 'q') {
            y++;
          } else if (ch == 'd') {
            y--;
          } else if (ch == 'z') {
            x++;
          } else if (ch == 's') {
            x--;
          }
        }
        else if (valid_move(x, y, MATRIX_HEIGHT_ACCESS, MATRIX_WIDTH_ACCESS, p_matrix) == 1) { // n'est pas valide et est mortel
          game_over = 1;
        }
        else { // valide
          if (ch == 'z') {
            current_score++;
            if (current_score > best_score) {
              best_score = current_score;
            }
          }
          else if (ch == 's') {
            current_score--;
          }
        }
        if (x == MATRIX_HEIGHT_ACCESS && i == 0) { // l'écran à rattrapé le joueur
          game_over = 1;
        }

        // gestion de la difficulté
        if (best_score > 250) {
          background_speed = 1;
        }
        else if (best_score > 200) {
          difficulty = 2;
        }
        else if (best_score > 150) {
          background_speed = 2;
        }
        else if (best_score > 100) {
          difficulty = 1;
        }
        else if (best_score > 50) {
          background_speed = 3;
        }


        // Affichage
        if (game_over) { // Si le joueur est mort
          print_death_screen(best_score);
          if(exit_game){
            break;
          }
        }
        else { // Affiche le jeu
          create_print_game_state(MATRIX_HEIGHT_ACCESS, GS_WIDTH, game_state, p_matrix);
          p_matrix[x][y] = 'X';
          print_game(MATRIX_HEIGHT_ACCESS, MATRIX_WIDTH_ACCESS, p_matrix, current_score, best_score, mac);
          refresh();
        }


        // Gestion du temps
        clock++;
        last_update = current_time;
      }

      // ----------------


      if (paused) {
        clear();
        print_pause_menu();
        refresh();

        flushinp(); // Vide le tampon d'entrée pour éviter les entrées résiduelles

        int ch;
        while ((ch = getch()) != ' ') {
            if (ch == 'x') { // Permet de quitter même en pause
                exit_game = 1;
                break;
            }
        }

        paused = 0; // Reprendre le jeu
        clear();
        print_game(MATRIX_HEIGHT_ACCESS, MATRIX_WIDTH_ACCESS, p_matrix, current_score, best_score, mac);
        refresh();
        continue; // Revenir au début de la boucle principale
      }
    }
    endwin();
  } 
  // ----------------------------------------------------------------------------------------------------------
  // ----------------------------------------------------------------------------------------------------------
  // ----------------------------------------------------------------------------------------------------------
  // MODE SDL  
  else {
    
  }

  return 0;
}
