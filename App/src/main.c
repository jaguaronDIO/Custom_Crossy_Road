#include "dependencies.h"

int x = 0, y = 0;   // Position du joueur (variables globales)
int current_score = 0;  // Score actuel
int current_score_max = 0;  // Score maximum actuel
int best_score = 0;  // Meilleur score
bool mute = false;  // Variable pour savoir si le son est coupé ou non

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
      .spriteset = NULL,
      .lights = NULL,
      .lights_rect = {0, 0, LIGHT_WIDTH, LIGHT_HEIGHT},


      // pour le texte crossy road
      .title_font = NULL,
      .subtitle_font = NULL,
      .title_color = {255, 255, 255, 255},  // couleur blanche opaque par défaut
      .title_rect = {0, 0, 0, 0},
      .title_image = NULL,
      .subtitle_color = {255, 255, 255, 255},
      .subtitle_rect = {0, 0, 0, 0},
      .subtitle_image = NULL,

      .pause_rect = {0, 0, 0, 0},
      .pause_text_image = NULL,
      .death_rect = {0, 0, 0, 0},
      .death_text_image = NULL,

      // pour le personnage
      .sprite_image = NULL,
      .sprite_rect = {0, 0, 0, 0},

      // sons
      .bell_sound = NULL,
      .train_sound = NULL,
      .plouf_sound = NULL,
      .dead_sound = NULL,
      .menu_music = NULL,
      .game_music = NULL,
      .doom_music = NULL,

      // interface
      .mute_button_rect = {0, 0, 0, 0},
      .music_icon = NULL,
      .music_mute_icon = NULL,
      .paused_button_rect = {0, 0, 0, 0},
      .paused_icon = NULL,


      // autres
      .keystate = SDL_GetKeyboardState(NULL),
      .outer_rect = { 0, 0, SCREEN_WIDTH, SCREEN_HEIGHT },  // rectangle pour le contour de la fenêtre
      .boudary_window_game_rect = { 0, 0, SCREEN_WIDTH, SCREEN_HEIGHT },  // rectangle pour le contour de la fenêtre de jeu
    };
  
  set_random_seed((unsigned)time(NULL));  // initialisation de la graine pour les fonctions aléatoires (sinon donne toujours la même chose)




  // Passer en écran alternatif
  enable_alternate_screen();

  // Essayer d'aller en plein écran
  // try_fullscreen();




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
  generate_start_board(MATRIX_HEIGHT_ACCESS, GS_WIDTH, game_state, difficulty);

  // ----------------------------------------------------------------------
  if (!mode_sdl) {
    int ia = 0;
    printf("Voulez-vous qu'une ia joue à votre place? (1 pour Oui, 0 pour Non) [0 par défaut] : ");
    if (scanf("%d", &ia) != 1 && (ia != 0)) {
      ia = 0;  // Définit 0 par défaut si l'entrée est invalide
    }
    int mac = 0;                     // Variable pour savoir si on est sur un mac (pour les problèmes de librairie et émojis)
    int ch;
    int ai_ch;                           // Variable pour les caractères entrés dans le terminal
    int i = 0;                        // Compteur pour l'auto scrolling
    int clock = 0;                   // Variable pour calculer quand refresh
    int background_speed = 4;          // nombres de clocks avant d'updater l'arrière plan
    
    char p_matrix[MATRIX_HEIGHT_ACCESS][MATRIX_WIDTH_ACCESS];
    x = MATRIX_HEIGHT_ACCESS / 2;
    y = MATRIX_WIDTH_ACCESS / 2;

    // Paramétrage de ncurses
    setlocale(LC_ALL, "en_US.UTF-8");
    initscr();             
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
    FILE *file = fopen("log.txt", "w");
    fclose(file);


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
        if (ia) {
          if (clock % AI_SPEED == 0) {
            ch = minimax(game_state, &x, &y, MAX_DEPTH, clock, background_speed, current_score, best_score, p_matrix, i, difficulty);
          }
          else {
            ch = 'o'; // caractère pas utilisé pour quoi que ce soit
          }
          ai_ch = getch();
          switch (ai_ch) {
            case ' ': 
              paused = 1; // Mettre le jeu en pause
              break;
            case 'x': // quitter le jeu
              endwin();
              return 0;
          }
        }
        else {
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
        }
        
        // pour ne pas pouvoir traverser de voiture
        if ((ch == 'd' || ch == 'q')&&(valid_move(x, y, MATRIX_HEIGHT_ACCESS, MATRIX_WIDTH_ACCESS, p_matrix) == 1)){ // on va à droite ou à gauche et il y a une voiture/eau
          game_over = 1;
        } 
        FILE *file = fopen("log.txt", "a");
        // met à jour l'arrière plan (tour de l'arrière plan)
        if (clock % background_speed == 0) {
          if (i == 60) {
            i = 0;
            move_window(MATRIX_HEIGHT_ACCESS, GS_WIDTH, game_state, difficulty);
          } else {
            i++;
          }
          player_on_trunk(MATRIX_HEIGHT_ACCESS, GS_WIDTH, game_state);
          update_game_state(MATRIX_HEIGHT_ACCESS, GS_WIDTH, game_state);
          create_print_game_state(MATRIX_HEIGHT_ACCESS, GS_WIDTH, game_state, p_matrix);
          fprintf(file, "cock : %d\n", clock);
          fprintf(file, "background_speed : %d\n", background_speed);
          fprintf(file, "x : %d\n", x);
          fprintf(file, "y : %d\n", y);
          log_p_matrix(MATRIX_HEIGHT_ACCESS, MATRIX_WIDTH_ACCESS, p_matrix, file);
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
          fprintf(file, "valid move game over\n");
          fprintf(file, "valid move x : %d\n", x);
          fprintf(file, "valid move y : %d\n", y);
          fprintf(file, "valid move p_matrix\n");
          log_p_matrix(MATRIX_HEIGHT_ACCESS, MATRIX_WIDTH_ACCESS, p_matrix, file);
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
          fprintf(file, "l'écran à rattrapé le joueur");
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
          fprintf(file, "aaaaaaaaaaaaaaaaaaaaaaaaaaaaaa\n");
          create_print_game_state(MATRIX_HEIGHT_ACCESS, GS_WIDTH, game_state, p_matrix);
          log_p_matrix(MATRIX_HEIGHT_ACCESS, MATRIX_WIDTH_ACCESS, p_matrix, file);
          fclose(file);
          print_death_screen(best_score);
          if(exit_game){
            break;
          }
        }
        else { // Affiche le jeu
          create_print_game_state(MATRIX_HEIGHT_ACCESS, GS_WIDTH, game_state, p_matrix);
          p_matrix[x][y] = 'X';
          fclose(file);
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
    int clock_line[GS_HEIGHT] = {clock_sprite%4, clock_sprite%4,clock_sprite%4, clock_sprite%4,clock_sprite%4, clock_sprite%4,clock_sprite%4, clock_sprite%4,clock_sprite%4, clock_sprite%4};  // pour deplacement des obstacles dynamiques
    int *tiles = conversion(game_state);  // conversion du game_state en matrice de nombres
    initialization(&game);  // initialisation des variables propres à la structure Game
    initialize_interface(&game);  // initialisation de l'interface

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
                            if (game_running) {  // début de la pause
                                pause = true;
                            } else {
                                if (death) {  // reprise du jeu au début
                                    initialization(&game);  // réinitialisation des variables
                                    death = false;
                                    generate_start_board(MATRIX_HEIGHT_ACCESS, GS_WIDTH, game_state, difficulty);
                                    tiles = conversion(game_state);
                                    current_score = 0;  // réinitialisation du score
                                    current_score_max = 0;  // réinitialisation du score max
                                    clock_sprite = 0;
                                    difficulty = 0;  // réinitialisation de la difficulté
                                    init = true;
                                    for(int i=0; i<GS_HEIGHT; i++){
                                        clock_line[i] = clock_sprite%4;  // pour deplacement des obstacles dynamiques
                                    }
                                } 
                                else if (init) {  // démarrage du jeu
                                  init = false;  // l'initialisation est faite, on l'arrête
                                  Mix_HaltMusic();  // on arrête la musique de fond
                                  if (Mix_PlayMusic(game.game_music, -1)) { // -1 = infini boucles
                                    fprintf(stderr, "Error playing Music : %s\n", Mix_GetError());
                                    return true;
                                  }
                                  if (mute) {  // couper directement la musique si mode mute
                                    Mix_PauseMusic();
                                  }
                                }// reprise du jeu
                                game_running = true;
                                pause = false;
                                if (!mute) {
                                    Mix_ResumeMusic();
                                }
                                SDL_Delay(150);
                            }
                            break;
                        default:
                            break;
                    }
                    break;
                    case SDL_MOUSEBUTTONDOWN:
                      if (event.button.button == SDL_BUTTON_LEFT) {
                          int mx = event.button.x;
                          int my = event.button.y;
                          // Vérifier si le clic est dans la zone du bouton
                          if (mx >= game.mute_button_rect.x && mx <= game.mute_button_rect.x + game.mute_button_rect.w &&
                              my >= game.mute_button_rect.y && my <= game.mute_button_rect.y + game.mute_button_rect.h) {
                              // Couper la musique
                              if (Mix_PausedMusic() == 0) {
                                  Mix_PauseMusic();
                                  mute = true;
                              } else {
                                  Mix_ResumeMusic();
                                  mute = false;
                              }
                          }

                          // Vérifier si le clic est dans la zone du bouton de pause
                          if (mx >= game.paused_button_rect.x && mx <= game.paused_button_rect.x + game.paused_button_rect.w &&
                              my >= game.paused_button_rect.y && my <= game.paused_button_rect.y + game.paused_button_rect.h) {
                              // Mettre le jeu en pause ou le reprendre
                              if (pause) {
                                // reprise du jeu
                                game_running = true;
                                pause = false;
                                if (!mute) {
                                    Mix_ResumeMusic();
                                }
                                SDL_Delay(150);
                              } else {
                                pause = true;
                              }
                          }

                          // Vérifier si le clic est dans la zone du bouton mode doom
                          if (mx >= game.doom_button_rect.x && mx <= game.doom_button_rect.x + game.paused_button_rect.w &&
                            my >= game.doom_button_rect.y && my <= game.doom_button_rect.y + game.doom_button_rect.h) {
                            // Relancer le jeu en impossible
                            initialization(&game);  // réinitialisation des variables
                            difficulty = 2;  // réinitialisation de la difficulté
                            death = false;
                            generate_start_board(MATRIX_HEIGHT_ACCESS, GS_WIDTH, game_state, difficulty);
                            tiles = conversion(game_state);
                            current_score = 0;  // réinitialisation du score
                            current_score_max = 0;  // réinitialisation du score max
                            clock_sprite = 0;
                            // + faire un système de vélocité par défaut
                            Mix_HaltMusic();  // on arrête la musique de fond
                            if (Mix_PlayMusic(game.doom_music, -1)) { // -1 = infini boucles
                              fprintf(stderr, "Error playing Music : %s\n", Mix_GetError());
                              return true;
                            }
                            if (mute) {  // couper directement la musique si mode mute
                              Mix_PauseMusic();
                            }
                        }
                      }
                break;
                default:
                    break;
            }
        }
        // Vérifie si le jeu est en cours
        if (game_running) {  
            check_if_move(&game, game_state);  // vérifie si le personnage doit/peut bouger (input clavier)
         
            // gestion de la difficulté
            if (best_score > 200) {
              difficulty = 2;
            }
            else if (best_score > 100) {
              difficulty = 2;
            }
            // gestion de la vitesse de défilement si le joueur avance vite
            if (x < 3) {
              game.velocity = 2*GS_HEIGHT - x;
            }
            else if ( x < 7 ) {
              game.velocity = 0.75*GS_HEIGHT - x;
            }
            else {
              game.velocity = 1;
            }

            // gestion meilleur score et score max actuel
            if (current_score > current_score_max) {
                current_score_max = current_score;
            }
            if (current_score > best_score) {
                best_score = current_score;
            }


            SDL_RenderClear(game.renderer);  // efface ce qui a été appliqué----       
            
            render_all(&game, tiles, game.y_offset, game.x_offset, game_state, clock_line);  // affiche les tuiles et les sprites
            
            increase_clock(clock_line, &clock_sprite); // incrémentation de l'horloge

            if (clock_sprite % 4 == 0){ 
              player_on_trunk(MATRIX_HEIGHT_ACCESS, GS_WIDTH, game_state);
              update_game_state(MATRIX_HEIGHT_ACCESS, GS_WIDTH, game_state);
            }
            SDL_SetRenderDrawColor(game.renderer, 95, 117, 131, 255);  // Couleur du contour de la fenêtre du jeu
            DrawRectEmpty(game.renderer, game.outer_rect, RECTANGLE_HEIGHT, RECTANGLE_WIDTH);

            sprites_update_collide(&game);  // met à jour la position des rectangles de collision des sprites
            // TEMPORAIRE -------------------------------------------------------/////!!!!!//§!!!!!!!!!!!!!!!!
            render_rect_sprites_debug(game.renderer, &game);
            // ---------- -------------------------------------------------------/////!!!!!//§!!!!!!!!!!!!!!!!
            
            // affiche le score
            render_score(&game, current_score_max, best_score);

            // affiche le titre
            render_title(&game, init);  // affiche le titre du jeu

            render_interface(&game);  // affiche les boutons de l'interface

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
                switch_clocks(clock_line, clock_sprite);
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
                Mix_PauseMusic();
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
                Mix_HaltMusic();  // on arrête la musique de fond
                game_running = false;  // on arrête le jeu juste après le premier affichage
                if (Mix_PlayMusic(game.menu_music, -1)) {
                    fprintf(stderr, "Error playing Music : %s\n", Mix_GetError());
                    return true;
                }
                if (mute) {  // couper le son directement si mode mute
                    Mix_PauseMusic();
                }
            }
        } else {  // si le jeu n'est pas en cours
          // On met à jour l'interface (tous sauf fenêtre de jeu)
            SDL_SetRenderDrawColor(game.renderer, 95, 117, 131, 255);  // Couleur du contour de la fenêtre du jeu
            DrawRectEmpty(game.renderer, game.outer_rect, RECTANGLE_HEIGHT, RECTANGLE_WIDTH);
            render_score(&game, current_score_max, best_score);  // affiche le score
            render_title(&game, init);  // affiche le titre du jeu
            render_interface(&game);  // affiche les boutons de l'interface
            SDL_RenderPresent(game.renderer);  // affiche ce qui a été appliqué ----
            SDL_Delay(16);
        }
      }
    }
  return 0;
}
