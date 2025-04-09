#define _POSIX_C_SOURCE 200112L
#define SIZE 10
#include <ncurses.h>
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


int game_over = 0; // Variable globale pour indiquer si le jeu doit se terminer
int exit_game = 0; // Variable globale pour indiquer si le programme doit se terminer
int start_game = 0; // Variable globale pour indiquer si le jeu a commencé
int paused = 0; // 0 = jeu en cours, 1 = jeu en pause


void move_window(int xlength, int ylength, char game_state[xlength][ylength],int *x, int difficulty) {
  // fait avancer la fenêtre
  for (int i = 8; i >= 0; i = i - 1) {
    copy_array(11, game_state[i], game_state[i + 1]);
  }
  (*x)++;
  generate_new_line(game_state[1], game_state[0], difficulty);
}

void print_death_screen(int best_score) {
  // affiche l'écran de mort
  clear();

  char* POULE[]={

    "                                                           ############//*%                         ",
    "                                    #(///######////..  ##########((((((((#//.                       ",
    "                                 %//###(((((((((((#############((((((///(((#/(/                     ",
    "                                /(##(((((((((/////(((##########(((((((///(((#//                     ",
    "                               *###(((((((((((((////(((#########((((((((((((#//                     ",
    "                               /###(((((((((((((((///((##########(((((((((((#//                     ",
    "                               ############((((((((/*,,,/##########(((((((###/(                     ",
    "                           (##############,,,,,,..................##########,                       ",
    "                        #############(,,,,,............................### ..                       ",
    "                      .((#########,,,,......................................                         ",
    "                      ((((((####,,,,...........................................                ",
    "                     (((((((((,,,.................................................               ",
    "                     (((((((,,,....................................................             ",
    "                      (((((,,,.....................................................                ",
    "                       (((,,,.......................................................               ",
    "                         ,,,........................................................              ",
    "                  ,,,,,,,,,,...........%%%%........................................                ",
    "               ,....,,,,,,,...........%&%%%%........................................              ",
    "            ,,.......,,,,,.............#&&&.........................................               ",
    "           ,.......,,,,,,............................................................              ",
    "          ,,.....,,,,,,,,............................................................              ",
    "         ,,,.,,,,,,,,,,,..............................................................             ",
    "         ***************,..............................................................           ",
    "            ************,..............................................................           ",
    "                 *******,...............................................................            ",
    "                 (######................................................................           ",
    "               ((##(####,................................................................          ",
    "              %(##(#####,................................................................         ",
    "              (#########,.................................................................         ",
    "              ###(######...................................................................        ",
    "              ######### ,,,................................................................        ",
    "                        ,,,,,..............................................................         ",
    "                         ,,,,,.......,,,,,,,,,,...,.,,,,,,,,,,,............................        ",
    "                          ,,,,,,,,,,,,,,  ,,,,,,,,,,,,,,,  ,,,,,,,,,,,,,,   ,.............          ",
    "                                                                                                    ",
    
    
  };

  for (int i = 0; i < 35; i++) {
    mvprintw(i + 2, 2, "%s", POULE[i]);
  }

  printw("\n");
  printw("\n");
  printw("\n");
  printw("\n");


  mvprintw(25, 110, "You died! Your score was: %d\n", best_score);
  mvprintw(26, 110, "Press 'x' to exit\n");

  refresh();
  flushinp(); // Vide le tampon d'entrée

  // Attendre que l'utilisateur appuie sur 'x' pour continuer
  while (getch() != 'x');
  exit_game = 1; // Indique que le programme doit se terminer
}

