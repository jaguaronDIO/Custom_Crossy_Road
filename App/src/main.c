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


void move_window(int xlength, int ylength, char game_state[xlength][ylength],int *x) {
  // fait avancer la fenêtre
  for (int i = 8; i >= 0; i = i - 1) {
    copy_array(11, game_state[i], game_state[i + 1]);
  }
  (*x)++;
  generate_new_line(game_state[1], game_state[0]);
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

void rewrite(int xlength, int ylength, char game_state[xlength][ylength], char p_matrix[xlength][xlength], int *x, int *y, int current_score, int best_score, int mac) {
    // s'occupe de mettre à jour et afficher le jeu
    clear();




    // Met à jour la position du joueur s'il est sur une bûche
    if (IS_RIVER(game_state[*x]) && CURRENT_SPEED(RIVER_SPEED(game_state[*x])) == SPEED(RIVER_SPEED(game_state[*x]))) {
        if (RIVER_DIRECTION(game_state[*x]) == 'g' ) { // Si la direction est gauche
            if (*y > 0) {
                (*y)--;
            } else {
                print_death_screen(best_score);
                game_over = 1; // Indique que le jeu doit se terminer
            }
        } else if (RIVER_DIRECTION(game_state[*x]) == 'd') { // Si la direction est droite
            if (*y < xlength - 1) {
                (*y)++;
            } else {
                print_death_screen(best_score);
                game_over = 1; // Indique que le jeu doit se terminer
            }
        }
      }

    update_game_state(xlength, ylength, game_state);
    create_print_game_state(xlength, ylength, game_state, p_matrix);






    // Collisions mortelles

    if (p_matrix[*x][*y] == 'v' || p_matrix[*x][*y] == 't' || p_matrix[*x][*y] == '~') {
        print_death_screen(best_score);
        game_over = 1; // Indique que le jeu doit se terminer
    }



    else {
        p_matrix[*x][*y] = 'X';
        print_game(xlength, xlength, p_matrix, current_score, best_score, mac);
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

    int x = SIZE / 2, y = SIZE / 2;   // Position initiale du joueur
    int ch;                           // Variable pour les entrées
    int current_score = 0;            // Variable pour le score
    int best_score = 0;               // Variable pour le meilleur score
    int i = 0;                        // Compteur pour l'auto scrolling
      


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


    refresh();
    generate_start_board(10, 11, game_state);
    create_print_game_state(10, 11, game_state, p_matrix);
    p_matrix[x][y] = 'X';
    print_game(10, 10, p_matrix, current_score, best_score, mac);
    struct timeval last_update, current_time;
    gettimeofday(&last_update, NULL);
    long time_diff = 0;



    while (!start_game){
      print_start_menu();
    }

    while (!exit_game) {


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



      gettimeofday(&current_time, NULL);

      // calcule le temps passé depuis la dernière update en microsecondes
      time_diff = (current_time.tv_sec - last_update.tv_sec) *
                          1000000 + // tv_sec est en secondes d'où le *1000000
                      (current_time.tv_usec -
                        last_update.tv_usec); // u_sec est en microsecondes donc
                                              // là rien besoin de changer

      ch = getch();
      switch (ch) { // récupère le caractère préssé

      // PAUSE 
      case ' ': 
        paused = 1; // Mettre le jeu en pause
        break;



      // Gauche
      case 'q':
          if (y > 0){
            if (valid_move(x, y-1, 10, 10, p_matrix)==10) {
              y--;
            }
            else if (valid_move(x, y-1, 10, 10, p_matrix) == 1) {
              print_death_screen(best_score);
              endwin();
              return 0;
            }
          }
        clear();
        create_print_game_state(10, 11, game_state, p_matrix);
        p_matrix[x][y] = 'X';
        print_game(10, 10, p_matrix, current_score, best_score, mac);
        break;

      // Droite
      case 'd':
          if (y < SIZE - 1){
            if (valid_move(x, y+1, 10, 10, p_matrix)==10) {
            y++;
            }
            else if (valid_move(x, y+1, 10, 10, p_matrix) == 1) {
              print_death_screen(best_score);
              endwin();
              return 0;
            }
          }
        clear();
        create_print_game_state(10, 11, game_state, p_matrix);
        p_matrix[x][y] = 'X';
        print_game(10, 10, p_matrix, current_score, best_score, mac);
        break;


      //Haut
      case 'z':
          if (x > 0){
            if (valid_move(x-1, y, 10, 10, p_matrix)==10) {
            x--;
            current_score++;

            if (x<3){
              move_window(10, 11, game_state,&x);

            }
            if (current_score > best_score) {
              best_score = current_score;
            }
            }
            else if (valid_move(x-1, y, 10, 10, p_matrix) == 1) {
              print_death_screen(best_score);
              endwin();
              return 0;
            }
          }
        clear();
        create_print_game_state(10, 11, game_state, p_matrix);
        p_matrix[x][y] = 'X';
        print_game(10, 10, p_matrix, current_score, best_score, mac);
        break;


      //Bas
      case 's':
          if (x < SIZE - 1){
            if (valid_move(x+1, y, 10, 10, p_matrix)==10) {
              x++;
              current_score--;
            }
            else if (valid_move(x+1, y, 10, 10, p_matrix) == 1) {
              print_death_screen(best_score);
              endwin();
              return 0;

            }
          }
          clear();
          create_print_game_state(10, 11, game_state, p_matrix);
          p_matrix[x][y] = 'X';
          print_game(10, 10, p_matrix,current_score, best_score,mac);
          break;


      case 'x':
        endwin();
        return 0;
      }


      // Si le joueur est mort
      if (game_over) {
        if(exit_game){
          break;
        }
      }


      // Actualise le jeu + auto scrolling
      if (time_diff > 50000) {
        last_update = current_time;
        if (i == 60) {
          i = 0;
          if (x == 9) {
            print_death_screen(best_score);
            if(exit_game){
              break;
            }
          } 
          move_window(10, 11, game_state,&x);
        } else {
          i++;
        }
        
        rewrite(10, 11, game_state, p_matrix, &x, &y,current_score,best_score,mac);
      }
    }
    endwin();
  } 
  
  
  
  
  else {
    // Code pour SDL ici
  }
  return 0;
}
