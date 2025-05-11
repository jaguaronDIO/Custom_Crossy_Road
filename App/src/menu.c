#include "menu.h"
#include "main_sdl.h"

int game_over = 0; // Variable globale pour indiquer si le jeu doit se terminer
int exit_game = 0; // Variable globale pour indiquer si le programme doit se terminer
int start_game = 0; // Variable globale pour indiquer si le jeu a commencé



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
    int mode_selection = 0;  // 0 = Humain, 1 = IA
    int skin_selection = 0;  // 0 = Skin 1, 1 = Skin 2, 2 = Skin 3
    int selection_type = 0;  // 0 = mode, 1 = skin

    char* modes[] = { "Joueur Humain", "IA" };
    char* skins[] = { "🐔", "🦑", "🦐" };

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

        int start_y = (rows - (logo_height + 10)) / 2;


        for (int i = 0; i < logo_height; i++) {
            int len = strlen(LOGO[i]);
            int x = (cols - len) / 2;
            mvprintw(start_y + i, x, "%s", LOGO[i]);
        }


        char* line1 = "Utilisez ← → pour changer l'option, ↑ ↓ pour basculer entre mode et skin";
        char* line2 = "Appuyez sur ESPACE pour valider";
        char* line3 = "Appuyez sur 'x' pour quitter";

        mvprintw(start_y + logo_height + 1, (cols - strlen(line1)) / 2, "%s", line1);
        mvprintw(start_y + logo_height + 2, (cols - strlen(line2)) / 2, "%s", line2);
        mvprintw(start_y + logo_height + 3, (cols - strlen(line3)) / 2, "%s", line3);


        // Affichage mode
        char mode_line[200] = "";
        for (int i = 0; i < 2; i++) {
            char buffer[50];
            if (mode_selection == i) {
                snprintf(buffer, sizeof(buffer), ">> %s <<", modes[i]);
            } else {
                snprintf(buffer, sizeof(buffer), "   %s   ", modes[i]);
            }
            strcat(mode_line, buffer);
            if (i < 1) strcat(mode_line, "   "); // Espace entre les deux
        }
        if (selection_type == 0) attron(A_REVERSE);
        mvprintw(start_y + logo_height + 5, (cols - strlen(mode_line)) / 2, "%s", mode_line);
        if (selection_type == 0) attroff(A_REVERSE);

        // Affichage skins
        char skin_line[200] = "";
        for (int i = 0; i < 3; i++) {
            char buffer[50];
            if (skin_selection == i) {
                snprintf(buffer, sizeof(buffer), ">> %s <<", skins[i]);
            } else {
                snprintf(buffer, sizeof(buffer), "   %s   ", skins[i]);
            }
            strcat(skin_line, buffer);
            if (i < 2) strcat(skin_line, "   "); // Espace entre les skins
        }
        if (selection_type == 1) attron(A_REVERSE);
        mvprintw(start_y + logo_height + 7, (cols - strlen(skin_line)) / 2, "%s", skin_line);
        if (selection_type == 1) attroff(A_REVERSE);


        refresh();
        ch = getch();

        if (ch == KEY_LEFT) {
            if (selection_type == 0) {
                mode_selection = 1 - mode_selection;
            } else if (selection_type == 1) {
                skin_selection = (skin_selection + 2) % 3; 
            }
        } else if (ch == KEY_RIGHT) {
            if (selection_type == 0) {
                mode_selection = 1 - mode_selection;
            } else if (selection_type == 1) {
                skin_selection = (skin_selection + 1) % 3; 
            }
        } else if (ch == KEY_UP || ch == KEY_DOWN) {
            selection_type = 1 - selection_type; 
        } else if (ch == ' ') {
            return skin_selection * 10 + mode_selection;
        } else if (ch == 'x') {
            endwin();
            exit(0);
        } else if (ch == 'r') {
            return 1000;                // retour au menu de sélection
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
        refresh();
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



