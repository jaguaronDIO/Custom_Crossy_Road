#include "main_sdl.h"
#include "menu.h"
#include <SDL2/SDL_render.h>
#include <string.h>
#include "menu_sdl.h"
#include "main_aux.h"

void initialize_menu(struct Game *game){
    // rectangles de texte
    game->title_rect.x = SCREEN_WIDTH / 2 - game->title_rect.w / 2  + OFFSET_ROAD_MENU; // centrer le texte (affichage initial)
    game->title_rect.y = SCREEN_HEIGHT / 4 - game->title_rect.h / 2 - OFFSET_ROAD_MENU;

    game->nouvelle_partie_rect.h = BUTTON_MENU_HEIGHT ;
    game->nouvelle_partie_rect.w = BUTTON_MENU_WIDTH;
    game->nouvelle_partie_rect.x = BUTTON_MENU_X;  // centrer le texte (affichage initial)
    game->nouvelle_partie_rect.y = BUTTON_MENU_Y_TOP;


    game->skin_menu_button_rect.x = game->nouvelle_partie_rect.x + BUTTON_MENU_WIDTH + DECALAGE;
    game->skin_menu_button_rect.y = BUTTON_MENU_Y_BOTTOM ;
    game->skin_menu_button_rect.h = BUTTON_MENU_HEIGHT*1.25;
    game->skin_menu_button_rect.w = BUTTON_MENU_WIDTH*1.5;

    game->fais_moi_mal_rect.x = game->skin_menu_button_rect.x + BUTTON_MENU_WIDTH + DECALAGE;
    game->fais_moi_mal_rect.y = BUTTON_MENU_Y_TOP;
    game->fais_moi_mal_rect.h = BUTTON_MENU_HEIGHT;
    game->fais_moi_mal_rect.w = BUTTON_MENU_WIDTH;

    game->music_rect.x = game->title_rect.x + game->title_rect.w + SECONDARY_BUTTON_SIZE;
    game->music_rect.y = game->title_rect.y + (game->title_rect.h - SECONDARY_BUTTON_SIZE)/2;
    game->music_rect.h = SECONDARY_BUTTON_SIZE;
    game->music_rect.w = SECONDARY_BUTTON_SIZE;

    game->ia_rect.x = game->music_rect.x + SECONDARY_BUTTON_SIZE +10;
    game->ia_rect.y = game->title_rect.y + (game->title_rect.h - SECONDARY_BUTTON_SIZE)/2;
    game->ia_rect.h = SECONDARY_BUTTON_SIZE;
    game->ia_rect.w = SECONDARY_BUTTON_SIZE;
    }

void initialize_skin_menu(struct Game *game){

    game->title_rect.x = SCREEN_WIDTH / 2 - game->title_rect.w / 2;  // centrer le texte (affichage initial)
    game->title_rect.y = SCREEN_HEIGHT / 6 - game->title_rect.h/2;

    game->home_menu_icon_rect.x = game->title_rect.x + game->title_rect.w +  2*BUTTON_SIZE + 10;
    game->home_menu_icon_rect.y = game->title_rect.y + BUTTON_SIZE;
    game->home_menu_icon_rect.h = BUTTON_SIZE*2;
    game->home_menu_icon_rect.w = BUTTON_SIZE*2;

    for (int i = 0; i < AMOUNT_OF_SKIN_SDL; i++) {
        game->tableau_rect[i].x = SCREEN_WIDTH / 2 - (3*CADRE_WIDTH + 2*DECALAGE_CADRE)/2 + (i%3)*(CADRE_WIDTH + DECALAGE_CADRE);
        game->tableau_rect[i].y = SCREEN_HEIGHT / 2 - 2*CADRE_HEIGHT/3;
        if (i >= 3) {
            game->tableau_rect[i].y += CADRE_HEIGHT + DECALAGE_CADRE;  // décaler les 3 derniers cadres vers le bas
        }
        game->tableau_rect[i].h = CADRE_HEIGHT;
        game->tableau_rect[i].w = CADRE_WIDTH;
        game->skin_price_rects[i].x = game->tableau_rect[i].x + (game->tableau_rect[i].w - 50)/2;  // centrer le prix du skin
    }

    for (int i = 0; i < AMOUNT_OF_SKIN_SDL; i++) {
        game->skin_rects[i].x = game->tableau_rect[i].x + DECALAGE_CADRE;
        game->skin_rects[i].y = game->tableau_rect[i].y + DECALAGE_CADRE;
        game->skin_rects[i].h = CADRE_HEIGHT - 2*DECALAGE_CADRE;
        game->skin_rects[i].w = CADRE_WIDTH - 2*DECALAGE_CADRE;
    }

    game->total_money_rect.x = game->home_menu_icon_rect.x + game->home_menu_icon_rect.w + 3*BUTTON_SIZE;  // centrer le tableau d'affichage
    game->total_money_rect.y = game->home_menu_icon_rect.y + BUTTON_SIZE/2;  // centrer le tableau d'affichage
    game->total_money_rect.h = BUTTON_SIZE;
    game->total_money_rect.w = BUTTON_SIZE;
}

