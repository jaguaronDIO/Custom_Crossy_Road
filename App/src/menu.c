#include "menu.h"
#include "array.h"
#include "main_sdl.h"
#include "main_aux.h"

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
    int start_y = (rows - logo_lines) / 2 -7 ;

    for (int i = 0; i < logo_lines; i++) {
        int x = (cols - strlen(POULE[i])) / 2;
        mvprintw(start_y + i, x, "%s", POULE[i]);
    }

    mvprintw(start_y + logo_lines + 1, (cols - 40) / 2, "☠️  Vous êtes mort ! Votre score : %d ☠️", current_score);
    mvprintw(start_y + logo_lines + 3, (cols - 30) / 2, "❌ Appuyez sur 'x' pour quitter ❌");
    mvprintw(start_y + logo_lines + 4, (cols - 45) / 2, "🎮 Appuyez sur 'r' pour retourner au menu de sélection 🎮");
    mvprintw(start_y + logo_lines + 5, (cols - 40) / 2, "🔁 Appuyez sur 'ESPACE' pour relancer une partie 🔁");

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

int print_start_menu(int* coins, int possessed_skin[AMOUNT_OF_SKIN], int* best_score) {
    int ch;
    int mode_selection = 0;  // 0 = Humain, 1 = IA
    int skin_selection = 0;  // 0 = Skin 1, 1 = Skin 2, 2 = Skin 3
    int selection_type = 0;  // 0 = mode, 1 = skin

    char* modes[] = { "Joueur Humain", "IA" };
    char* skins[] = { "🐔", "🦑", "🦐", "🦎", "🐠"};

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

        int start_y = (rows - (logo_height + 10)) / 2 -7 ;


        for (int i = 0; i < logo_height; i++) {
            int len = strlen(LOGO[i]);
            int x = (cols - len) / 2;
            mvprintw(start_y + i, x, "%s", LOGO[i]);
        }

                      
        char* line1 = "Utilisez ← → pour changer l'option, ↑ ↓ pour basculer entre mode et skin";
        char* line2 = "🎮 Appuyez sur ESPACE pour valider 🎮";
        char* line3 = "🏪 Appuyez sur 'b' pour la boutique 🏪";
        char* line4 = "★ Appuyez sur 'r' pour revenir au choix du support ★";
        char* line5 = "❌ Appuyez sur 'x' pour quitter ❌";
        char* line6 = "Meilleur score  :  ";

        mvprintw(start_y + logo_height + 4, (cols - strlen(line1)) / 2, "%s", line1);
        mvprintw(start_y + logo_height + 5, (cols - strlen(line2)) / 2, "%s", line2);
        mvprintw(start_y + logo_height + 6, (cols - strlen(line3)) / 2, "%s", line3);
        mvprintw(start_y + logo_height + 7, (cols - strlen(line4)) / 2, "%s", line4);
        mvprintw(start_y + logo_height + 8, (cols - strlen(line5)) / 2, "%s", line5);
        mvprintw(start_y + logo_height + 9, (cols - strlen(line6)) / 2, "%s%d", line6, *best_score);


        char coin_line[100];
        snprintf(coin_line, sizeof(coin_line), "💰 Pièces possédées : %d", *coins);        
        mvprintw(start_y + logo_height + 10, (cols - strlen(coin_line)) / 2, "%s", coin_line);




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
            if (i < 1) strcat(mode_line, "   "); 
        }
        if (selection_type == 0) attron(A_REVERSE);
        mvprintw(start_y + logo_height + 12, (cols - strlen(mode_line)) / 2, "%s", mode_line);
        if (selection_type == 0) attroff(A_REVERSE);

        // Affichage skins avec espacement fixe
        int skin_slot_width = 9;  
        char skin_line[AMOUNT_OF_SKIN * (skin_slot_width + 2) + 1];
        skin_line[0] = '\0';

        for (int i = 0; i < AMOUNT_OF_SKIN; i++) {
            char buffer[20];
            if (possessed_skin[i]) {
                if (skin_selection == i) {
                    snprintf(buffer, sizeof(buffer), ">> %-3s <<", skins[i]);  
                } else {
                    snprintf(buffer, sizeof(buffer), "   %-3s   ", skins[i]);
                }
            } else {
                snprintf(buffer, sizeof(buffer), "   🔒   ");
            }
            strcat(skin_line, buffer);
            strcat(skin_line, " ");  
        }

        if (selection_type == 1) attron(A_REVERSE);
        mvprintw(start_y + logo_height + 14, (cols - strlen(skin_line)) / 2, "%s", skin_line);
        if (selection_type == 1) attroff(A_REVERSE);



        refresh();
        ch = getch();

        if (ch == KEY_LEFT) {
            if (selection_type == 0) {
                mode_selection = 1 - mode_selection;
            } else if (selection_type == 1) {
                do {
                    skin_selection = ((skin_selection - 1)+AMOUNT_OF_SKIN) % AMOUNT_OF_SKIN;
                } while (!possessed_skin[skin_selection]);
            }
        } else if (ch == KEY_RIGHT) {
            if (selection_type == 0) {
                mode_selection = 1 - mode_selection;
            } else if (selection_type == 1) {
                do {
                    skin_selection = (skin_selection + 1) % AMOUNT_OF_SKIN;
                } while (!possessed_skin[skin_selection]);
            }
        }
        else if (ch == KEY_UP || ch == KEY_DOWN) {
            selection_type = 1 - selection_type; 
        } else if (ch == ' ') {
            return skin_selection * 10 + mode_selection;
        } else if (ch == 'x') {
            leave_game();
            exit(0);
        } else if (ch == 'r') {
            return 1000;                // retour au menu de sélection
        } else if (ch == 'b') {
            print_shop_menu(coins, possessed_skin,best_score);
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
    int start_y = (rows - logo_lines) / 2 -7;

    for (int i = 0; i < logo_lines; i++) {
        int x = (cols - strlen(WAITING_LOGO[i])) / 2;
        mvprintw(start_y + i, x, "%s", WAITING_LOGO[i]);
    }


    const char* msg1 = "🔁 Jeu en pause. Appuyez sur 'ESPACE' pour reprendre la partie 🔁";
    const char* msg2 = "❌ Appuyez sur 'x' pour quitter ❌";
    const char* msg3 = "★ Appuyez sur 'r' pour retourner au menu de sélection ★";

    mvprintw(start_y + logo_lines + 5, (cols - strlen(msg1)) / 2, "%s", msg1);
    mvprintw(start_y + logo_lines + 6, (cols - strlen(msg2)) / 2, "%s", msg2);
    mvprintw(start_y + logo_lines + 7, (cols - strlen(msg3)) / 2, "%s", msg3);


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

        int logo_height = 34;
        int text_block_height = 7;
        int total_height = logo_height + text_block_height;
        int start_y = (rows - total_height) / 2;

        for (int i = 0; i < logo_height; i++) {
            int len = strlen(LOGO[i]);
            int x = (cols - len) / 2;
            mvprintw(start_y + i, x, "%s", LOGO[i]);
        }

        char* line1 = "====== Sélection du mode de jeu ======";
        char* line2 = "Utilisez les flèches ← → pour changer de mode";
        char* line3 = "Appuyez sur ESPACE pour valider, ou 'x' pour quitter";

        mvprintw(start_y + logo_height + 1, (cols - strlen(line1)) / 2, "%s", line1);
        mvprintw(start_y + logo_height + 3, (cols - strlen(line2)) / 2, "%s", line2);
        mvprintw(start_y + logo_height + 4, (cols - strlen(line3)) / 2, "%s", line3);


        // sélection des modes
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
            leave_game();
            exit(0);
        }
    }

    clear();
    refresh();
    return mode_sdl;
}

