#include "array.h"
// fonctions pour manipuler des tableaux/matrices.

void print_arrayw(int length, char array[length]) {
  // affiche un tableau de caractères
  for (int i = 0; i < length; i++) {
    printw("%c ", array[i]);
  }
  printw("\n");
}

void print_matrixw(int xlength, int ylength, char matrix[xlength][ylength], int current_score, int best_score) {  // est utilisé lorsque les émojis ne sont pas disponibles
  // affiche une matrice de caractères
  for (int i = 0; i < xlength; i++) {
    print_arrayw(ylength, matrix[i]);
  }

    mvprintw(0, 100, "Commandes du jeu :");
    mvprintw(1, 100, "z : aller en haut");
    mvprintw(2, 100, "s : aller en bas");
    mvprintw(3, 100, "q : aller à gauche");
    mvprintw(4, 100, "d : aller à droite");
    mvprintw(5, 100, "x : quitter");

    mvprintw(0, 50, "Correspondance type de sol:");
    mvprintw(1, 50, "# : herbe");
    mvprintw(2, 50, "| : arbre");
    mvprintw(3, 50, "o : rocher");
    mvprintw(4, 50, "- : route");
    mvprintw(5, 50, "v : voiture");
    mvprintw(6, 50, "= : voie ferrée");
    mvprintw(7, 50, "t : train");
    mvprintw(8, 50, "~ : eau");
    mvprintw(9, 50, "b : bûche");
    mvprintw(10, 50, "u : nunuphar");
    mvprintw(11, 50, "X : joueur");

    
    if (current_score > best_score){
        mvprintw(10, 100, "Score: %d", current_score);
    }else{
        mvprintw(10, 100, "Meilleur Score: %d", best_score);
    }
}

void print_game(int xlength, int ylength, char print_matrix[xlength][ylength], int current_score, int best_score, int player_skin, int coin_collected) {
    int screen_width = COLS;
    int screen_height = LINES;

    int game_width = 2 * ylength;
    int game_height = xlength;

    int start_x = (screen_width - game_width) / 2;
    int start_y = (screen_height - game_height) / 2;

    int legend_x = start_x - 35;                //espacement légende
    int right_x = start_x + game_width + 15;    //espacement commandes
    for (int i = 0; i < xlength; i++) {
        for (int j = 0; j < ylength; j++) {
            int draw_x = start_y + i;
            int draw_y = start_x + 2*j;

            switch (print_matrix[i][j]) {
                
                case 'X': 
                    if (player_skin==0){mvprintw(draw_x, draw_y, "%ls", L"🐔"); break;}
                    if (player_skin==1){mvprintw(draw_x, draw_y, "%ls", L"🦑"); break;}
                    if (player_skin==2){mvprintw(draw_x, draw_y, "%ls", L"🦐"); break;}
                    if (player_skin==3){mvprintw(draw_x, draw_y, "%ls", L"🦎"); break;}
                    if (player_skin==4){mvprintw(draw_x, draw_y, "%ls", L"🐠"); break;}
                case 'C': mvprintw(draw_x, draw_y, "%ls", L"🪙"); break;
                case 'o': mvprintw(draw_x, draw_y, "%ls", L"🗿"); break;
                case '|': mvprintw(draw_x, draw_y, "%ls", L"🌳"); break;
                case '#': mvprintw(draw_x, draw_y, "%ls", L"🌱"); break;
                case '~': mvprintw(draw_x, draw_y, "%ls", L"🟦"); break;
                case 'u': mvprintw(draw_x, draw_y, "%ls", L"🌸"); break;
                case 'v': mvprintw(draw_x, draw_y, "%ls", L"🚘"); break;
                case 't': mvprintw(draw_x, draw_y, "%ls", L"🚃"); break;
                case 'b': mvprintw(draw_x, draw_y, "%ls", L"🟫"); break;
                case '-': mvprintw(draw_x, draw_y, "%ls", L"⬛"); break;
                case '=': mvprintw(draw_x, draw_y, "%ls", L"🔲"); break;
                case 'a': mvprintw(draw_x, draw_y, "%ls", L"⛔"); break;
                default: mvprintw(draw_x, draw_y, "  ");
            }
        }
    }

    // Légende à gauche
    mvprintw(start_y + 0, legend_x, "Correspondance type de sol:");
    mvprintw(start_y + 1, legend_x, "🌱 : herbe");
    mvprintw(start_y + 2, legend_x, "🌳 : arbre");
    mvprintw(start_y + 3, legend_x, "🗿 : rocher");
    mvprintw(start_y + 4, legend_x, "⬛ : route");
    mvprintw(start_y + 5, legend_x, "🚘 : voiture");
    mvprintw(start_y + 6, legend_x, "🔲 : voie ferrée");
    mvprintw(start_y + 7, legend_x, "🚃 : train");
    mvprintw(start_y + 8, legend_x, "🟦 : eau");
    mvprintw(start_y + 9, legend_x, "🟫 : bûche");
    mvprintw(start_y +10, legend_x, "🌸 : nénuphar");
    mvprintw(start_y +11, legend_x, "⛔ : attention au train !");
    mvprintw(start_y +12, legend_x, "🐔 : joueur");
    mvprintw(start_y +13, legend_x, "🪙 : pièce");

    // Commandes à droite
    mvprintw(start_y + 0, right_x, "Commandes du jeu :");
    mvprintw(start_y + 1, right_x, "z : aller en haut");
    mvprintw(start_y + 2, right_x, "s : aller en bas");
    mvprintw(start_y + 3, right_x, "q : aller à gauche");
    mvprintw(start_y + 4, right_x, "d : aller à droite");
    mvprintw(start_y + 5, right_x, "ESPACE : mettre en pause ou retourner au menu");
    mvprintw(start_y + 6, right_x, "x : quitter");


    if (current_score > best_score) {
        mvprintw(start_y + 10, right_x, "Score: %d", current_score);
        mvprintw(start_y + 11, right_x, "🪙 Total de pièces 🪙 : %d", coin_collected);
    } else {
        mvprintw(start_y + 10, right_x, "Meilleur Score: %d", best_score);
        mvprintw(start_y + 11, right_x, "🪙 Total de pièces 🪙 : %d", coin_collected);
    }

    refresh();
}