void print_start_menu(void) {
    clear();


    char* LOGO [] ={
      "                                                                                                                        ",
      "     @@@@@@@@@@@%,                                                                                                      ",
      "   ,@@@@@@@@@@@@@@@@@@@@@@%.                                                                                            ",
      "  @@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@/                                                                                   ",
      " @@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@.,&/                                                                          ",
      " @%         /@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@&.                                                               ",
      " @%      @%*      @@@,#@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@ &@(.                                                     ",
      " @%      @@@@@@@@@@@@,         .%@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@(                                             ",
      " @%      @@@@@@@@@@@@,     .@@/    .%@@@@@&@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@&,                                  ",
      " @%      @@@@@@@@@@@@,      ,#@      @@@          ./@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@#,                        ",
      " @@@@,          (@@@@,             (@@@@      %@@#     /@@@@*#@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@#               ",
      "   /&@@@@@@@@@%,  @@@,     .@@@     .@@@      #@@#     .@@@           ,%@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@&/     ",
      "            ./@@@@@@@@@@#. .@@@      @@@      #@@#     .@@@@*      .%@@@@@@@@#            (@@@@@@@@@@@@@@@@@@@@@@@@@@@@@",
      "                    @,.%@@@@@@@@@@*  @@@,     #@@#     .@@@@*      .%@@@@@@@@#            (@@@@@@@@@@@@@@@@@@@@@@@@@@@@@",
      "                    @,          ,%@@@@@@@@@&*          .@@@@@@@@@@(.     @@@@#      @@@@%,   @@@.  ,#@@@@@@@@@@@@@@@@@@@",
      "                    @,     .@@@      @@@@&*@@@@@@@@@@&@@@@@      %@@.     /@@@@        (@@@@@@@@.     .@@@   .&@@@@@@@@@",
      "                    @,       ,%      @@@            (@@@@@@@@@@(.         /@@@@@@@@@@%,    .&@@@.     .@@@      @@@@@@@@",
      "                    @,     .(      (@@@@      %@@#     .@@@@*.#@@@@@@@@@&@@@@#     ./@@      @@@@@              @@@@@@@@",
      "                    @,       .@@@      @@@      %@@#     .@@@            *&@@@@@@@@@&,         @@@@@@@@         (,@@@@@@",
      "                    @@@@@(..@@@      @@@      %@@#     .@@@      @@@.     /@@#   /&@@@@@@@@@@@@@@@@@@      &@@@@@@@@@    ",
      "                        %@@@@@@@@@@* @@@&     *@@#     .@@@               /@@#             #@@@@@@@@@@(    &@@@@@.      ",
      "                                *%@@@@@@@@@%,         .@@@      @@/      /@@#      @@@      @@@@@@@@%@@@@@@@@@@        ",
      "                                          /@@@@@@@@@@@@@@@      @@@.     /@@#      @@@      @@@@@@@@         .         ",
      "                                                    #@@@@@@@@@@/@@@.     /@@#      @@@      @@@@@@@@                   ",
      "                                                              ,%@@@@@@@@@&%@@#      ./@      @@@@@@@.                   ",
      "                                                                        ,@@@@@@@@@@&.        @@@@@@                     ",
      "                                                                                  (&@@@@@@@@@@@@@#                        ",
      "                                                                                           .(@@                          ",
    };

  for (int i = 0; i < 28; i++) {
    mvprintw(i + 2, 2, "%s", LOGO[i]);
  }


    mvprintw(35, 10, "Bienvenue dans le jeu !");
    mvprintw(37, 10, "Appuyez sur ESPACE pour commencer.");
    mvprintw(39, 10, "Appuyez sur 'x' pour quitter.");
    refresh();

    flushinp(); // Vide le tampon d'entrée  
    int ch;
    while ((ch = getch()) != ' ') {
        // Attente que l'utilisateur appuie sur espace
    }
    start_game = 1; // Indique que le jeu a commencé
}

