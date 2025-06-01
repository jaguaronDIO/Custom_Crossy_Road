#include "ai.h"
#include "dependencies.h"
#include "main_sdl.h"
#include "menu.h"

// --------------------------------------------------------
// Déclaration et initialisation des variables globales
// Est changé automatiquement lors de l'initialisation
int SCREEN_WIDTH = 100;
int SCREEN_HEIGHT = 100;

int x = 0, y = 0;   // Position du joueur
int current_score = 0;  // Score actuel
int current_score_max = 0;  // Score maximum actuel
int best_score = 0;  // Meilleur score
int money = 0;  // Nombre de pièces
int mode_sdl = 0;  // Mode SDL (0 pour terminal, 1 pour SDL)
 
// pour mode terminal
int game_over = 0;  // Variable pour savoir si le jeu est terminé
int exit_game = 0;  // Variable pour savoir si le jeu doit quitter
int start_game = 0;  // Variable pour savoir si le jeu doit commencer
int ia_best_score = 0;  // Meilleur score de l'IA

// pour mode sdl
bool mute = false;  // Variable pour savoir si le son est coupé ou non
bool game_running = true;  // état du jeu
bool init = true;  // pour le premier affichage
bool paused = false;  // pour le texte de pause
bool death = false;  // pour le texte de mort
bool sdl_is_running = false;  // pour contrôler la boucle principale de sdl


int possessed_skin[AMOUNT_OF_SKIN] = {0};     // seront actualisés avec log.txt au lancement en terminal
int coin_collected = 0;                     // (best score aussi)
// --------------------------------------------------------------