void print_array(int length, char array[length]) {
  // affiche un tableau de caractères
  for (int i = 0; i < length; i++) {
    printf("%c ", array[i]);
  }
  printf("\n");
}

void print_matrix(int xlength, int ylength, char matrix[xlength][ylength]) {
  // affiche une matrice de caractères
  for (int i = 0; i < xlength; i++) {
    print_array(ylength, matrix[i]);
  }
}

void log_p_matrix(int xlength, int ylength, char matrix[xlength][ylength], FILE *file) {
  // affiche une matrice de caractères
  for (int i = 0; i < xlength; i++) {
    for (int j = 0; j < ylength; j++) {
      switch (matrix[i][j]) {
        case 'X':
          fprintf(file, "%ls", L"🐔");
          break;
        case 'o':
          fprintf(file, "%ls", L"🗿");
          break;
        case '|':
          fprintf(file, "%ls", L"🌳");
          break;
        case '#':
          fprintf(file, "%ls", L"🌱");
          break;
        case '~':
          fprintf(file, "%ls", L"🟦");
          break;
        case 'u':
          fprintf(file, "%ls", L"🌸");
          break;
        case 'v':
          fprintf(file, "%ls", L"🚘");
          break;
        case 't':
          fprintf(file, "%ls", L"🚃");
          break;
        case 'b':
          fprintf(file, "%ls", L"🟫");
          break;
        case '-':
          fprintf(file, "%ls", L"⬛");
          break;
        case '=':
          fprintf(file, "%ls", L"🔲");
          break;
        case 'a':
          fprintf(file, "%ls", L"⛔");
          break;
        default:
        fprintf(file, "  ");
        }
      
    }
    fprintf(file, "\n");
  }
  fprintf(file, "\n");
}

void print_array_digits(int length, char array[length]) {
  // affiche un tableau de nombres
  for (int i = 0; i < length; i++) {
    printf("%d ", array[i]);
  }
  printf("\n");
}

