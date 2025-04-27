#include "main.h"
#include "menu.h"

int x = 0, y = 0;   // Position du joueur (variables globales)






#include <stdio.h>
#include <stdlib.h>
#include <unistd.h> // pour sleep()
#include "string.h"

// Fonction pour passer en "plein écran" (mode alternatif)
void enable_alternate_screen() {
    printf("\033[?1049h\033[H"); // Écran alternatif + curseur en haut
    fflush(stdout);
}

// Fonction pour quitter le mode alternatif
void disable_alternate_screen() {
    printf("\033[?1049l");
    fflush(stdout);
}

// Fonction pour vérifier si une commande existe sur le système
int command_exists(const char *cmd) {
    char buffer[256];
    snprintf(buffer, sizeof(buffer), "command -v %s >/dev/null 2>&1", cmd);
    return system(buffer) == 0;
}

// Tentative d'envoi d'un raccourci clavier Alt+Entrée
void try_fullscreen() {
#ifdef __APPLE__
    // Sous Mac, utiliser AppleScript
    system("osascript -e 'tell application \"Terminal\" to activate' -e 'tell application \"System Events\" to keystroke \"f\" using {command down, control down}'");
#elif __linux__
    // Sous Linux, vérifier si xdotool existe avant
    if (command_exists("xdotool")) {
        system("xdotool key Alt+Return");
    } else {
        printf("xdotool n'est pas installé. Plein écran non forcé.\n");
    }
#endif
}















