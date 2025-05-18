#include "dependencies.h"
#include "main_sdl.h"
#include "menu.h"
#include <SDL2/SDL_rect.h>
#include <SDL2/SDL_render.h>
#include <SDL2/SDL_scancode.h>
#include <stdbool.h>

// Déclaration et initialisation des variables globales
int x = 0, y = 0;   // Position du joueur
int current_score = 0;  // Score actuel
int current_score_max = 0;  // Score maximum actuel
int best_score = 0;  // Meilleur score

// pour mode sdl
bool mute = false;  // Variable pour savoir si le son est coupé ou non
bool game_running = true;  // état du jeu
bool init = true;  // pour le premier affichage
bool paused = false;  // pour le texte de pause
bool death = false;  // pour le texte de mort

int main(int argc, char *argv[]) {
  
  srand((unsigned)time(NULL));  // initialisation de la graine pour les fonctions aléatoires (sinon donne toujours la même chose)

  // Essayer d'aller en plein écran
  try_fullscreen();


  // Passer en écran alternatif
  enable_alternate_screen();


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


  int mode_sdl = print_mode_menu();  // 0 pour terminal, 1 pour sdl


  // ----------------------------------------------------------------------
  // Initialisation commune aux 2 modes :
  char game_state[MATRIX_HEIGHT_ACCESS][GS_WIDTH];
  int difficulty = 0;
  generate_start_board(MATRIX_HEIGHT_ACCESS, GS_WIDTH, game_state, difficulty);

  // ----------------------------------------------------------------------
  
  

  if (!mode_sdl) {

    int player_mode = 0;                // 0 = Humain, 1 = IA
    char ai_ch;                        // Variable pour les caractères entrés dans le terminal
    char ch;                             // Variable pour les caractères entrés dans le terminal
    int i = 0;                          // Compteur pour l'auto scrolling
    int clock = 0;                      // Variable pour calculer quand refresh
    int background_speed = 4;           // nombres de clocks avant d'updater l'arrière plan
    char p_matrix[MATRIX_HEIGHT_ACCESS][MATRIX_WIDTH_ACCESS];
    x = MATRIX_HEIGHT_ACCESS / 2;
    y = MATRIX_WIDTH_ACCESS / 2;


    clear();
    generate_start_board(MATRIX_HEIGHT_ACCESS, GS_WIDTH, game_state, difficulty);
    create_print_game_state(MATRIX_HEIGHT_ACCESS, GS_WIDTH, game_state, p_matrix);
    p_matrix[x][y] = 'X';
    print_game(MATRIX_HEIGHT_ACCESS, MATRIX_WIDTH_ACCESS, p_matrix, current_score, best_score);
    struct timeval last_update, current_time;
    gettimeofday(&last_update, NULL);
    long time_diff = 0;


    while (!exit_game) {
      gettimeofday(&current_time, NULL);

    while (!start_game) {
        player_mode = print_start_menu();  

        if (player_mode == 0 || player_mode == 1) {   //initialisation
          start_game = 1;
          clear();

          x = MATRIX_HEIGHT_ACCESS / 2;
          y = MATRIX_WIDTH_ACCESS / 2;

          generate_start_board(MATRIX_HEIGHT_ACCESS, GS_WIDTH, game_state, difficulty);
          create_print_game_state(MATRIX_HEIGHT_ACCESS, GS_WIDTH, game_state, p_matrix);
          p_matrix[x][y] = 'X';
          clock = 0;
          i = 0;
          background_speed = 4;
        }
      }


      // calcule le temps passé depuis la dernière update en microsecondes
      time_diff = (current_time.tv_sec - last_update.tv_sec) *
                          1000000 + // tv_sec est en secondes d'où le *1 000 000
                      (current_time.tv_usec -
                        last_update.tv_usec); // u_sec est en microsecondes donc
                                              // là rien besoin de changer
      if (time_diff > 16000) { // 16ms = 60fps
        if (player_mode) {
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
              exit_fullscreen();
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
              exit_fullscreen();
              return 0;
          }
        }
        
        // pour ne pas pouvoir traverser de voiture
        if ((ch == 'd' || ch == 'q')&&(valid_move(x, y, MATRIX_HEIGHT_ACCESS, MATRIX_WIDTH_ACCESS, p_matrix) == 1)){ // on va à droite ou à gauche et il y a une voiture/eau
          game_over = 1;
        } 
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

        if (game_over) {
            char action = print_death_screen(best_score, current_score, start_game);

            if (action == 'x') {
                exit_game = 1;
                break;
            }
            if (action == 'r') {
                start_game = 0;  
                game_over = 0;
                current_score = 0;
                clear();
                refresh();
                flushinp();
                continue;
            }
            if (action == ' ') {
                game_over = 0;
                current_score = 0;
                
                x = MATRIX_HEIGHT_ACCESS / 2;
                y = MATRIX_WIDTH_ACCESS / 2;

                generate_start_board(MATRIX_HEIGHT_ACCESS, GS_WIDTH, game_state, difficulty);
                create_print_game_state(MATRIX_HEIGHT_ACCESS, GS_WIDTH, game_state, p_matrix);
                p_matrix[x][y] = 'X';
                clock = 0;
                i = 0;
                background_speed = 4;
                clear();
                refresh();
                continue;
            }
        }

        else if (x == MATRIX_HEIGHT_ACCESS && i == 0) { // l'écran à rattrapé le joueur
          print_death_screen(best_score, current_score, start_game);
          if (exit_game) {
              break;
          } else {
              game_over = 0;
              current_score = 0;
              x = MATRIX_HEIGHT_ACCESS / 2;
              y = MATRIX_WIDTH_ACCESS / 2;

              generate_start_board(MATRIX_HEIGHT_ACCESS, GS_WIDTH, game_state, difficulty);
              create_print_game_state(MATRIX_HEIGHT_ACCESS, GS_WIDTH, game_state, p_matrix);
              p_matrix[x][y] = 'X';
              clock = 0;
              i = 0;
              background_speed = 4; // Ou une valeur dépendante de difficulty si tu en gères plusieurs

              print_game(MATRIX_HEIGHT_ACCESS, MATRIX_WIDTH_ACCESS, p_matrix, current_score, best_score);
              refresh();
          }
        }

        else { // Affiche le jeu
          create_print_game_state(MATRIX_HEIGHT_ACCESS, GS_WIDTH, game_state, p_matrix);
          p_matrix[x][y] = 'X';
          print_game(MATRIX_HEIGHT_ACCESS, MATRIX_WIDTH_ACCESS, p_matrix, current_score, best_score);
          refresh();
        }

        // Gestion du temps
        clock++;
        last_update = current_time;
      }
      // ----------------
      if (paused) {
        char choix_pause = print_pause_menu();
        if (choix_pause == 'x') {
          exit_game = 1;
          break;
        }
        if (choix_pause == 'r') {
          start_game = 0;  
          paused = 0;
          game_over = 0;
          current_score = 0;
          clear();
          refresh();
          continue;
        }
        if (choix_pause == ' ') {
          paused = 0; // Reprendre le jeu
          clear();
          refresh();          
        }
      }
    }
    endwin();
  }



  
  // ----------------------------------------------------------------------------------------------------------
  // ----------------------------------------------------------------------------------------------------------
  // ----------------------------------------------------------------------------------------------------------
  // MODE SDL
  else {
    struct Game game = {  // Initialisation de la structure (version SDL)
      .window = NULL,
      .renderer = NULL,

      // graphiques principaux
      .tileset = NULL,
      .black = NULL,

      // sprites
      .rock = NULL,
      .rock_rect = {0, 0, ROCK_WIDTH, ROCK_HEIGHT},
      .nunu = NULL,
      .nunu_rect = {0, 0, NUNU_WIDTH, NUNU_HEIGHT},
      .tree = NULL,
      .tree_rect = {0, 0, TREE_WIDTH, TREE_HEIGHT},
      .spriteset = NULL,
      .lights = NULL,
      .lights_rect = {0, 0, LIGHT_WIDTH, LIGHT_HEIGHT},
      // personnage
      .spriteset_image = NULL,
      .sprite_rect = {0, 0, 0, 0},
      .sprite_egg_image = NULL,
      .sprite_egg_rect = {0, 0, 0, 0},

      // textes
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

      // sons
      .bell_sound = NULL,
      .train_sound = NULL,
      .plouf_sound = NULL,
      .dead_sound = NULL,
      .cotcot_sound = NULL,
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

    exit_fullscreen();
    
    if (sdl_initialize(&game)) {
        game_cleanup(&game, EXIT_FAILURE);
    }
    if (load_media(&game)) {
        game_cleanup(&game, EXIT_FAILURE);
    }

    int clock_animation = 0;  // pour l'animation du sprite principal
    int clock_sprite = 0;  // pour deplacement des obstacles dynamiques
    int clock_line[GS_HEIGHT] = {clock_sprite%4, clock_sprite%4, clock_sprite%4, clock_sprite%4, clock_sprite%4, clock_sprite%4, clock_sprite%4, clock_sprite%4, clock_sprite%4, clock_sprite%4};  // pour deplacement des obstacles dynamiques
    int *tiles = conversion(game_state);  // conversion du game_state en matrice de nombres
    
    initialization(&game);  // réinitialisation des variables
    bool space = false;  // pour savoir si on a appuyé sur espace
    bool doom = false;  // pour savoir si on a appuyé sur le bouton doom
    bool reset = true;  // pour savoir si on doit reset
    bool skin_menu = false;  // pour savoir si on doit afficher le menu des skins
    bool main_menu = true;
    int chosen = 0;

    while (true) {
      if (main_menu){
        initialize_menu(&game);
        SDL_RenderClear(game.renderer);  // on efface l'écran
        Mix_HaltMusic();  // on arrête la musique de fond
        SDL_RenderCopy(game.renderer, game.menu_backround, NULL, &game.outer_rect);  // on affiche le menu
        SDL_RenderCopy(game.renderer, game.title_image, NULL, &game.title_rect);  // on affiche le titre
        SDL_RenderCopy(game.renderer, game.nouvelle_partie_icon, NULL, &game.nouvelle_partie_rect);  // on affiche le bouton nouvelle partie
        SDL_Delay(50);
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
                        default:
                            break;
                    }
                    break;
                    case SDL_MOUSEBUTTONDOWN:
                      if (event.button.button == SDL_BUTTON_LEFT) {
                        int mx = event.button.x;
                        int my = event.button.y;
                        // Vérifier si le clic est dans la zone du bouton
                        if (mx >= game.nouvelle_partie_rect.x && mx <= game.nouvelle_partie_rect.x + game.nouvelle_partie_rect.w &&
                            my >= game.nouvelle_partie_rect.y && my <= game.nouvelle_partie_rect.y + game.nouvelle_partie_rect.h) {
                            main_menu = false;
                            game_running = true;
                        }
                        if (mx >= game.music_rect.x && mx <= game.music_rect.x + game.music_rect.w &&
                          my >= game.music_rect.y && my <= game.music_rect.y + game.music_rect.h) {
                          mute = (mute+1)%2;
                        }
                        if (mx >= game.fais_moi_mal_rect.x && mx <= game.fais_moi_mal_rect.x + game.fais_moi_mal_rect.w &&
                          my >= game.fais_moi_mal_rect.y && my <= game.fais_moi_mal_rect.y + game.fais_moi_mal_rect.h) {
                          doom = true;
                          main_menu = false;
                          game_running = true;
                        }
                        if (mx >= game.skin_menu_button_rect.x && mx <= game.skin_menu_button_rect.x + game.skin_menu_button_rect.w &&
                          my >= game.skin_menu_button_rect.y && my <= game.skin_menu_button_rect.y + game.skin_menu_button_rect.h) {
                          skin_menu = true;
                          main_menu = false;
                        }
                break;
                default:
                break;
            } 
          }
        }
        if (mute) {  // si le son est coupé
          SDL_RenderCopy(game.renderer, game.music_off, NULL, &game.music_rect);  // on affiche le bouton mute
        }
        else {
          SDL_RenderCopy(game.renderer, game.music_on, NULL, &game.music_rect);  // on affiche le bouton mute
        }
        SDL_RenderCopy(game.renderer, game.fais_moi_mal, NULL, &game.fais_moi_mal_rect);  // on affiche le bouton mute
        SDL_RenderCopy(game.renderer, game.skin_menu_icon, NULL, &game.skin_menu_button_rect);
        SDL_RenderPresent(game.renderer);  // on affiche le rendu
      }
      else if(skin_menu){
        initialize_skin_menu(&game);
        SDL_RenderClear(game.renderer);  // on efface l'écran
        SDL_RenderCopy(game.renderer, game.black, NULL, &game.outer_rect);  // on affiche le menu
        SDL_RenderCopy(game.renderer, game.skin_menu_backround, NULL, &game.outer_rect);
        SDL_RenderCopy(game.renderer, game.title_image, NULL, &game.title_rect);  // on affiche le titre
        SDL_RenderCopy(game.renderer, game.home_menu_icon, NULL, &game.home_menu_icon_rect);
        SDL_Rect character = {0, SPRITESET_HEIGHT, SPRITESET_WIDTH, SPRITESET_HEIGHT};
        SDL_RenderCopy(game.renderer, game.spriteset_image, &character, &game.skin1_rect);
        SDL_RenderCopy(game.renderer, game.spriteset_image, &character, &game.skin2_rect);
        SDL_RenderCopy(game.renderer, game.spriteset_image, &character, &game.skin3_rect);
        SDL_Delay(50);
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
                        
                        case SDL_SCANCODE_RIGHT:
                          chosen = (chosen+1)%3;
                          break;
                        case SDL_SCANCODE_LEFT:
                          chosen = (3+chosen-1)%3;
                          break;
                        case SDL_SCANCODE_RETURN:
                          main_menu = true;
                          skin_menu = false;
                        default:
                            break;
                    }
                    break;
                    case SDL_MOUSEBUTTONDOWN:
                      if (event.button.button == SDL_BUTTON_LEFT) {
                        int mx = event.button.x;
                        int my = event.button.y;
                        // Vérifier si le clic est dans la zone du bouton
                        if (mx >= game.tableau1_rect.x && mx <= game.tableau1_rect.x + game.tableau1_rect.w &&
                            my >= game.tableau1_rect.y && my <= game.tableau1_rect.y + game.tableau1_rect.h) {
                            chosen = 0;
                        }
                        if (mx >= game.tableau2_rect.x && mx <= game.tableau2_rect.x + game.tableau2_rect.w &&
                          my >= game.tableau2_rect.y && my <= game.tableau2_rect.y + game.tableau2_rect.h) {
                            chosen = 1;
                        }
                        if (mx >= game.tableau3_rect.x && mx <= game.tableau3_rect.x + game.tableau3_rect.w &&
                          my >= game.tableau3_rect.y && my <= game.tableau3_rect.y + game.tableau3_rect.h) {
                            chosen = 2;
                      }
                      if (mx >= game.home_menu_icon_rect.x && mx <= game.home_menu_icon_rect.x + game.home_menu_icon_rect.w &&
                        my >= game.home_menu_icon_rect.y && my <= game.home_menu_icon_rect.y + game.home_menu_icon_rect.h) {
                        // Couper la musique
                        skin_menu = false;
                        main_menu = true;
                      }
                      break;
                    }
                 
                break;
                default:
                break;
            }
          }
        
        if (chosen == 0) {
          SDL_RenderCopy(game.renderer, game.tableau1, NULL, &game.tableau1_rect);  // on affiche le bouton nouvelle partie
        }
        else if (chosen == 1) {
          SDL_RenderCopy(game.renderer, game.tableau2, NULL, &game.tableau2_rect);  // on affiche le bouton nouvelle partie
        }
        else if (chosen == 2) {
          SDL_RenderCopy(game.renderer, game.tableau3, NULL, &game.tableau3_rect);  // on affiche le bouton nouvelle partie
        }

      SDL_RenderPresent(game.renderer);  // on affiche le rendu
      }

      else {
        initialize_interface(&game);  // initialisation de l'interface

      // ___________________________________________________
      // __________1) Gestion des évènements________________
      // ___________________________________________________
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
                            space = true;  // on a appuyé sur espace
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
                              space = true;  // on a appuyé sur espace
                          }

                          // Vérifier si le clic est dans la zone du bouton mode doom
                          if (mx >= game.doom_button_rect.x && mx <= game.doom_button_rect.x + game.paused_button_rect.w &&
                            my >= game.doom_button_rect.y && my <= game.doom_button_rect.y + game.doom_button_rect.h) {
                            if (doom) {  // activation/désactivation du mode doom
                              doom = false;
                              reset = true;
                            } else {
                              reset = true;
                              doom = true;
                            }
                          }

                          if (mx >= game.home_interface_icon_rect.x && mx <= game.home_interface_icon_rect.x + game.home_interface_icon_rect.w &&
                              my >= game.home_interface_icon_rect.y && my <= game.home_interface_icon_rect.y + game.home_interface_icon_rect.h) {
                              // Appeler la fonction pour afficher le menu des skins
                              main_menu = true;
                              game_running = false; 
                              reset = true;
                            }
                        }
                break;
                default:
                break;
            }
        }
        // ___________________________________________________
        // __________Application des évènements_______________
        // ___________________________________________________
        if (space) {  // si on a appuyé sur espace ou équivalent
          if (game_running) {  // début de la pause
            paused = true;
          } else {
            if (death) {  // reprise du jeu au début
                reset = true;  // on doit reset le jeu
            } 
            else if (init) {  // démarrage du jeu
              init = false;  // l'initialisation est faite, on l'arrête
              Mix_HaltMusic();  // on arrête la musique de fond
              if (doom) {
                play_music(game.doom_music);
              } else {
                play_music(game.game_music);
              }
              
            }  // reprise du jeu
            game_running = true;
            paused = false;
            if (!mute) {  // ne pas reprendre la musique si mode mute
              Mix_ResumeMusic();
            }
            SDL_Delay(50);
          }
          play_sound(game.cotcot_sound);
          space = false;
        }

        if (reset) {
          initialization(&game);  // réinitialisation des variables
          death = false;
          generate_start_board(MATRIX_HEIGHT_ACCESS, GS_WIDTH, game_state, difficulty);
          tiles = conversion(game_state);
          current_score = 0;  // réinitialisation du score
          current_score_max = 0;  // réinitialisation du score max
          clock_sprite = 0;
          difficulty = 0;  // réinitialisation de la difficulté
          if (doom) {
            difficulty = 2;  // si on est en mode doom, on met la difficulté à 2
            game.velocity_default = 3;  // vitesse de défilement par défaut au maximum !
          }
          int old_best_score = load_best_score();  // on charge le meilleur score
          if (old_best_score < best_score) {
            save_best_score(best_score); // on enregistre le meilleur score
          } else {
            best_score = old_best_score;  // on met à jour le meilleur score
          }

          init = true;
          for(int i=0; i<GS_HEIGHT; i++){
            clock_line[i] = clock_sprite%4;  // pour deplacement des obstacles dynamiques
          }
          Mix_HaltMusic();  // on arrête la musique de fond
          if (doom) {
            play_music(game.doom_music);
          } else {
            play_music(game.menu_music);
          }
          game_running = true;  // pour déclencher le premier affichage
          init = true;
          reset = false;
        }

        // ___________________________________________________
        // __________2) Modifications des variables du jeu_____
        // ____________________________________________________
        // Vérifie si le jeu est en cours

        if (game_running) {  
            check_if_move(&game, game_state);  // vérifie si le personnage doit/peut bouger (input clavier)
         
            // gestion de la difficulté
            if (best_score > 200) {
              difficulty = 2;
              play_sound(game.cotcot_sound);
            }
            else if (best_score > 100) {
              difficulty = 1;
              play_sound(game.cotcot_sound);
            }
            // gestion de la vitesse de défilement si le joueur avance vite
            if (x < 3) {
              game.velocity = 2*MATRIX_HEIGHT_ACCESS - x + (game.velocity_default - 1);
            }
            else if ( x < 7 ) {
              game.velocity = 0.75*MATRIX_HEIGHT_ACCESS - x + (game.velocity_default - 1);
            }
            else {
              game.velocity = game.velocity_default;
            }

            // gestion meilleur score et score max actuel
            if (current_score > current_score_max) {
                current_score_max = current_score;
            }
            if (current_score > best_score) {
                best_score = current_score;
            }

            // ___________________________________________________
            // __________3) Gestion de l'affichage + collisions___
            // ___________________________________________________
            SDL_RenderClear(game.renderer);  // efface ce qui a été appliqué----       
                        
            increase_clock(clock_line, &clock_sprite); // incrémentation de l'horloge
            if (clock_sprite % 4 == 0){ 
              player_on_trunk(MATRIX_HEIGHT_ACCESS, GS_WIDTH, game_state);
              update_game_state(MATRIX_HEIGHT_ACCESS, GS_WIDTH, game_state);
            }
            render_all(&game, tiles, game.y_offset, game.x_offset, game_state, clock_line);  // affiche les tuiles et les sprites

            
            SDL_SetRenderDrawColor(game.renderer, 95, 117, 131, 255);  // Couleur du contour de la fenêtre du jeu
            DrawRectEmpty(game.renderer, game.outer_rect, RECTANGLE_HEIGHT, RECTANGLE_WIDTH);

            sprites_update_collide(&game);  // met à jour la position des rectangles de collision des sprites
            check_collision_window(&game);  // vérifie si le sprite principal est en dehors de la fenêtre         

            // TEMPORAIRE -------------------------------------------------------/////!!!!!//§!!!!!!!!!!!!!!!!
            //render_rect_sprites_debug(game.renderer, &game);
            // ---------- -------------------------------------------------------/////!!!!!//§!!!!!!!!!!!!!!!!
            
            // affichage de l'interface
            render_interface(&game, current_score_max, best_score, doom);

            SDL_RenderPresent(game.renderer);  // affiche ce qui a été appliqué ----
    
            SDL_Delay(16);

             // _______________________________________________________
             // _4) Gestion du défilement de la carte et des animations_
             // ________________________________________________________

            if (game.dead) {  // vérifie si le sprite principal est en dehors de la fenêtre
                death = true;
            }

            // Animation du sprite principal
            if (game.ind_sprite_animation > 0) {  // si une animation est en cours
              clock_animation++;
            }
            if (clock_animation >= COOLDOWN_ANIMATION) {  // si le temps d'animation est écoulé
              clock_animation = 0;
              game.ind_sprite_animation++;
              if (game.ind_sprite_animation >= IND_MAX_ANIMATION) {
                  game.ind_sprite_animation = 0;  // on remet l'animation à 0 (fin)
              }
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
                game.target_x ++;  // on incrémente la position cible sinon le sprite se déplacera de 2 cases
                switch_clocks(clock_line, clock_sprite);
                tiles = conversion(game_state);  // mise à jour de la matrice de tuiles
            }
          // ___________________________________________________
        // __________5) Gestion des états du jeu_______________
        // ___________________________________________________
        }
        // Affichage du texte de pause
        if (paused) {
          SDL_RenderCopy(game.renderer, game.pause_text_image, NULL, &game.pause_rect);
          game_running = false;
          Mix_PauseMusic();
      }

        // Affichage du texte de mort
        if (death) {
            SDL_RenderCopy(game.renderer, game.death_text_image, NULL, &game.death_rect);
            // on affiche l'oeuf
            SDL_RenderCopy(game.renderer, game.sprite_egg_image, NULL, &game.sprite_egg_rect);
            game_running = false;
        }

        if (init) {
            game_running = false;  // on arrête le jeu juste après le premier affichage
        }

        if (!game_running) {
          // On met à jour l'interface (tous sauf fenêtre de jeu)
            render_interface(&game, current_score_max, best_score, doom);  // affiche l'interface extérieur
            SDL_RenderPresent(game.renderer);  // affiche ce qui a été appliqué ----
            SDL_Delay(150);
        }
      }
    }
  }

  return 0;
}

//sudo apt-get install libsdl2-dev
// sudo apt-get install libsdl2-image-dev
// sudo apt-get install libsdl2-ttf-dev
// sudo apt-get install libsdl2-mixer-dev
                          