void render_skin_menu(struct Game *game, int chosen) {
    SDL_RenderClear(game->renderer);  // on efface l'écran
    SDL_RenderCopy(game->renderer, game->black, NULL, &game->outer_rect);  // on affiche le menu
    SDL_RenderCopy(game->renderer, game->skin_menu_backround, NULL, &game->outer_rect);
    SDL_RenderCopy(game->renderer, game->title_image, NULL, &game->title_rect);  // on affiche le titre
    SDL_RenderCopy(game->renderer, game->home_menu_icon, NULL, &game->home_menu_icon_rect);
    SDL_RenderCopy(game->renderer, game->coin_image, NULL, &game->total_money_rect);
    SDL_Rect character = {0, SPRITESET_HEIGHT, SPRITESET_WIDTH, SPRITESET_HEIGHT};
    for (int i = 0; i < AMOUNT_OF_SKIN_SDL; i++) {  // on affiche le sprite principal
        SDL_RenderCopy(game->renderer, game->skins[i], &character, &game->skin_rects[i]);
    }   
    SDL_RenderCopy(game->renderer, game->tableau2, NULL, &game->tableau_rect[load_sdl(MODE_SKIN)]);  // on affiche le bouton nouvelle partie
    if (chosen != load_sdl(MODE_SKIN)){
      SDL_RenderCopy(game->renderer, game->tableau1, NULL, &game->tableau_rect[chosen]);  // on affiche le bouton nouvelle partie
    }
    
      money = load_sdl(MODE_COINS);
      char Money[8];
      if (money == 0) {
        sprintf(Money, "%d", money);
      } else {
        sprintf(Money, "%d", money);
      }
        SDL_Surface *money_surface = TTF_RenderText_Solid(game->subtitle_font, Money, (SDL_Color){255, 255, 255});
        SDL_Texture *money_texture = SDL_CreateTextureFromSurface(game->renderer, money_surface);
        SDL_Rect money_rect = {game->total_money_rect.x - (strlen(Money)+2)*NUMBER_WIDTH, game->total_money_rect.y-10, money_surface->w, money_surface->h};
        SDL_RenderCopy(game->renderer, money_texture, NULL, &money_rect);
        SDL_FreeSurface(money_surface);
        SDL_DestroyTexture(money_texture);

        char skinprice[32];
    for (int i = 1; i < AMOUNT_OF_SKIN_SDL; i++) {
      if (!has_skin_unlock(i)){
        sprintf(skinprice, "%d", SKIN_PRICE(i));  // on affiche le prix du skin
        SDL_Surface *skinprice_surface = TTF_RenderText_Solid(game->subtitle_font, skinprice, (SDL_Color){255, 255, 255});
        SDL_Texture *skinprice_texture = SDL_CreateTextureFromSurface(game->renderer, skinprice_surface);
        SDL_Rect skinprice_rect = {game->skin_rects[i].x + (game->skin_rects[i].w - skinprice_surface->w)/2, game->tableau_rect[i].y + game->tableau_rect[i].h, skinprice_surface->w, skinprice_surface->h};
        game->skin_price_rects[i].x = skinprice_rect.x + skinprice_rect.w +10 ;  // décaler le symbole argent a droite 
        game->skin_price_rects[i].y = skinprice_rect.y + skinprice_rect.h/2 - 25;  // centrer le symbole argent verticalement
        game->skin_price_rects[i].w = SECONDARY_BUTTON_SIZE;
        game->skin_price_rects[i].h = SECONDARY_BUTTON_SIZE;
        SDL_RenderCopy(game->renderer, skinprice_texture, NULL, &skinprice_rect); 
        SDL_RenderCopy(game->renderer, game->coin_image, NULL, &game->skin_price_rects[i]);
        SDL_FreeSurface(skinprice_surface);
        SDL_DestroyTexture(skinprice_texture);  
    }
  }
    SDL_RenderPresent(game->renderer);  // on affiche le rendu

}