int main(int argc, char *argv[]) {
  struct Game game = {  // Initialisation de la structure (version SDL)
      .window = NULL,
      .renderer = NULL,

      // graphiques principaux
      .tileset = NULL,
      .black = NULL,

      // pour les sprites
      .rock = NULL,
      .rock_rect = {0, 0, ROCK_WIDTH, ROCK_HEIGHT},
      .nunu = NULL,
      .nunu_rect = {0, 0, NUNU_WIDTH, NUNU_HEIGHT},
      .tree = NULL,
      .tree_rect = {0, 0, TREE_WIDTH, TREE_HEIGHT},
      .spruce = NULL,
      .spruce_rect = {0, 0, SPRUCE_WIDTH, SPRUCE_HEIGHT},


      // pour le texte crossy road
      .title_font = NULL,
      .subtitle_font = NULL,
      .title_color = {255, 255, 255, 255},  // couleur blanche opaque par défaut
      .title_rect = {100, 10, 0, 0},  // rectangle pour le texte x, y, largeur, hauteur
      .title_image = NULL,
      .subtitle_color = {255, 255, 255, 255},
      .subtitle_rect = {100, 50, 0, 0},
      .subtitle_image = NULL,

      .pause_rect = {100, 50, 0, 0},
      .pause_text_image = NULL,
      .death_rect = {100, 50, 0, 0},
      .death_text_image = NULL,

      // pour le personnage
      .sprite_image = NULL,
      .sprite_rect = {0, 0, 0, 0},

      // autres
      .keystate = SDL_GetKeyboardState(NULL),
      .outer_rect = { 0, 0, SCREEN_WIDTH, SCREEN_HEIGHT },  // rectangle pour le contour de la fenêtre
      .boudary_window_game_rect = { 0, 0, SCREEN_WIDTH, SCREEN_HEIGHT },  // rectangle pour le contour de la fenêtre de jeu
    };
  
  srand((unsigned)time(NULL));  // initialisation de la graine pour les fonctions aléatoires (sinon donne toujours la même chose)




  // Passer en écran alternatif
  enable_alternate_screen();

  // Essayer d'aller en plein écran
  try_fullscreen();




  // Choix du mode
  int mode_sdl = 0;  // Variable pour savoir si on utilise la version graphique ou la version terminal
  printf("Voulez-vous utiliser le mode SDL (graphique) ? (1 pour Oui, 0 pour Non) [0 par défaut] : ");
  if (scanf("%d", &mode_sdl) != 1 && (mode_sdl != 0)) {
    mode_sdl = 0;  // Définit 0 par défaut si l'entrée est invalide
  }
  // ----------------------------------------------------------------------
  // Initialisation commune aux 2 modes :
  char game_state[MATRIX_HEIGHT_ACCESS][GS_WIDTH];
  int difficulty = 0;
  int current_score = 0;            // Variable pour le score
  int best_score = 0;               // Variable pour le meilleur score
  generate_start_board(MATRIX_HEIGHT_ACCESS, GS_WIDTH, game_state, difficulty);

  // ----------------------------------------------------------------------
  if (!mode_sdl) {
    int mac = 0;                     // Variable pour savoir si on est sur un mac (pour les problèmes de librairie et émojis)

    int ch;                           // Variable pour les caractères entrés dans le terminal
    int i = 0;                        // Compteur pour l'auto scrolling
    int clock = 0;                   // Variable pour calculer quand refresh
    int background_speed = 4;          // nombres de clocks avant d'updater l'arrière plan
    
    char p_matrix[MATRIX_HEIGHT_ACCESS][MATRIX_WIDTH_ACCESS];
    x = MATRIX_HEIGHT_ACCESS / 2;
    y = MATRIX_WIDTH_ACCESS / 2;

    // Paramétrage de ncurses
    setlocale(LC_ALL, "en_US.UTF-8");
    initscr();             // met en plein écran
    start_color();         // active les couleurs
    raw();                 // récupère les caractères spéciaux
    noecho();              // cache ce qui se passe dans le terminal
    curs_set(0);           // cache la souris
    keypad(stdscr, TRUE);  // autorise les touches spéciales
    nodelay(stdscr, TRUE); // getch ne bloque pas le programme
    use_default_colors();  // utilise les couleurs par défaut
    setenv("NCURSES_NO_UTF8_ACS", "1", 1);

while (!start_game) {
    print_start_menu(); 
    int ch;
    while ((ch = getch()) != ' ') {
        // Attente que l'utilisateur appuie sur espace
        if (ch == 'x') {
            exit_game = 1; // Indique que l'utilisateur veut quitter
            endwin();      // Ferme proprement ncurses
            exit(0);
        }
    }
    if (exit_game) {
        break; // Quitte la boucle principale si exit_game est activé
    }
    start_game = 1; // Indique que le jeu a commencé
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
            move_window(MATRIX_HEIGHT_ACCESS, GS_WIDTH, game_state, difficulty);
          } else {
            i++;
          }
          player_on_trunk(MATRIX_HEIGHT_ACCESS, GS_WIDTH, game_state, p_matrix);
          update_game_state(MATRIX_HEIGHT_ACCESS, GS_WIDTH, game_state);
          create_print_game_state(MATRIX_HEIGHT_ACCESS, GS_WIDTH, game_state, p_matrix);
        }
        if (x < 3) {  // Si le joueur est en haut de l'écran afin qu'il puisse toujours avancer sans être freiner par le défilement automatique
          move_window(MATRIX_HEIGHT_ACCESS, GS_WIDTH, game_state, difficulty);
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
    if (sdl_initialize(&game)) {
        game_cleanup(&game, EXIT_FAILURE);
    }
    if (load_media(&game)) {
        game_cleanup(&game, EXIT_FAILURE);
    }

    bool game_running = true;  // état du jeu
    bool init = true;  // pour le premier affichage
    bool pause = false;  // pour le texte de pause
    bool death = false;  // pour le texte de mort
    int clock_sprite = 0;  // pour deplacement des obstacles dynamiques
    int *tiles = conversion(game_state);  // conversion du game_state en matrice de nombres
    initialization(&game);  // initialisation des variables propres à la structure Game
    int xold = 0;  // pour regarder si le joueur a avancé pour augmenter le score

    while (true) {
        SDL_Event event;
        while(SDL_PollEvent(&event)) {
            switch (event.type)
            {
                case SDL_QUIT:  // action de fermer la fenêtre
                    game_cleanup(&game, EXIT_SUCCESS);
                
                case SDL_KEYDOWN:  // action de presser une touche
                    switch (event.key.keysym.scancode)
                    {
                        case SDL_SCANCODE_ESCAPE:
                            game_cleanup(&game, EXIT_SUCCESS);
                            break;
                        
                        case SDL_SCANCODE_SPACE:
                            if (game_running) {
                                pause = true;
                            } else {
                                if (death) {  // reprise du jeu au début
                                    initialization(&game);  // réinitialisation des variables
                                    death = false;
                                    generate_start_board(MATRIX_HEIGHT_ACCESS, GS_WIDTH, game_state, difficulty);
                                    tiles = conversion(game_state);
                                    current_score = 0;  // réinitialisation du score
                                    clock_sprite = 0;
                                    difficulty = 0;  // réinitialisation de la difficulté
                                    init = true;

                                }
                                game_running = true;
                                pause = false;
                                SDL_Delay(150);
                            }
                            break;
                        default:
                            break;
                    }
                    break;
                default:
                    break;
            }
        }
        // Vérifie si le jeu est en cours
        if (game_running) {
            clock_sprite += 1;  // incrémentation de l'horloge
            check_if_move(&game, game_state);  // vérifie si le personnage doit/peut bouger (input clavier)
            
            // Vérifie si le joueur a avancé pour augmenter le score
            if (x > xold) {
                current_score++;
                if (current_score > best_score) {
                    best_score = current_score;
                }
            }
            else if (x < xold) {
                current_score--;
            }
            xold = x;  // met à jour la position du joueur
            // gestion de la difficulté
            if (best_score > 200) {
              difficulty = 2;
            }
            else if (best_score > 100) {
              difficulty = 1;
            }
            // gestion de la vitesse de défilement si le joueur avance vite
            if (x < 3) {
              game.velocity = 5;
            }
            else if ( x < 5 ) {
              game.velocity = 3;
            }
            else {
              game.velocity = 2;
            }


            //player_on_trunk(MATRIX_HEIGHT_ACCESS, GS_WIDTH, game_state, p_matrix;
            //update_game_state(MATRIX_HEIGHT_ACCESS, GS_WIDTH, game_state);
            SDL_RenderClear(game.renderer);  // efface ce qui a été appliqué----       
            
            render_all(&game, tiles, game.y_offset, game.x_offset, game_state, clock_sprite);  // affiche les tuiles et les sprites
            
            SDL_SetRenderDrawColor(game.renderer, 20, 60, 150, 255);  // Couleur du contour de la fenêtre du jeu
            DrawRectEmpty(game.renderer, game.outer_rect, RECTANGLE_HEIGHT, RECTANGLE_WIDTH);

            sprites_update_collide(&game);  // met à jour la position des rectangles de collision des sprites
            // TEMPORAIRE -------------------------------------------------------/////!!!!!//§!!!!!!!!!!!!!!!!
            render_rect_sprites_debug(game.renderer, &game);
            // ---------- -------------------------------------------------------/////!!!!!//§!!!!!!!!!!!!!!!!
            
            SDL_RenderPresent(game.renderer);  // affiche ce qui a été appliqué ----

            SDL_Delay(16);

            if (check_collision(&game)) {  // vérifie si le sprite principal est en dehors de la fenêtre ou autre collision
                death = true;
            }

            // Incrémente le décalage vertical en fonction des pixels déjà parcourus vers le bas
            game.y_offset += game.velocity;
            game.counter_offset_y += game.velocity;
            if (ROTATION != 0.0) {  // décalage horizontal que si il y a une rotation
                while(game.counter_offset_y >= MAGIC_COOLDOWN) {
                    game.x_offset -= 1;  // décalage horizontal
                    game.counter_offset_y = game.counter_offset_y - MAGIC_COOLDOWN;
                }
            }
        
            if (game.y_offset >= TILE_MOD_HEIGHT) {  // on passe les lignes et on remonte le ground tile
                game.y_offset = 0;
                game.x_offset = 0;
                // Recrée le sol avec une nouvelle matrice
                move_window(MATRIX_HEIGHT_ACCESS, GS_WIDTH, game_state, difficulty);
                tiles = conversion(game_state);  // mise à jour de la matrice de tuiles
                // On réadapte la position des sprites
            }
            

            // -----------------------------------------------états du jeu-------------------------------------
            // Affichage du texte de pause
            if (pause) {
                game.pause_rect.x = SCREEN_WIDTH / 2 - game.pause_rect.w / 2;
                game.pause_rect.y = SCREEN_HEIGHT / 2 - game.pause_rect.h / 2;
                SDL_RenderCopy(game.renderer, game.pause_text_image, NULL, &game.pause_rect);
                SDL_RenderPresent(game.renderer);
                game_running = false;
                SDL_Delay(150);  // pour éviter les spams
            }

            // Affichage du texte de mort
            if (death) {
                game.death_rect.x = SCREEN_WIDTH / 2 - game.death_rect.w / 2;
                game.death_rect.y = SCREEN_HEIGHT / 2 - game.death_rect.h / 2;
                SDL_RenderCopy(game.renderer, game.death_text_image, NULL, &game.death_rect);
                SDL_RenderPresent(game.renderer);
                game_running = false;
            }

            if (init) {
                init = false;  // l'initialisation est faite, on l'arrête
                game_running = false;  // on arrête le jeu juste après le premier affichage

                game.title_rect.x = SCREEN_WIDTH / 2 - game.title_rect.w / 2;  // centrer le texte
                game.title_rect.y = SCREEN_HEIGHT / 2 - game.title_rect.h / 2;
                SDL_RenderCopy(game.renderer, game.title_image, NULL, &game.title_rect);  // affiche le texte. Rectangle source = NULL car on prend son contenu en entier. Rectangle destination : prendre l'adresse
                game.subtitle_rect.x = SCREEN_WIDTH / 2 - game.subtitle_rect.w / 2;
                game.subtitle_rect.y = SCREEN_HEIGHT / 2 - game.subtitle_rect.h / 2 + TITLE_SIZE;
                SDL_RenderCopy(game.renderer, game.subtitle_image, NULL, &game.subtitle_rect);
                SDL_RenderPresent(game.renderer);
            }
        }
      }
    }
  return 0;
}
