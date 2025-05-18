#include "main_sdl.h"
#include "menu_sdl.h"

void initialize_menu(struct Game *game){
    // rectangles de texte
    game->title_rect.x = SCREEN_WIDTH / 2 - game->title_rect.w / 2  + OFFSET_ROAD_MENU; // centrer le texte (affichage initial)
    game->title_rect.y = SCREEN_HEIGHT / 4 - game->title_rect.h / 2 - OFFSET_ROAD_MENU;

    game->nouvelle_partie_rect.h = BUTTON_MENU_HEIGHT ;
    game->nouvelle_partie_rect.w = BUTTON_MENU_WIDTH;
    game->nouvelle_partie_rect.x = BUTTON_MENU_X;  // centrer le texte (affichage initial)
    game->nouvelle_partie_rect.y = BUTTON_MENU_Y_TOP;
    
    game->music_rect.x = game->nouvelle_partie_rect.x + BUTTON_MENU_WIDTH + DECALAGE;
    game->music_rect.y = BUTTON_MENU_Y_BOTTOM;
    game->music_rect.h = BUTTON_MENU_HEIGHT;
    game->music_rect.w = BUTTON_MENU_WIDTH;

    game->fais_moi_mal_rect.x = game->music_rect.x + BUTTON_MENU_WIDTH + DECALAGE;
    game->fais_moi_mal_rect.y = BUTTON_MENU_Y_TOP;
    game->fais_moi_mal_rect.h = BUTTON_MENU_HEIGHT;
    game->fais_moi_mal_rect.w = BUTTON_MENU_WIDTH;

    game->skin_menu_button_rect.x = game->fais_moi_mal_rect.x + BUTTON_MENU_WIDTH + DECALAGE;
    game->skin_menu_button_rect.y = BUTTON_MENU_Y_BOTTOM;
    game->skin_menu_button_rect.h = BUTTON_MENU_HEIGHT;
    game->skin_menu_button_rect.w = BUTTON_MENU_WIDTH;
    
    }

void initialize_skin_menu(struct Game *game){

    game->title_rect.x = SCREEN_WIDTH / 2 - game->title_rect.w / 2;  // centrer le texte (affichage initial)
    game->title_rect.y = SCREEN_HEIGHT / 6 - game->title_rect.h/2;

    game->home_menu_icon_rect.x = game->title_rect.x + game->title_rect.w +  2*BUTTON_SIZE + 10;
    game->home_menu_icon_rect.y = game->title_rect.y + BUTTON_SIZE;
    game->home_menu_icon_rect.h = BUTTON_SIZE*2;
    game->home_menu_icon_rect.w = BUTTON_SIZE*2;

    game->tableau1_rect.h = CADRE_HEIGHT;
    game->tableau1_rect.w = CADRE_WIDTH;
    game->tableau2_rect.h = CADRE_HEIGHT;
    game->tableau2_rect.w = CADRE_WIDTH;
    game->tableau3_rect.h = CADRE_HEIGHT;
    game->tableau3_rect.w = CADRE_WIDTH;
    game->tableau1_rect.x = SCREEN_WIDTH / 2 -  (3*CADRE_WIDTH + 2*DECALAGE_CADRE)/2   ;  // centrer le texte (affichage initial)
    game->tableau1_rect.y = SCREEN_HEIGHT / 2 - game->tableau1_rect.h / 2;
    game->tableau2_rect.x = game->tableau1_rect.x + CADRE_WIDTH + DECALAGE_CADRE;  // centrer le texte (affichage initial)
    game->tableau2_rect.y = SCREEN_HEIGHT / 2 - game->tableau2_rect.h / 2;
    game->tableau3_rect.x = game->tableau2_rect.x + CADRE_WIDTH + DECALAGE_CADRE;  // centrer le texte (affichage initial)
    game->tableau3_rect.y = SCREEN_HEIGHT / 2 - game->tableau3_rect.h / 2;

    game->skin1_rect.x = game->tableau1_rect.x + DECALAGE_CADRE;
    game->skin1_rect.y = game->tableau1_rect.y + DECALAGE_CADRE;
    game->skin1_rect.h = CADRE_HEIGHT - 2*DECALAGE_CADRE;
    game->skin1_rect.w = CADRE_WIDTH - 2*DECALAGE_CADRE;

    game->skin2_rect.x = game->tableau2_rect.x + DECALAGE_CADRE;
    game->skin2_rect.y = game->tableau2_rect.y + DECALAGE_CADRE;
    game->skin2_rect.h = CADRE_HEIGHT - 2*DECALAGE_CADRE;
    game->skin2_rect.w = CADRE_WIDTH - 2*DECALAGE_CADRE;

    game->skin3_rect.x = game->tableau3_rect.x + DECALAGE_CADRE;
    game->skin3_rect.y = game->tableau3_rect.y + DECALAGE_CADRE;
    game->skin3_rect.h = CADRE_HEIGHT - 2*DECALAGE_CADRE;
    game->skin3_rect.w = CADRE_WIDTH - 2*DECALAGE_CADRE;
}
