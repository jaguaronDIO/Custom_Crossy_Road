#include "draw_interface.h"
#include "main_sdl.h"

// Permet de tracer un rectangle partant du bord de l'écran et creux d'une certaine hauteur et largeur. Le rectangle change de taille
void DrawRectEmpty(SDL_Renderer *renderer, SDL_Rect rect, int h, int w) {
    int i = 0;
    while (SCREEN_HEIGHT - i > h) {
        SDL_RenderDrawRect(renderer, &rect);
        rect.x++;
        rect.y++;
        rect.w -= 2;
        rect.h -= 2;
        i = i + 2;
    }

    while (SCREEN_WIDTH - i > w) {
        SDL_RenderDrawRect(renderer, &rect);
        rect.x++;
        rect.w -= 2;
        i = i + 2;
    }
}

// Affiche le meilleur score et le score actuel
void render_score(struct Game *game, int current_score_max, int best_score) {
    char score_text[32];
    sprintf(score_text, "%d", current_score_max);

    char top_score_text[32];
    sprintf(top_score_text, "Meilleur score : %d", best_score);

    SDL_Color color_current = {255, 255, 255, 255};  // Couleur du texte (blanc)
    SDL_Surface* current_score_surface = TTF_RenderText_Blended(game->title_font, score_text, color_current);
    SDL_Color color_top = {190, 200, 20, 255};  // Couleur du texte (jaune)
    SDL_Surface* top_score_surface = TTF_RenderText_Blended(game->subtitle_font, top_score_text, color_top);

    if (current_score_surface && top_score_surface) {
        SDL_Texture* current_score_texture = SDL_CreateTextureFromSurface(game->renderer, current_score_surface);
        SDL_Texture* top_score_texture = SDL_CreateTextureFromSurface(game->renderer, top_score_surface);

        SDL_Rect top_score_rect = {
            RECTANGLE_TOP_LEFT_X, RECTANGLE_TOP_LEFT_Y - SUBTITLE_SIZE - 10,  // Position en haut à gauche
            top_score_surface->w, top_score_surface->h
        };
        SDL_FreeSurface(top_score_surface);
        if (top_score_texture) {
            SDL_RenderCopy(game->renderer, top_score_texture, NULL, &top_score_rect);
            SDL_DestroyTexture(top_score_texture);
        }

        SDL_Rect current_score_rect = {
            RECTANGLE_TOP_LEFT_X + 30, RECTANGLE_TOP_LEFT_Y,  // Position en haut à gauche de la fenetre du jeu
            current_score_surface->w, current_score_surface->h
        };
        SDL_FreeSurface(current_score_surface);
        if (current_score_texture) {
            SDL_RenderCopy(game->renderer, current_score_texture, NULL, &current_score_rect);
            SDL_DestroyTexture(current_score_texture);
        }
    }
}


// afiche le titre du jeu (et le sous titre lors de l'initialisation)
void render_title(struct Game *game, bool doom) {
    if (init) {
        game->title_rect.x = SCREEN_WIDTH / 2 - game->title_rect.w / 2;  // centrer le texte (affichage initial)
        game->title_rect.y = SCREEN_HEIGHT / 2 - game->title_rect.h / 2;
        game->subtitle_rect.x = SCREEN_WIDTH / 2 - game->subtitle_rect.w / 2;
        game->subtitle_rect.y = SCREEN_HEIGHT / 2 - game->subtitle_rect.h / 2 + TITLE_SIZE;
        game->hardcore_rect.h = SUBTITLE_SIZE*2;
        game->hardcore_rect.w = TITLE_SIZE;
        game->hardcore_rect.x = game->title_rect.x + game->title_rect.w - 75;  // centrer le texte (affichage initial
        game->hardcore_rect.y = SCREEN_HEIGHT / 2 - game->hardcore_rect.h / 2 + 20;
        SDL_RenderCopy(game->renderer, game->title_image, NULL, &game->title_rect);
        SDL_RenderCopy(game->renderer, game->subtitle_image, NULL, &game->subtitle_rect);  // sous titre
        if (doom) {
            SDL_RenderCopyEx(game->renderer, game->hardcore, NULL, &game->hardcore_rect,-2*ROTATION, NULL, SDL_FLIP_NONE);  // affiche le titre du jeu
        }
        return;
    }
    if (game_running && game->title_rect.y > RECTANGLE_TOP_LEFT_Y - TITLE_SIZE) {  // si le titre n'est pas encore en haut de l'écran
        game->title_rect.y -= SCROLL_TITLE;
        game->hardcore_rect.y -= SCROLL_TITLE;
    }
    SDL_RenderCopy(game->renderer, game->title_image, NULL, &game->title_rect);
    if (doom) {
        SDL_RenderCopyEx(game->renderer, game->hardcore, NULL, &game->hardcore_rect,-2*ROTATION, NULL, SDL_FLIP_NONE);  // affiche le titre du jeu
    }
}