void print_pause_menu(void){
    clear();

    char* WAITING_POULE[]={

    "@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@",
    "@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@",
    "@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@",
    "@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@",
    "@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@&&&&%(/(%&&&&@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@",
    "@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@&&&%#(//////((#%&&@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@",
    "@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@&&&(/////////(((((((&&,#&&&&@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@",
    "@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@&&%(*&&***(#%%#(((((((((&&    .*(%&&@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@",
    "@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@&&#     &&****/#(((((((((#&&#          ,#&&&@@@@@@@@@@@@@@@@@@@@@@@@",
    "@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@&&.         %&(****#((##%%&#/,           .**..&&@@@@@@@@@@@@@@@@@@@@",
    "@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@&&            ./&&&&&&#,             *%*......&&@@@@@@@@@@@@@@@@@@@@",
    "@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@&&                             .* ............&&@@@@@@@@@@@@@@@@@@@@",
    "@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@&&                         *%*................&&@@@@@@@@@@@@@@@@@@@@",
    "@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@&&                    .//,....................&&@@@@@@@@@@@@@@@@@@@@",
    "@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@&&    ,#&&#,          ,*......................&&@@@@@@@@@@@@@@@@@@@@",
    "@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@&&#&%#(////(#%%/      ,*.....#&&&.............&&@@@@@@@@@@@@@@@@@@@@",
    "@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@&&/////////#%#(/&&      ,*.....&&#,.............&&@@@@@@@@@@@@@@@@@@@@",
    "@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@&&,,*/#%#(//////&&      ,*......................&&&&&@@@@@@@@@@@@@@@@@",
    "@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@&&,,,,/#////////&&      ,*......................&&   *%&&&@@@@@@@@@@@@",
    "@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@&&*****/(////(&&      ,*......................&&#&&#/,.&&@@@@@@@@@@@",
    "@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@&&   .,//,            ,*....................*(#&((%%(*,&&@@@@@@@@@@",
    "@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@&&                    ,*...............,(&&#,        .(&&&@@@@@@@@@",
    "@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@&&                    ,*.........,*(%%(*.          ,**..&&@@@@@@@@@",
    "@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@&&                    ,*.....*#&&(.           ./........&&@@@@@@@@@",
    "@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@&&                    ,*....&&           ,***,..........&&@@@@@@@@@",
    "@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@&&                    ,*....&&       *%*................&&@@@@@@@@@",
    "@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@&&                    ,*....&&      ,*..................&&@@@@@@@@@",
    "@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@&&                    ,*....&&      ,*...............,/&&&@@@@@@@@@",
    "@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@&&&#(,                ,*....&&      ,*..........*(#&&&@@@@@@@@@@@@@",
    "@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@&&&&&/.           ,*....&&.     ,*.....,/&&&&&@@@@@@@@@@@@@@@@@",
    "@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@&&&&&&&&&&&&&&&&&&&&&&&&&&&&&@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@",
    "@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@",
    "@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@",
    "@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@"


    };

  for (int i = 0; i < 34; i++) {
    mvprintw(i + 2, 2, "%s", WAITING_POULE[i]);
  }


    mvprintw(40, 10, "Jeu en pause. Appuyez sur 'ESPACE' pour reprendre.");
    mvprintw(42, 10, "Appuyez sur 'x' pour quitter.");
    refresh();

    paused = 0; // Reprendre le jeu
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

    //Si c'est un arbre (|), un rocher (o), une voiture (v), un train (t) ou de l'eau (~) on ne peut pas se déplacer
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


  int sdl = 0;

  if (!sdl) {
  
  

    int mac = 0;                     // Variable pour savoir si on est sur un mac

    int clock = 0;                   // Variable pour savoir si on utilise la clock
    int x = SIZE / 2, y = SIZE / 2;   // Position initiale du joueur
    int ch;                           // Variable pour les entrées
    int current_score = 0;            // Variable pour le score
    int best_score = 0;               // Variable pour le meilleur score
    int i = 0;                        // Compteur pour l'auto scrolling
    int difficulty = 0;               // Variable pour la difficulté
    int background_speed = 4;          // nombres de clocks avant d'updater l'arrière plan
      


    setlocale(LC_ALL, "en_US.UTF-8");
    srand(time(NULL));
    char game_state[10][11];
    char p_matrix[10][10];



    initscr();             // met en plein écran
    start_color();         // active les couleurs
    raw();                 // récupère les caractères spéciaux
    noecho();              // cache ce qui se passe dans le terminal
    curs_set(0);           // chache la souris
    keypad(stdscr, TRUE);  // autorise les touches spéciales
    nodelay(stdscr, TRUE); // getch ne bloque pas le programme
    use_default_colors();  // utilise les couleurs par défaut
    setenv("NCURSES_NO_UTF8_ACS", "1", 1);

    while (!start_game){
      print_start_menu();
    }

    clear();
    generate_start_board(10, 11, game_state, difficulty);
    create_print_game_state(10, 11, game_state, p_matrix);
    p_matrix[x][y] = 'X';
    print_game(10, 10, p_matrix, current_score, best_score, mac);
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
            move_window(10, 11, game_state,&x, difficulty);
          } else {
            i++;
          }
          player_on_trunk(10, 11, game_state, p_matrix, &x, &y,current_score,best_score,mac);
          update_game_state(10, 11, game_state);
          create_print_game_state(10, 11, game_state, p_matrix);
        }
        if (x < 3) {
          move_window(10, 11, game_state,&x, difficulty);
          create_print_game_state(10, 11, game_state, p_matrix);
        }



        // collisions + calcul score
        if (valid_move(x, y, 10, 10, p_matrix) == 0) { // pas valide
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
        else if (valid_move(x, y, 10, 10, p_matrix) == 1) { // mortel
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
        if (x == 10 && i == 0) { // l'écran à rattrapé le joueur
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
          create_print_game_state(10, 11, game_state, p_matrix);
          p_matrix[x][y] = 'X';
          print_game(10, 10, p_matrix, current_score, best_score, mac);
          refresh();
        }


        // Gestion du temps
        clock++;
        last_update = current_time;
      }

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
        print_game(10, 10, p_matrix, current_score, best_score, mac);
        refresh();
        continue; // Revenir au début de la boucle principale
      }
    }
    endwin();
  } 
  
  else {
    // Code pour SDL ici
  }

  return 0;
}