int print_shop_menu(int* coins, int possessed_skin[AMOUNT_OF_SKIN],int* best_score) {
    int skin_selection = 0;
    int ch;

    char* skins[] = { "Skin 1 🐔", "Skin 2 🦑", "Skin 3 🦐", "Skin 4 🦎", "Skin 5 🐠"};
    int skin_prices[] = { 0, 1, 2, 3, 4};

    keypad(stdscr, TRUE);
    noecho();
    curs_set(0);
    clear();

    while (1) {
        refresh();
        int rows, cols;
        getmaxyx(stdscr, rows, cols);

        char* header = "===== Boutique des Skins =====";
        char coin_line[50];
        char* pieces_dispo = "🪙 Pièces disponibles : 3 🪙";

        mvprintw(4, (cols - strlen(header)) / 2, "%s", header);
        mvprintw(5, (cols - strlen(coin_line)) / 2, "%s", coin_line);
        mvprintw(6, (cols - strlen(pieces_dispo)+6) / 2,"🪙 Pièces disponibles : %d 🪙", *coins);


        // Affichage des skins
        for (int i = 0; i < AMOUNT_OF_SKIN; i++) {
            int y = 9 + i * 4;
            char line[100];
            if (possessed_skin[i]) {
                snprintf(line, sizeof(line), "%s  | Déjà acheté", skins[i]);
            } else {
                snprintf(line, sizeof(line), "%s  | Prix : %d", skins[i], skin_prices[i]);
            }

            char line_with_cursor[120];
            if (i == skin_selection) {
                snprintf(line_with_cursor, sizeof(line_with_cursor), ">> %s <<", line);
            } else {
                snprintf(line_with_cursor, sizeof(line_with_cursor), "%s", line);
            }

            int x = (cols - strlen(line_with_cursor)) / 2;
            mvprintw(y, 0, "%*s", cols, " "); 
            mvprintw(y, x, "%s", line_with_cursor);
        }

        // Instructions
        char* instruction = "↑ ↓ pour naviguer | ESPACE pour acheter | x pour quitter la boutique";
        mvprintw(rows - 2, (cols - strlen(instruction)) / 2, "%s", instruction);

        ch = getch();

        if (ch == KEY_UP) {
            skin_selection = ((skin_selection -1 )+AMOUNT_OF_SKIN) % AMOUNT_OF_SKIN;
        } else if (ch == KEY_DOWN) {
            skin_selection = (skin_selection + 1) % AMOUNT_OF_SKIN;


        } else if (ch == ' ') {
            if (possessed_skin[skin_selection]) {
                char* msg = "Vous possédez déjà ce skin !";
                mvprintw(rows - 4, (cols - strlen(msg)) / 2, "%s", msg);
                refresh();
                napms(1000);
            } else if (*coins >= skin_prices[skin_selection]) {
                *coins -= skin_prices[skin_selection];
                possessed_skin[skin_selection] = 1;
                save_data("log.txt", coins, possessed_skin,best_score);

                char* msg = "Skin débloqué avec succès !";
                mvprintw(rows - 4, (cols - strlen(msg)) / 2, "%s", msg);
                refresh();
                napms(1000);
            } else {
                char* error = "Pas assez de pièces !";
                mvprintw(rows - 4, (cols - strlen(error)) / 2, "%s", error);
                refresh();
                napms(1000);
            }
        } else if (ch == 'x') {
            save_data("log.txt", coins, possessed_skin,best_score);
            break;  
        }
    }
    clear();
    return -1;
}