int main(int argc, char *argv[]) {
  
  srand((unsigned)time(NULL));  // initialisation de la graine pour les fonctions aléatoires (sinon donne toujours la même chose)


START:                                // initialisation du terminal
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
  // attente de 50ms
  usleep(50000); // 0.5s



// Choix entre terminal ou SDL
  clear();
  int mode_sdl = print_mode_menu();   // 0 pour terminal, 1 pour sdl


  // ----------------------------------------------------------------------
  // Initialisation commune aux 2 modes :
  char game_state[MATRIX_HEIGHT_ACCESS][GS_WIDTH];
  int difficulty = 0;
  int coin_map[MATRIX_HEIGHT_ACCESS][MATRIX_WIDTH_ACCESS] = {{0}};
  generate_start_board(MATRIX_HEIGHT_ACCESS, GS_WIDTH, game_state, difficulty, coin_map);

  // ----------------------------------------------------------------------
  
  

  if (!mode_sdl) {

    int player_mode = 0;                // 0 = Humain, 1 = IA
    char ai_ch;                         // Variable pour les caractères entrés dans le terminal
    char ch;                            // Variable pour les caractères entrés dans le terminal
    int i = 0;                          // Compteur pour l'auto scrolling
    int clock = 0;                      // Variable pour calculer quand refresh
    int background_speed = 4;           // nombres de clocks avant d'updater l'arrière plan
    char p_matrix[MATRIX_HEIGHT_ACCESS][MATRIX_WIDTH_ACCESS];
    x = MATRIX_HEIGHT_ACCESS / 2;
    y = MATRIX_WIDTH_ACCESS / 2;


    int player_skin = 0;
    int possessed_skin[AMOUNT_OF_SKIN] = {0};   
    possessed_skin[0] = 1;                        // Le premier skin est débloqué par défaut
    int coin_collected = 0;

    load_or_init_data("bin/log.txt", possessed_skin, &coin_collected, &best_score);        // actualise les valeurs des skins_possédés et des pièces                            


    clear();
    create_print_game_state(MATRIX_HEIGHT_ACCESS, GS_WIDTH, game_state, p_matrix);
    p_matrix[x][y] = 'X';
    struct timeval last_update, current_time;
    gettimeofday(&last_update, NULL);
    long time_diff = 0;


    while (!exit_game) {
      gettimeofday(&current_time, NULL);

    while (!start_game) {
        int menu_value = print_start_menu(&coin_collected, possessed_skin,&best_score,player_mode);

        if (menu_value/1000==1){goto START;}
        

        player_mode = menu_value % 10;
        player_skin = menu_value / 10; 

        if (player_mode == 0 || player_mode == 1) {   //initialisation
          start_game = 1;
          clear();

          x = MATRIX_HEIGHT_ACCESS / 2;
          y = MATRIX_WIDTH_ACCESS / 2;

          clear_coin_map(coin_map);

          generate_start_board(MATRIX_HEIGHT_ACCESS, GS_WIDTH, game_state, difficulty, coin_map);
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
              save_data("bin/log.txt", &coin_collected, possessed_skin,&best_score);
              leave_game();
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
              save_data("bin/log.txt", &coin_collected, possessed_skin,&best_score);
              leave_game();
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
            if (x == 9) {
              game_over = 1; // le joueur meurt à cause du déplacement de la fenêtre
            }
            else {
              move_window(MATRIX_HEIGHT_ACCESS, GS_WIDTH, game_state, difficulty, coin_map, false);
            }
          } else {
            i++;
          }
          player_on_trunk(MATRIX_HEIGHT_ACCESS, GS_WIDTH, game_state);
          update_game_state(MATRIX_HEIGHT_ACCESS, GS_WIDTH, game_state);
          create_print_game_state(MATRIX_HEIGHT_ACCESS, GS_WIDTH, game_state, p_matrix);
        }
        if (x < 3) {  // Si le joueur est en haut de l'écran afin qu'il puisse toujours avancer sans être freiner par le défilement automatique
          move_window(MATRIX_HEIGHT_ACCESS, GS_WIDTH, game_state, difficulty, coin_map, false);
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

            if (coin_map[x][y]==1){
              coin_collected++;
              coin_map[x][y]=0;
            }

          if (player_mode==0){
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


          else if (player_mode ==1) {
              if (ch == 'z') {
                current_score++;
              if (current_score > ia_best_score) {
                ia_best_score = current_score;
              }
            }
            else if (ch == 's') {
              current_score--;
            }           
          
          }
        }
        if (x == MATRIX_HEIGHT_ACCESS && i == 0) { // l'écran à rattrapé le joueur
          game_over = 1;
        }

        // gestion de la difficulté
        if (best_score > 250 || ia_best_score>250) {
          background_speed = 1;
        }
        else if (best_score > 200 || ia_best_score>200) {
          difficulty = 2;
        }
        else if (best_score > 150 || ia_best_score>150) {
          background_speed = 2;
        }
        else if (best_score > 100 || ia_best_score>100) {
          difficulty = 1;
        }
        else if (best_score > 50 || ia_best_score>50) {
          background_speed = 3;
        }

        if (game_over) {

            save_data("bin/log.txt", &coin_collected, possessed_skin,&best_score);
            char action = print_death_screen(best_score, current_score, start_game);
            

            if (action == 'x') {
                exit_game = 1;
                exit_fullscreen();
                leave_game();
                break;
            }
            if (action == 'r') {
                start_game = 0;  
                game_over = 0;
                current_score = 0;
                clear_coin_map(coin_map);
                clear();
                refresh();
                flushinp();
                continue;
            }
            if (action == ' ') {
                game_over = 0;
                current_score = 0;
                clear_coin_map(coin_map);
                
                x = MATRIX_HEIGHT_ACCESS / 2;
                y = MATRIX_WIDTH_ACCESS / 2;

                generate_start_board(MATRIX_HEIGHT_ACCESS, GS_WIDTH, game_state, difficulty, coin_map);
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
          save_data("bin/log.txt", &coin_collected, possessed_skin,&best_score);
          print_death_screen(best_score, current_score, start_game);
          if (exit_game) {
              break;
          } else {
              game_over = 0;
              current_score = 0;
              x = MATRIX_HEIGHT_ACCESS / 2;
              y = MATRIX_WIDTH_ACCESS / 2;
              clear_coin_map(coin_map);
              generate_start_board(MATRIX_HEIGHT_ACCESS, GS_WIDTH, game_state, difficulty, coin_map);
              create_print_game_state(MATRIX_HEIGHT_ACCESS, GS_WIDTH, game_state, p_matrix);
              p_matrix[x][y] = 'X';
              clock = 0;
              i = 0;
              background_speed = 4; 

              print_game(MATRIX_HEIGHT_ACCESS, MATRIX_WIDTH_ACCESS, p_matrix, current_score, best_score, player_skin, coin_collected);
              refresh();
          }
        }

        else { // Affiche le jeu
          create_print_game_state(MATRIX_HEIGHT_ACCESS, GS_WIDTH, game_state, p_matrix);

          for (int i = 0; i < MATRIX_HEIGHT_ACCESS; i++) {
              for (int j = 0; j < MATRIX_WIDTH_ACCESS; j++) {
                  if (coin_map[i][j]) {
                      p_matrix[i][j] = 'C';
                  }
              }
          }
          p_matrix[x][y] = 'X';

          print_game(MATRIX_HEIGHT_ACCESS, MATRIX_WIDTH_ACCESS, p_matrix, current_score, best_score, player_skin,coin_collected);
          refresh();
        }

        // Gestion du temps
        clock++;
        last_update = current_time;
      }
      // ----------------
      if (paused) {
        save_data("bin/log.txt", &coin_collected, possessed_skin,&best_score);
        char choix_pause = print_pause_menu();
        if (choix_pause == 'x') {
          leave_game();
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

    leave_game(); 
  }
  
  // ----------------------------------------------------------------------------------------------------------
  // ------------------------------------------------------MODE SDL--------------------------------------------
  // ----------------------------------------------------------------------------------------------------------
  else {
    // Quitter ncurses
    endwin();
    exit_fullscreen();

    // Initialisation de la structure (version SDL)
    struct Game game = {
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
      .sprite_collision_rect = {0, 0, 0, 0},
      .sprite_egg_image = NULL,
      .coin_image = NULL,
      .coin_rect = {0, 0, 0, 0},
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
      .bell_tram_sound = NULL,
      .klaxon_sound = NULL,
      .train_sound = NULL,
      .plouf_sound = NULL,
      .dead_sound = NULL,
      .cotcot_sound = NULL,
      .menu_music = NULL,
      .game_music = NULL,
      .doom_music = NULL,
      .coin_sound = NULL,
      .xp_sound = NULL,
      .axolotl_sound = NULL,
      .axolotl_dead_sound = NULL,
      .fox_sound = NULL,
      .fox_dead_sound = NULL,
      .parrot_sound = NULL,
      .parrot_dead_sound = NULL,
      .bee_sound = NULL,
      .bee_dead_sound = NULL,
      .frog_sound = NULL,
      .frog_dead_sound = NULL,
      .doom_guy_sound = NULL,
      .doom_guy_dead_sound = NULL,

      // interface
      .mute_button_rect = {0, 0, 0, 0},
      .music_icon = NULL,
      .music_mute_icon = NULL,
      .paused_button_rect = {0, 0, 0, 0},
      .paused_icon = NULL,

      // autres
      .keystate = SDL_GetKeyboardState(NULL),
      .outer_rect = { 0, 0, SCREEN_WIDTH, SCREEN_HEIGHT },  // rectangle pour le contour de la fenêtre entière
    };

    sdl_is_running = true;  // pour savoir si le jeu est en cours d'exécution

    
    if (sdl_initialize(&game)) {
      sdl_is_running = false;  // mettre à false pour indiquer que le jeu n'est plus en cours d'exécution
    }
    if (load_media(&game)) {
      sdl_is_running = false;
    }

    int clock_animation = 0;  // pour l'animation du sprite principal
    int clock_sprite = 0;  // pour deplacement des obstacles dynamiques
    int background_speed = 4;  // pour le défilement de l'arrière plan
    int clock_line[GS_HEIGHT] = {clock_sprite% background_speed, clock_sprite% background_speed, clock_sprite% background_speed, clock_sprite% background_speed, clock_sprite% background_speed, clock_sprite% background_speed, clock_sprite% background_speed, clock_sprite% background_speed, clock_sprite% background_speed, clock_sprite% background_speed};
    int train_exit_pos_line[GS_HEIGHT] = {0};  // pour la position de sortie des trains
    SaveRectList save_exit_rects[GS_HEIGHT];  // pour la position de sortie des voitures
    int *tiles = conversion(game_state);  // conversion du game_state en matrice de nombres
    
    initialization(&game);  // réinitialisation des variables
    bool space = false;  // pour savoir si on a appuyé sur espace
    bool doom = false;  // pour savoir si on a appuyé sur le bouton doom
    bool reset = true;  // pour savoir si on doit reset
    int cotcotcot = 0;  // pour le son de cotcotcot
    int smooth_velocity = 0;  // pour l'ajustement de la vitesse

    int coin_collected = 0;  // pour le nombre de pièces collectées
    bool skin_menu = false;  // pour savoir si on doit afficher le menu des skins
    bool main_menu = true;
    int chosen = 0;
    char ch;
    int ai = 0; // pour savoir si l'IA est activée ou pas
    char p_matrix[MATRIX_HEIGHT_ACCESS][MATRIX_WIDTH_ACCESS];
    int converted_i;

    bool state_music_menu = false;  // pour savoir si on doit jouer la musique du menu
    bool state_music_skin_menu = false;  // pour savoir si on doit jouer la musique du menu des skins
    int pos_souris = -1;  // pour savoir sur quel bouton est la souris 
    int mouseX;
    int mouseY;
    SDL_GetMouseState(&mouseX, &mouseY);

    // Boucle principale du jeu
    while (sdl_is_running) {
      //_______________________________
      // -------------Menus------------
      //_______________________________
      if (main_menu){
        initialize_menu(&game);

        // musique
        if (!state_music_menu) {
          Mix_HaltMusic();  // on arrête la musique de fond
          if (!mute){
            play_music(game.menu_music);  // jouer la musique du menu
            state_music_menu = true;  // mettre à jour le statut de la musique
          }
        }

        SDL_Event event;
        while(SDL_PollEvent(&event)) {  
            switch (event.type) {
              case SDL_QUIT:  // action de fermer la fenêtre
                sdl_is_running = false;
              
              case SDL_KEYDOWN:  // action de presser une touche
                switch (event.key.keysym.scancode) {
                  case SDL_SCANCODE_RIGHT:
                  pos_souris = (pos_souris+1)%SIZE_SHOP;
                  break;
                case SDL_SCANCODE_LEFT:
                  pos_souris = (SIZE_SHOP+pos_souris-1)%SIZE_SHOP;
                  break;
                
                case SDL_SCANCODE_ESCAPE:
                  sdl_is_running = false;
                  break;
                case SDL_SCANCODE_RETURN:
                  if (pos_souris == 0) {  // nouvelle partie
                    main_menu = false;
                    game_running = true;
                    doom = false;
                    reset = true;  // pour réinitialiser le jeu
                  }
                  else if (pos_souris == 1) {  // fais moi mal
                    doom = true;
                    main_menu = false;
                    game_running = true;
                    reset = true;  // pour réinitialiser le jeu
                  }
                  else if (pos_souris == 2) {  // skin menu
                    skin_menu = true;
                    main_menu = false;
                    state_music_menu = false;
                  }
                default:
                  break;
                }
                break;
              case SDL_MOUSEMOTION:
                // Mettre à jour la position de la souris
                mouseX = event.motion.x;
                mouseY = event.motion.y;
                // Vérifier si la souris est sur un bouton
                if (mouseX >= game.nouvelle_partie_rect.x && mouseX <= game.nouvelle_partie_rect.x + game.nouvelle_partie_rect.w &&
                    mouseY >= game.nouvelle_partie_rect.y && mouseY <= game.nouvelle_partie_rect.y + game.nouvelle_partie_rect.h) {
                  pos_souris = 0;
                }
                else if (mouseX >= game.fais_moi_mal_rect.x && mouseX <= game.fais_moi_mal_rect.x + game.fais_moi_mal_rect.w &&
                    mouseY >= game.fais_moi_mal_rect.y && mouseY <= game.fais_moi_mal_rect.y + game.fais_moi_mal_rect.h) {
                  pos_souris = 1;
                } 
                else if (mouseX >= game.skin_menu_button_rect.x && mouseX <= game.skin_menu_button_rect.x + game.skin_menu_button_rect.w &&
                    mouseY >= game.skin_menu_button_rect.y && mouseY <= game.skin_menu_button_rect.y + game.skin_menu_button_rect.h) {
                  pos_souris = 2;
                } 
              case SDL_MOUSEBUTTONDOWN:
                if (event.button.button == SDL_BUTTON_LEFT) {
                  int mx = event.button.x;
                  int my = event.button.y;
                  // Vérifier si le clic est dans la zone du bouton
                  if (mx >= game.nouvelle_partie_rect.x && mx <= game.nouvelle_partie_rect.x + game.nouvelle_partie_rect.w &&
                    my >= game.nouvelle_partie_rect.y && my <= game.nouvelle_partie_rect.y + game.nouvelle_partie_rect.h) {
                    main_menu = false;
                    game_running = true;
                    doom = false;
                    reset = true;  // pour réinitialiser le jeu
                  }
                  if (mx >= game.music_rect.x && mx <= game.music_rect.x + game.music_rect.w &&
                    my >= game.music_rect.y && my <= game.music_rect.y + game.music_rect.h) {
                    // Couper la musique
                    if (!Mix_PausedMusic()) {
                        Mix_PauseMusic();
                        mute = true;
                    } else {
                        Mix_ResumeMusic();
                        mute = false;
                    }
                  }
                  if (mx >= game.fais_moi_mal_rect.x && mx <= game.fais_moi_mal_rect.x + game.fais_moi_mal_rect.w &&
                    my >= game.fais_moi_mal_rect.y && my <= game.fais_moi_mal_rect.y + game.fais_moi_mal_rect.h) {
                    doom = true;

                    main_menu = false;
                    game_running = true;
                    reset = true;  // pour réinitialiser le jeu
                  }
                  if (mx >= game.skin_menu_button_rect.x && mx <= game.skin_menu_button_rect.x + game.skin_menu_button_rect.w &&
                    my >= game.skin_menu_button_rect.y && my <= game.skin_menu_button_rect.y + game.skin_menu_button_rect.h) {
                    skin_menu = true;
                    main_menu = false;
                    state_music_menu = false;
                  }
                  if (mx >= game.ia_rect.x && mx <= game.ia_rect.x + game.ia_rect.w &&
                    my >= game.ia_rect.y && my <= game.ia_rect.y + game.ia_rect.h) {
                    if (ai) {
                      ai = 0;  // IA activée
                    } else {
                      ai = 1;  // IA désactivée
                    }
                  }
                break;
              default:
              break;
            }
          }
        }
        if (!sdl_is_running) {
          break;  // sortir de la boucle principale si le jeu n'est plus en cours d'exécution
        }
        render_main_menu(&game, mute, doom, pos_souris, ai);
      }
      else if(skin_menu){
        initialize_skin_menu(&game);
        // musique
        if (!state_music_skin_menu) {
          Mix_HaltMusic();  // on arrête la musique de fond
          if (!mute){
            play_music(game.skin_menu_music);  // jouer la musique du menu des skins
            state_music_skin_menu = true;  // mettre à jour le statut de la musique
          }
        }
        SDL_Event event;
        while(SDL_PollEvent(&event)) {  
          switch (event.type){
            case SDL_QUIT:  // action de fermer la fenêtre
              sdl_is_running = false;
            
            case SDL_KEYDOWN:  // action de presser une touche
              switch (event.key.keysym.scancode) {
                case SDL_SCANCODE_ESCAPE:
                  sdl_is_running = false;
                  break;
                
                case SDL_SCANCODE_RIGHT:
                  chosen = (chosen+1)%(AMOUNT_OF_SKIN_SDL);
                  break;
                case SDL_SCANCODE_LEFT:
                  chosen = (AMOUNT_OF_SKIN_SDL + chosen -1)%(AMOUNT_OF_SKIN_SDL);
                  break;
                case SDL_SCANCODE_UP:
                  chosen = (AMOUNT_OF_SKIN_SDL + chosen - SIZE_SHOP)%(AMOUNT_OF_SKIN_SDL);  // on remonte au premier bouton
                  break;
                case SDL_SCANCODE_DOWN:
                  chosen = (chosen + SIZE_SHOP)%(AMOUNT_OF_SKIN_SDL);  // on descend au bouton suivant
                  break;
                case SDL_SCANCODE_RETURN:
                  test_unlock_skin(&game, chosen);  // on teste si le skin est débloqué
                  main_menu = true;
                  skin_menu = false;
                  state_music_skin_menu = false;  // on arrête la musique du menu des skins
                default:
                  break;
                }
              break;
            case SDL_MOUSEBUTTONDOWN:
              if (event.button.button == SDL_BUTTON_LEFT) {
                int mx = event.button.x;
                int my = event.button.y;
                // Vérifier si le clic est dans la zone du bouton
                for (int i = 0; i < AMOUNT_OF_SKIN_SDL; i++) {
                  if (mx >= game.skin_rects[i].x && mx <= game.skin_rects[i].x + game.skin_rects[i].w &&
                      my >= game.skin_rects[i].y && my <= game.skin_rects[i].y + game.skin_rects[i].h) {
                    chosen = i;
                    test_unlock_skin(&game, chosen);
                }
              }
              if (mx >= game.home_menu_icon_rect.x && mx <= game.home_menu_icon_rect.x + game.home_menu_icon_rect.w &&
                my >= game.home_menu_icon_rect.y && my <= game.home_menu_icon_rect.y + game.home_menu_icon_rect.h) {
                // Couper la musique
                skin_menu = false;
                state_music_skin_menu = false;  // on arrête la musique du menu des skins
                main_menu = true;
              }
              break;
            }
            break;
          default:
            break;
          }
        }
        if (!sdl_is_running) {
          break;  // sortir de la boucle principale si le jeu n'est plus en cours d'exécution
        }
        render_skin_menu(&game, chosen);
      }

      // ___________________________________________________
      // __________GESTION PRINCIPALE DU JEU________________
      // ___________________________________________________
      else {
        initialize_interface(&game);  // initialisation de l'interface
        state_music_menu = false;
      // ___________________________________________________
      // __________1) Gestion des évènements________________
      // ___________________________________________________
        SDL_Event event;
        while(SDL_PollEvent(&event)) {
          switch (event.type) {
            case SDL_QUIT:  // action de fermer la fenêtre
              sdl_is_running = false;
            
            case SDL_KEYDOWN:  // action de presser une touche
                switch (event.key.keysym.scancode) {
                  case SDL_SCANCODE_ESCAPE:
                    sdl_is_running = false;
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
                    change_skin(&game, SKIN_DOOM_GUY);
                  }
                }

                if (mx >= game.home_interface_icon_rect.x && mx <= game.home_interface_icon_rect.x + game.home_interface_icon_rect.w &&
                    my >= game.home_interface_icon_rect.y && my <= game.home_interface_icon_rect.y + game.home_interface_icon_rect.h) {
                    // Aller au menu principal
                    main_menu = true;
                    paused = false;  // on quitte le jeu
                    auto_save_sdl(current_score, coin_collected);
                    game_running = false; 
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
        if (!sdl_is_running) {
          break;  // sortir de la boucle principale si le jeu n'est plus en cours d'exécution
        }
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
          play_sound_transition(&game);  // son de transition
          space = false;
        }

        if (reset) {
          initialization(&game);  // réinitialisation des variables
          death = false;
          clear_coin_map(coin_map);
          current_score = 0;  // réinitialisation du score
          current_score_max = 0;  // réinitialisation du score max
          coin_collected = 0;  // réinitialisation du nombre de pièces collectées

          change_skin(&game, load_sdl(MODE_SKIN));  // changement de skin

          cotcotcot = 0;
          if (doom) {
            difficulty = 2;  // si on est en mode doom, on met la difficulté à 2
            game.velocity_default = 3;  // vitesse de défilement par défaut au maximum !
            background_speed = 2;  // vitesse des sprites au maximum !
            change_skin(&game, SKIN_DOOM_GUY);  // changement de skin pour ce mode :)
          }
          else {
            difficulty = 0;  // sinon on met la difficulté à 0
            game.velocity_default = 1;  // vitesse de défilement par défaut au minimum !
            background_speed = 4;  // vitesse des sprites au minimum !
          }

          generate_start_board(MATRIX_HEIGHT_ACCESS, GS_WIDTH, game_state, difficulty, coin_map);
          tiles = conversion(game_state);

          best_score = load_sdl(MODE_BEST_SCORE);  // chargement des données du jeu

          clock_sprite = 0;
          for(int i=0; i<GS_HEIGHT; i++){
            clock_line[i] = clock_sprite%background_speed;  // réinitialisation de l'horloge
            train_exit_pos_line[i] = 0;  // réinitialisation de la position de sortie des trains
          }
          // réinitialisation de la position de sortie des voitures
          for (int i = 0; i < GS_HEIGHT; i++) {
            save_exit_rects[i].count = 0;
            for (int j = 0; j < MATRIX_WIDTH; j++) {
                save_exit_rects[i].save[j].active = 0;
                save_exit_rects[i].save[j].id = 0;
                save_exit_rects[i].save[j].x_save = 0;
            }
          }

          Mix_HaltMusic();  // on arrête la musique du jeu et on lance la musique de menu
          if (doom) {
            change_skin(&game,SKIN_DOOM_GUY);  // changement de skin pour le mode doom
            play_music(game.doom_music);
          } else {
            play_music(game.menu_music);
          }
          game_running = true;  // pour déclencher le premier affichage...
          init = true;  // ... qui sera arrété après 1 frame
          reset = false;
        }

        // ___________________________________________________
        // __________2) Modifications des variables du jeu_____
        // ____________________________________________________
        // Vérifie si le jeu est en cours
        if (game_running) {
            if (ai && clock_sprite % AI_SPEED == 0) {  // si c'est l'IA qui joue
              create_print_game_state(GS_HEIGHT, GS_WIDTH, game_state, p_matrix);
              follow_sdl_display(game_state, p_matrix);
              converted_i = game.y_offset*60/TILE_MOD_HEIGHT;
              ch = sdl_minimax(game_state, x, y, MAX_DEPTH, clock_sprite, background_speed, current_score, best_score, p_matrix, converted_i, difficulty, doom);
            }
            else {
              ch = 'o'; // caractère pas utilisé pour quoi que ce soit
            }
            check_if_move(&game, game_state, ai, ch);  // vérifie si le personnage doit/peut bouger (input clavier)
         
            // gestion de la difficulté
            if (current_score_max > STAGE_DIFFICULTY_HARD && !doom) {
              difficulty = 2;
              if (cotcotcot == 1) {
                play_sound_transition(&game);
                cotcotcot = 2;
                background_speed = 2;
              }
            }
            else if (current_score_max > STAGE_DIFFICULTY_MEDIUM && !doom) {
              difficulty = 1;
              if (cotcotcot == 0) {
                play_sound_transition(&game);
                cotcotcot = 1;
                background_speed = 3;
              }
            }
            
            // gestion de la vitesse de défilement
            if (x < 3) {
                // Vitesse maximale pour éviter que le joueur ne sorte de la carte
                float max_velocity = 1.2 * MATRIX_HEIGHT_ACCESS + (game.velocity_default - 1);
                game.velocity = fmin(max_velocity, 1.5 * MATRIX_HEIGHT_ACCESS - x + (game.velocity_default - 1));
                smooth_velocity = 0;
            } else if (x < 5) {
                int cible = 2 + game.velocity_default;
                if (game.velocity > cible) {
                    if (smooth_velocity >= SMOOTHING_VEL) {
                        game.velocity -= 0.5;
                        smooth_velocity = 0;
                    } else {
                        smooth_velocity++;
                    }
                } else {
                    game.velocity = cible;
                }
            } else {
                if (game.velocity > game.velocity_default) {
                    if (smooth_velocity >= SMOOTHING_VEL) {
                        game.velocity -= 0.5;
                        smooth_velocity = 0;
                    } else {
                        smooth_velocity++;
                    }
                } else {
                    game.velocity = game.velocity_default;
                }
            }

            // gestion meilleur score et score max actuel
            if (current_score > current_score_max) {
                current_score_max = current_score;
            }
            if (current_score > best_score) {
                best_score = current_score;
            }

            // gestion des pièces collectées
            if (coin_map[x][y]==1){
              coin_collected++;
              play_sound(game.coin_sound);
              coin_map[x][y]=0;
            }

            // sprites dynamiques et horloge
            increase_clock(clock_line, &clock_sprite); // incrémentation de l'horloge
            if (clock_sprite % background_speed == 0){ 
              update_game_state(MATRIX_HEIGHT_ACCESS, GS_WIDTH, game_state);
              player_on_trunk_SDL(&game, MATRIX_HEIGHT_ACCESS, GS_WIDTH, game_state, clock_line, background_speed);

            }
            
            // ___________________________________________________
            // __________3) Gestion de l'affichage + collisions___
            // ___________________________________________________
            SDL_RenderClear(game.renderer);  // efface ce qui a été appliqué----       
            adapt_main_sprite_display(&game);
            render_ground(&game, tiles, game.y_offset, game.x_offset);  // affiche le sol
            
            render_sprites_and_collide(&game, tiles, game.y_offset, game.x_offset, game_state, clock_line, train_exit_pos_line, save_exit_rects, background_speed, coin_map);  // affiche les sprites et regarde les collisions avec ceux-ci
            
            adapt_main_sprite_collision_after_display(&game);  // adapte le rectangle de collision du sprite principal
            check_collision_window(&game);  // vérifie si le sprite principal est en dehors de la fenêtre   

            // affichage de l'interface
            render_interface(&game, current_score_max, best_score, doom);

            SDL_RenderPresent(game.renderer);  // affiche ce qui a été appliqué ----
    
            SDL_Delay(FPS_WAIT);

            // _______________________________________________________
            // _4) Gestion du défilement de la carte et des animations_
            // ________________________________________________________
            // Sons
            train_sounds(&game, game_state);  // vérifie si le train doit faire du bruit

            if (game.dead) {  // vérifie l'état du personnage (mort ou pas)
                death = true;
                // son de mort
                play_sound_dead(&game);
            }

            // Animation du sprite principal
            if (game.ind_sprite_animation > 0) {  // si une animation est en cours
              clock_animation++;
            }
            if (clock_animation >= COOLDOWN_ANIMATION) {  // si le temps d'animation est écoulé
              clock_animation = 0;
              game.ind_sprite_animation++;
              if (game.ind_sprite_animation >= game.current_ind_max_animation) {  // si l'animation est finie
                  game.ind_sprite_animation = 0;  // on remet l'animation à 0 (fin)
              }
            }

            // Incrémente le décalage vertical en fonction des pixels déjà parcourus vers le bas
            game.y_offset += game.velocity;
            game.counter_offset_y += game.velocity;
            if (ROTATION_GROUND != 0.0) {  // décalage horizontal que si il y a une rotation
                while(game.counter_offset_y >= MAGIC_COOLDOWN) {
                  game.x_offset -= 1;  // décalage horizontal
                  game.counter_offset_y = game.counter_offset_y - MAGIC_COOLDOWN;
                }
            }
        
            if (game.y_offset >= TILE_MOD_HEIGHT) {  // on passe les lignes et on remonte le ground tile
                game.y_offset = 0;
                game.x_offset = 0;

                // si on va changer de difficulté, on génère que des lignes statiques pour la transition
                bool static_mode = false;
                if (abs(current_score - STAGE_DIFFICULTY_MEDIUM) <= GAP_LINES_BETWEEN_STAGE || abs(current_score - STAGE_DIFFICULTY_HARD) <= GAP_LINES_BETWEEN_STAGE) {
                  if (doom) {
                    static_mode = false;  // on génère des lignes dynamiques car il n'y a pas le changement de difficulté
                  } else {
                    static_mode = true;  // on génère des lignes statiques
                  }
                }

                // Recrée le sol avec une nouvelle matrice
                move_window(MATRIX_HEIGHT_ACCESS, GS_WIDTH, game_state, difficulty, coin_map, static_mode);  // on déplace la fenêtre
                game.target_x ++;  // on incrémente la position cible sinon le sprite se déplacera de 2 cases
                switch_clocks(clock_line, clock_sprite, background_speed);  // on adapte les matrices pour que chaque ligne corresponde à la ligne réellement suivie
                switch_lines(train_exit_pos_line, save_exit_rects);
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

          auto_save_sdl(best_score, coin_collected);
          coin_collected = 0;  // on réinitialise le nombre de pièces collectées

          Mix_PauseMusic();
      }

        // Affichage du texte de mort
        if (death) {
          SDL_RenderCopy(game.renderer, game.death_text_image, NULL, &game.death_rect);           
          game_running = false;

          auto_save_sdl(best_score, coin_collected);
          coin_collected = 0;  // on réinitialise le nombre de pièces collectées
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
    // fin de la boucle principale du jeu, on revient au menu principal
    game_cleanup(&game);
    goto START;
  }
  return 0;
}