void render_main_menu(struct Game *game, int mute, int doom, int pos_souris, int ia) {
    SDL_RenderClear(game->renderer);  // on efface l'écran
    SDL_RenderCopy(game->renderer, game->menu_backround, NULL, &game->outer_rect);  // on affiche le menu
    SDL_RenderCopy(game->renderer, game->title_image, NULL, &game->title_rect);  // on affiche le titre
    SDL_RenderCopy(game->renderer, game->nouvelle_partie_icon, NULL, &game->nouvelle_partie_rect);  // on affiche le bouton nouvelle partie
    if (ia) {  // si l'IA est activée
        SDL_RenderCopy(game->renderer, game->ia_on, NULL, &game->ia_rect);  // on affiche l'icône IA
      }
    else {
        SDL_RenderCopy(game->renderer, game->ia_off, NULL, &game->ia_rect);  // on affiche l'icône IA
    }
    if (mute) {  // si le son est coupé
        SDL_RenderCopy(game->renderer, game->music_off, NULL, &game->music_rect);  // on affiche le bouton mute
      }
    else {
        SDL_RenderCopy(game->renderer, game->music_on, NULL, &game->music_rect);  // on affiche le bouton mute
    }
    SDL_RenderCopy(game->renderer, game->fais_moi_mal, NULL, &game->fais_moi_mal_rect);  // on affiche le bouton mute
    if (doom){
      SDL_RenderCopy(game->renderer, game->skin_menu_doom, NULL, &game->skin_menu_button_rect);  // on affiche le bouton doom
    }
    else {
      SDL_RenderCopy(game->renderer, game->skin_menu_icon, NULL, &game->skin_menu_button_rect);  // on affiche le bouton skin
    }
    adapt_hover_rect(game, pos_souris);  // on adapte le rectangle de survol en fonction de la position de la souris
    SDL_RenderCopy(game->renderer, game->hover, NULL, &game->hover_rect);  // on affiche le rectangle de survol
    SDL_RenderPresent(game->renderer);  // on affiche le rendu
}

void adapt_hover_rect(struct Game *game, int pos_souris) {
    if (pos_souris == 0) {  // si la souris est sur le bouton nouvelle partie
    game->hover_rect.x = game->nouvelle_partie_rect.x - HOVER_OFFSET_X;
    game->hover_rect.y = game->nouvelle_partie_rect.y ;
    game->hover_rect.w = game->nouvelle_partie_rect.w*1.4;
    game->hover_rect.h = game->nouvelle_partie_rect.h;
    }
    else if (pos_souris == 1) {  // si la souris est sur le bouton musique
    game->hover_rect.x = game->fais_moi_mal_rect.x - HOVER_OFFSET_X;
    game->hover_rect.y = game->fais_moi_mal_rect.y ;
    game->hover_rect.w = game->fais_moi_mal_rect.w*1.4;
    game->hover_rect.h = game->fais_moi_mal_rect.h;
    }
    
    else if (pos_souris == 2) {  // si la souris est sur le bouton fais moi mal
    game->hover_rect.x = game->skin_menu_button_rect.x - HOVER_OFFSET_X*1.6;
    game->hover_rect.y = game->skin_menu_button_rect.y - HOVER_OFFSET_Y;
    game->hover_rect.w = game->skin_menu_button_rect.w*1.43;
    game->hover_rect.h = game->skin_menu_button_rect.h*1.85;
    }
}