void set_zero_array(int length, int array[length]) {
  // met tous les éléments d'un tableau à 0
  for (int i = 0; i < length; i++) {
    array[i] = 0;
  }
}

void set_zero_3d_matrix(int xlength, int ylength, int zlength, int matrix[xlength][ylength][zlength]) {
  // met tous les éléments d'une matrice 3d à 0
  for (int i = 0; i < xlength; i++) {
    for (int j = 0; j < ylength; j++) {
      set_zero_array(zlength, matrix[i][j]);
    }
  }
}

void copy_array(int length, char array1[length], char array2[length]) {
  // copie l'array1 dans l'array2
  for (int i = 0; i < length; i++) {
    array2[i] = array1[i];
  }
}

void copy_matrix(int xlength, int ylength, char matrix1[xlength][ylength], char matrix2[xlength][ylength]) {
  // copie la matrice1 dans la matrice2
  for (int i = 0; i < xlength; i++) {
    copy_array(ylength, matrix1[i], matrix2[i]);
  }
}

int is_equal(char array1[], char array2[], int length) {
  // compare deux tableaux de caractères
  for (int i = 0; i < length; i++) {
    if (array1[i] != array2[i]) {
      return 0;
    }
  }
  return 1;
}



// ----------------


// Active l'écran alternatif (plein écran terminal)
void enable_alternate_screen(void) {
  // Active l'écran alternatif et place le curseur en haut à gauche
  if (isatty(STDOUT_FILENO)) {
      printf("\033[?1049h\033[H");
      fflush(stdout);
  }
}

// Désactive l'écran alternatif
void disable_alternate_screen(void) {
  if (isatty(STDOUT_FILENO)) {
      printf("\033[?1049l");
      fflush(stdout);
  }
}

// Vérifie si une commande existe dans le PATH
int command_exists(const char *cmd) {
  char buffer[256];
  snprintf(buffer, sizeof(buffer), "command -v '%s' >/dev/null 2>&1", cmd);
  return system(buffer) == 0;
}

// Récupère la taille du terminal (lignes, colonnes)
void get_terminal_size(int *rows, int *cols) {
  struct winsize w;
  if (ioctl(STDOUT_FILENO, TIOCGWINSZ, &w) == 0 && w.ws_row > 0 && w.ws_col > 0) {
      *rows = w.ws_row;
      *cols = w.ws_col;
  } else {
      *rows = 24;
      *cols = 80;
  }
}

// Détecte si le terminal est probablement en plein écran
int is_probably_fullscreen(void) {
  int rows, cols;
  get_terminal_size(&rows, &cols);
  // Seuils à ajuster selon les besoins
  return (cols >= 200 || rows >= 55);
}

void try_fullscreen(void) {
  if (is_probably_fullscreen()) {
      printf("[Info] Terminal en plein écran.\n");
      return;
  }
#if defined(__APPLE__)
  // AppleScript pour Terminal macOS
  system("osascript -e 'tell application \"Terminal\" to activate' "
         "-e 'tell application \"System Events\" to keystroke \"f\" using {command down, control down}'");
#elif defined(__linux__)
  if (command_exists("xdotool")) {
      system("xdotool key F11");
  } else {
      printf("[Info] xdotool non disponible. Plein écran automatique ignoré.\n");
  }
#else
  printf("[Info] Plein écran automatique non supporté sur cette plateforme.\n");
#endif
}

void exit_fullscreen(void) {
  #if defined(__APPLE__)
      // AppleScript pour quitter le plein écran sur Terminal macOS
      system("osascript -e 'tell application \"Terminal\" to activate' "
             "-e 'tell application \"System Events\" to keystroke \"f\" using {command down, control down}'");
  #elif defined(__linux__)
      if (command_exists("xdotool")) {
          system("xdotool key F11");
      } else {
          printf("[Info] xdotool non disponible. Sortie plein écran automatique ignorée.\n");
      }
  #else
      printf("[Info] Sortie plein écran automatique non supportée sur cette plateforme.\n");
  #endif
  }

void leave_game(void){
  // Quitte le mode terminal et le plein écran

  endwin();
  exit_fullscreen();
  

  printf("Merci d'avoir joué !\n");
}





