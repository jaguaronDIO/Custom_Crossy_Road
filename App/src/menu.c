#include "menu.h" 

int game_over = 0; // Variable globale pour indiquer si le jeu doit se terminer
int exit_game = 0; // Variable globale pour indiquer si le programme doit se terminer
int start_game = 0; // Variable globale pour indiquer si le jeu a commencé
int paused = 0; // 0 = jeu en cours, 1 = jeu en pause




char print_death_screen(int best_score, int current_score, int start_game) {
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

    int rows, cols;
    getmaxyx(stdscr, rows, cols);

    int logo_lines = 35;
    int start_y = (rows - logo_lines) / 2;

    for (int i = 0; i < logo_lines; i++) {
        int x = (cols - strlen(POULE[i])) / 2;
        mvprintw(start_y + i, x, "%s", POULE[i]);
    }

    mvprintw(start_y + logo_lines + 1, (cols - 40) / 2, "Vous êtes mort ! Votre score : %d", best_score);
    mvprintw(start_y + logo_lines + 3, (cols - 30) / 2, "Appuyez sur 'x' pour quitter");
    mvprintw(start_y + logo_lines + 4, (cols - 45) / 2, "Appuyez sur 'r' pour retourner au menu de sélection");
    mvprintw(start_y + logo_lines + 5, (cols - 40) / 2, "Appuyez sur 'ESPACE' pour relancer une partie");

    refresh();
    flushinp();

    int ch;
    while (1) {
        ch = getch();
        if (ch == 'x' || ch == ' ' || ch == 'r') {
            return ch;
        }
    }
}
 
int print_start_menu(void) {
    int ch;
    int current_selection = 0; // 0 = Humain, 1 = IA
    char* modes[] = { "Joueur Humain", "IA" };

    char* LOGO [] = {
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
        "                                                                                  (&@@@@@@@@@@@@@#                    ",
        "                                                                                           .(@@                        ",
    };
    int logo_height = sizeof(LOGO) / sizeof(LOGO[0]);

    keypad(stdscr, TRUE);
    noecho();
    curs_set(0);

    while (1) {
        refresh();
        int rows, cols;
        getmaxyx(stdscr, rows, cols);

        int start_y = (rows - (logo_height + 8)) / 2;

        // Affichage du logo
        for (int i = 0; i < logo_height; i++) {
            int len = strlen(LOGO[i]);
            int x = (cols - len) / 2;
            mvprintw(start_y + i, x, "%s", LOGO[i]);
        }

        // Instructions
        char* line1 = "Sélectionnez le mode de jeu avec ← →";
        char* line2 = "Appuyez sur ESPACE pour démarrer";
        char* line3 = "Appuyez sur 'x' pour quitter";

        mvprintw(start_y + logo_height + 2, (cols - strlen(line1)) / 2, "%s", line1);
        mvprintw(start_y + logo_height + 3, (cols - strlen(line2)) / 2, "%s", line2);
        mvprintw(start_y + logo_height + 4, (cols - strlen(line3)) / 2, "%s", line3);

        // Sélection de mode
        char mode_line[100];
        if (current_selection == 0) {
            snprintf(mode_line, sizeof(mode_line), ">> %s <<    %s", modes[0], modes[1]);
        } else {
            snprintf(mode_line, sizeof(mode_line), "%s    >> %s <<", modes[0], modes[1]);
        }
        mvprintw(start_y + logo_height + 6, (cols - strlen(mode_line)) / 2, "%s", mode_line);

        refresh();
        ch = getch();

        if (ch == KEY_LEFT || ch == KEY_RIGHT) {
            current_selection = 1 - current_selection; // Toggle 0 <-> 1
        } else if (ch == ' ') {
            return current_selection;  // 0 = Humain, 1 = IA
        } else if (ch == 'x') {
            endwin();
            exit(0);
        }
    }
}                                                                                                 

char print_pause_menu(void) {
    clear();

    char* WAITING_LOGO[]={
        "                                           .%@@@@@@@@@@@#                                           ",
        "                                    (@@@@@@@#          ,%@@@@@@@*                                    ",
        "                                @@@@@                          ,@@@@@                                ",
        "                             @@@@                                   @@@@                             ",
        "                          @@@@                                         @@@&                         ",
        "                        @@@.                                             #@@&                       ",
        "                      &@@*                                                 %@@*                     ",
        "                     @@@                *@@@@&        ,&@@@@.                @@@                    ",
        "                    @@&                &@@@@@@@,     %@@@@@@@/                @@@                   ",
        "                   @@#                 &@@@@@@@,     %@@@@@@@/                 @@@                  ",
        "                  @@@                  &@@@@@@@,     %@@@@@@@/                  @@#                 ",
        "                  @@                   &@@@@@@@,     %@@@@@@@/                  %@@                 ",
        "                 /@@                   &@@@@@@@,     %@@@@@@@/                   @@.                ",
        "                 %@@                   &@@@@@@@,     %@@@@@@@/                   @@,                ",
        "                 /@@                   &@@@@@@@,     %@@@@@@@/                   @@.                ",
        "                  @@,                  &@@@@@@@,     %@@@@@@@/                  &@@                 ",
        "                  &@@                  &@@@@@@@,     %@@@@@@@/                  @@(                 ",
        "                   @@&                 &@@@@@@@,     %@@@@@@@/                 @@@                  ",
        "                    @@&                &@@@@@@@,     %@@@@@@@/                @@@                   ",
        "                     @@@                                                     @@&                    ",
        "                      /@@&                                                 @@@.                     ",
        "                        @@@%                                             @@@(                       ",
        "                          #@@@                                        .@@@,                         ",
        "                             @@@@                                 /@@@&                            ",
        "                                #@@@@&                         @@@@@*                               ",
        "                                     @@@@@@@@@/.     .(@@@@@@@@&                                    ",
        "                                             /&@@@@@@@%,                                              ",

    };

    int logo_lines = 27;
    int rows, cols;
    getmaxyx(stdscr, rows, cols);
    int start_y = (rows - logo_lines) / 2;

    for (int i = 0; i < logo_lines; i++) {
        int x = (cols - strlen(WAITING_LOGO[i])) / 2;
        mvprintw(start_y + i, x, "%s", WAITING_LOGO[i]);
    }

    mvprintw(start_y + logo_lines + 1, (cols - 44) / 2, "Jeu en pause. Appuyez sur 'ESPACE' pour reprendre la partie");
    mvprintw(start_y + logo_lines + 3, (cols - 30) / 2, "Appuyez sur 'x' pour quitter");
    mvprintw(start_y + logo_lines + 4, (cols - 45) / 2, "Appuyez sur 'r' pour retourner au menu de sélection");

    refresh();
    flushinp();

    int ch;
    while (1) {
        ch = getch();
        if (ch == 'x' || ch == ' ' || ch == 'r') {
            return ch;
        }
    }
}