// affiche les boutons de l'interface
void render_interface(struct Game *game, int current_score_max, int best_score, bool doom) {
    // Couleur du contour de la fenêtre du jeu
    SDL_SetRenderDrawColor(game->renderer, 95, 117, 131, 255);
    DrawRectEmpty(game->renderer, game->outer_rect, RECTANGLE_HEIGHT, RECTANGLE_WIDTH);

    // affiche le score
    render_score(game, current_score_max, best_score);

    // affiche le titre
    render_title(game, doom);  // affiche le titre du jeu


    // Afficher l'icône dans le bouton
    if (game->music_icon && game->music_mute_icon) {
        SDL_Rect icon_rect = game->mute_button_rect;
        if (mute){
            SDL_RenderCopy(game->renderer, game->music_mute_icon, NULL, &icon_rect);
        }
        else {
            SDL_RenderCopy(game->renderer, game->music_icon, NULL, &icon_rect);
        }
    }

    // Afficher l'icône de pause
    if (game->paused_icon) {
        SDL_RenderCopy(game->renderer, game->paused_icon, NULL, &game->paused_button_rect);
    }

    if (game->home_icon) {
        SDL_RenderCopy(game->renderer, game->home_icon, NULL, &game->home_icon_rect);
    }

    // Arrière plan bouton en fonction de l'état
    if (doom) {
        SDL_SetRenderDrawColor(game->renderer, 255, 0, 0, 255);  // Couleur rouge
        SDL_RenderFillRect(game->renderer, &game->doom_button_rect);  // Remplir le rectangle
    }
    // Afficher l'icône dans le bouton
    if (game->doom_button_icon) {
        SDL_RenderCopy(game->renderer, game->doom_button_icon, NULL, &game->doom_button_rect);
    }
}


// initialise les rectangles des boutons de l'interface (position et taille)
void initialize_interface(struct Game *game) {
    // rectangles de texte
    game->death_rect.x = SCREEN_WIDTH / 2 - game->death_rect.w / 2;
    game->death_rect.y = SCREEN_HEIGHT / 2 - game->death_rect.h / 2;
    game->pause_rect.x = SCREEN_WIDTH / 2 - game->pause_rect.w / 2;
    game->pause_rect.y = SCREEN_HEIGHT / 2 - game->pause_rect.h / 2;


    // boutons de droite à gauche
    game->mute_button_rect.x = SCREEN_WIDTH / 2 + (RECTANGLE_WIDTH / 2) - BUTTON_SIZE;
    game->mute_button_rect.y = RECTANGLE_TOP_LEFT_Y - BUTTON_SIZE - 10;
    game->mute_button_rect.h = BUTTON_SIZE;
    game->mute_button_rect.w = BUTTON_SIZE;

    game->paused_button_rect.x = game->mute_button_rect.x - BUTTON_SIZE - 10;
    game->paused_button_rect.y = game->mute_button_rect.y;
    game->paused_button_rect.h = BUTTON_SIZE;
    game->paused_button_rect.w = BUTTON_SIZE;
    
    game->doom_button_rect.x = game->paused_button_rect.x - BUTTON_SIZE - 10;
    game->doom_button_rect.y = game->paused_button_rect.y;
    game->doom_button_rect.h = BUTTON_SIZE;
    game->doom_button_rect.w = BUTTON_SIZE;

    game->home_icon_rect.x = game->doom_button_rect.x - BUTTON_SIZE - 10;
    game->home_icon_rect.y = game->paused_button_rect.y;
    game->home_icon_rect.h = BUTTON_SIZE;
    game->home_icon_rect.w = BUTTON_SIZE;
    
}

void initialize_menu(struct Game *game){
    // rectangles de texte
    game->title_rect.x = SCREEN_WIDTH / 2 - game->title_rect.w / 2;  // centrer le texte (affichage initial)
    game->title_rect.y = SCREEN_HEIGHT / 4 - game->title_rect.h / 2;
    
    game->subtitle_rect.x = SCREEN_WIDTH / 2 - game->subtitle_rect.w / 2;
    game->subtitle_rect.y = SCREEN_HEIGHT / 2 - game->subtitle_rect.h / 2 + TITLE_SIZE;

    game->nouvelle_partie_rect.h = BUTTON_MENU_HEIGHT ;
    game->nouvelle_partie_rect.w = BUTTON_MENU_WIDTH;
    game->nouvelle_partie_rect.x = BUTTON_MENU_X;  // centrer le texte (affichage initial)
    game->nouvelle_partie_rect.y = BUTTON_MENU_Y;
    
    game->music_rect.x = game->nouvelle_partie_rect.x + BUTTON_MENU_WIDTH + DECALAGE;
    game->music_rect.y = BUTTON_MENU_Y;
    game->music_rect.h = BUTTON_MENU_HEIGHT;
    game->music_rect.w = BUTTON_MENU_WIDTH;

    game->hardcore_rect.x = game->music_rect.x + BUTTON_MENU_WIDTH + DECALAGE;
    game->hardcore_rect.y = BUTTON_MENU_Y;;
    game->hardcore_rect.h = BUTTON_MENU_HEIGHT;
    game->hardcore_rect.w = BUTTON_MENU_WIDTH;

    game->skin_menu_button_rect.x = game->hardcore_rect.x + BUTTON_MENU_WIDTH + DECALAGE;
    game->skin_menu_button_rect.y = BUTTON_MENU_Y;;
    game->skin_menu_button_rect.h = BUTTON_MENU_HEIGHT;
    game->skin_menu_button_rect.w = BUTTON_MENU_WIDTH;
    
    }

void initialize_skin_menu(struct Game *game){

    game->title_rect.x = SCREEN_WIDTH / 2 - game->title_rect.w / 2;  // centrer le texte (affichage initial)
    game->title_rect.y = SCREEN_HEIGHT / 6 - game->title_rect.h/2;

    game->home_icon_rect.x = game->title_rect.x + game->title_rect.w +  2*BUTTON_SIZE + 10;
    game->home_icon_rect.y = game->title_rect.y + BUTTON_SIZE;
    game->home_icon_rect.h = BUTTON_SIZE*2;
    game->home_icon_rect.w = BUTTON_SIZE*2;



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

}