int print_mode_menu(void) {
    int mode_sdl = 0;  // 0 = Terminal, 1 = SDL
    int ch;
                           
          
    char* LOGO [] = {
        
"                           #**********************//,,,,,,                                          ",
"                           /***********************/,,,,,,                                          ",
"                           #//*********************/,,,,,,                                          ",
"                           (&&&&&%***********&&&&&&#,,,,,,                                          ",
"                           /&&&&&%***********&&&&&&#,,,,,,                                          ",
"                      #########(/////////#########(#,,,,,,                                          ",
"                      (((((((((((((((((((((((((////(,,,,,,                                          ",
"                      (((((((((((((((((((((((((////(,,,,,,                                          ",
"                      #((((((((((((((((((((((((//(##,,,,,,                                          ",
"                      #########################(((((,,,,,,                                          ",
"                      #########################(((((,,,,,,                                          ",
"                          (*(/(################(#***,,,,******,,******,,,,,,,/                      ",
"                          #*/**###############******,,,,******,,******,,,,,,,*                      ",
"                          (****(##############******,,,,******,,******,,,,,,,,                      ",
"                          ,****/##############******,,,,******,,******,,,,,,,,                      ",
"                          .**/**##############(/**************,,******,,,,,,*                       ",
"                           **(********************************,,******,,,,(                         ",
"                           .,#********************************,,******,,/(                          ",
"                             (********************************,******/,,,(                          ",
"                             /********************************,,,,,,,,,/                            ",
"                             *********************************,,,,,,,.                               ",
"                              ********************************,,,,*                                 ",
"                              *(((/***************************,,(                                    ",
"                                              ////( .,/#((/***#/#                                  ",
"                                              ////(        *////#                                  ",
"                                              ////(        ,////#                                  ",
"                                              ////(        ,////#                                  ",
"                                              ////(        ,////#                                  ",
"                                              ////(        .////#                                  ",
"                                              /////        .////#                                  ",
"                                        *,,,,,,,,,,,**/((/,,////#                                  ",
"                                     ,//(//,,,,,,,,,,/,,,,,,,,,,,,,,,(                               ",
"                                        (*,,,,/  ,(#(///###/*,,,,,,(                                ",
"                                                       /((**/     .                                 ",
                                                                                                    
    };

    char *modes[] = { "Mode Terminal", "Mode SDL" };
    int current_selection = 0;

    keypad(stdscr, TRUE); // Active les touches spéciales
    noecho();             // Ne pas afficher les caractères tapés
    curs_set(0);          // Cacher le curseur

    while (1) {
        clear();
        int rows, cols;
        getmaxyx(stdscr, rows, cols);

        // Calcul de la position verticale de départ (centrée)
        int logo_height = 34;
        int text_block_height = 7;
        int total_height = logo_height + text_block_height;
        int start_y = (rows - total_height) / 2;

        // Affiche le logo centré
        for (int i = 0; i < logo_height; i++) {
            int len = strlen(LOGO[i]);
            int x = (cols - len) / 2;
            mvprintw(start_y + i, x, "%s", LOGO[i]);
        }

        // Textes centrés
        char* line1 = "====== Sélection du mode de jeu ======";
        char* line2 = "Utilisez les flèches ← → pour changer de mode";
        char* line3 = "Appuyez sur ESPACE pour valider, ou 'x' pour quitter";

        mvprintw(start_y + logo_height + 1, (cols - strlen(line1)) / 2, "%s", line1);
        mvprintw(start_y + logo_height + 3, (cols - strlen(line2)) / 2, "%s", line2);
        mvprintw(start_y + logo_height + 4, (cols - strlen(line3)) / 2, "%s", line3);

        // Affiche la sélection des modes
        char mode_line[100];
        if (current_selection == 0) {
            snprintf(mode_line, sizeof(mode_line), ">> %s <<    %s", modes[0], modes[1]);
        } else {
            snprintf(mode_line, sizeof(mode_line), "%s    >> %s <<", modes[0], modes[1]);
        }
        mvprintw(start_y + logo_height + 6, (cols - strlen(mode_line)) / 2, "%s", mode_line);

        refresh();
        ch = getch();

        if (ch == KEY_LEFT || ch == KEY_RIGHT) {
            current_selection = (current_selection + 1) % 2; 
        } else if (ch == ' ') {
            mode_sdl = current_selection;
            break;
        } else if (ch == 'x') {
            endwin();
            exit(0);
        }
    }

    clear();
    refresh();
    return mode_sdl;
}



