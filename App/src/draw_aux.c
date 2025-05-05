#include "main_sdl.h"
#include "generate.h"
#include "draw_aux.h"
#include "main_aux.h"
#include "main_loop.h"
#include <SDL2/SDL_pixels.h>
#include <SDL2/SDL_render.h>
#include <stdio.h>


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

float speed_sprite(int global_speed, int i_line, int clock_line[GS_HEIGHT]){
    int speed = SPEED(global_speed);
    return ((float)TILE_MOD_WIDTH / (4 * ((float)speed + 1))) * ((clock_line[i_line]) % (4 * (speed + 1)));
}


void render_sprite_mv(struct Game *game, char game_line[GS_WIDTH], int i_line, int clock_line[GS_HEIGHT]) {
    bool is_player_on_trunk = false; // pour savoir si le joueur est sur un tronc
    int rotation; // rotation des sprites pour matche la position de la map
    SDL_Rect src_rect = {0, 0, 0, SPRITE_MV_HEIGHT};  // Rectangle source pour les tuiles
    SDL_Rect dest_rect = {0, 0, TILE_MOD_WIDTH, TILE_MOD_HEIGHT}; // Rectangle destination pour les tuiles (taille identique)
    SDL_Rect hitbox_rect = {0, (TILE_MOD_HEIGHT-HITBOX_HEIGHT)/2, HITBOX_WIDTH, HITBOX_HEIGHT*0.7}; // Rectangle de collision pour le joueur
    SDL_SetRenderDrawColor(game->renderer, 255 , 0, 0, 255);
    // Affichage des sprites dynamiques, c'est a-dire les troncs, les voitures, les camions et les trains, en fonction du
    // game state. Pour chaque ligne, selon si l'objet se deplace vers la droite ou vers la gauche, on incremente sa position
    // en fonction de la vitesse de l'objet, du temps écoulé depuis qu'il est à cette position dans le game state et la direction
    // dans laquelle il va.
    if (IS_DYNAMIC(game_line)) {  // si c'est une ligne dynamique
        if (IS_TRAIN(game_line) && TRAIN_HEAD_POSITION(game_line) != -1) { // si c'est une ligne de train
            src_rect.x = TRAIN_POS;
            src_rect.w = TRAIN_LENGHT;
            dest_rect.w *= MATRIX_WIDTH_ACCESS;
            dest_rect.h = TILE_MOD_HEIGHT*2;
            rotation = -11;
            if (TRAIN_DIRECTION(game_line) == 'd') {
                hitbox_rect.x = 10;
                dest_rect.x = (SCREEN_WIDTH - RECTANGLE_WIDTH)/2 ; // on met le décalage horizontal
                dest_rect.x += TRAIN_HEAD_POSITION(game_line) * TILE_MOD_WIDTH;
                dest_rect.x += speed_sprite(TRAIN_SPEED(game_line), i_line, clock_line);
            }
            else {
                hitbox_rect.x = -10;
                dest_rect.x = (SCREEN_WIDTH - RECTANGLE_WIDTH)/2 + RECTANGLE_WIDTH ; // on met le décalage horizontal
                dest_rect.x += SCREEN_WIDTH - TRAIN_HEAD_POSITION(game_line) * TILE_MOD_WIDTH;
                dest_rect.x -= speed_sprite(TRAIN_SPEED(game_line), i_line, clock_line);
            }
            dest_rect.y = i_line* TILE_MOD_HEIGHT;
            dest_rect.y -= 50;
            hitbox_rect.x += dest_rect.x;
            hitbox_rect.y += dest_rect.y;
            hitbox_rect.w = dest_rect.w*0.9;
            if (check_collision_joueur(game, &hitbox_rect)) {
                printf("collision train\n");
                game->sprite_rect.x = 0;
                game->sprite_rect.y = 0;
            }
            SDL_RenderDrawRect(game->renderer, &hitbox_rect);            
            SDL_RenderCopyEx(game->renderer, game->spriteset, &src_rect, &dest_rect, rotation, NULL, SDL_FLIP_NONE);
        }
        else if (IS_RIVER(game_line) && RIVER_TRUNK_NUMBER(game_line) != 0) {  // si c'est une ligne de rivière
            printf("\nrender_sprite_mv is river\n");
            for (int j = 0; j < RIVER_TRUNK_NUMBER(game_line); ++j) { // pour chaque tronc
                for (int k = RIVER_ITH_TRUNK_SIZE(game_line, j); k > 0; k--) { // pour chaque case du tronc
                    SDL_SetRenderDrawColor(game->renderer, 255, 0, 0, 255);
                    src_rect.x = TRUNK_POS;
                    src_rect.w = TRUNK_LENGTH;
                    rotation = -33;
                    dest_rect.w = TILE_WIDTH + 5;
                    dest_rect.h = TILE_MOD_HEIGHT;
                    dest_rect.y = i_line * TILE_MOD_HEIGHT;
                    if (RIVER_DIRECTION(game_line) == 'd') {  // si la rivière va vers la droite
                        dest_rect.x = (SCREEN_WIDTH - RECTANGLE_WIDTH)/2 ; // on met le décalage horizontal
                        dest_rect.x += (RIVER_ITH_TRUNK_POSITION(game_line, j) - k) * TILE_MOD_WIDTH ;
                        dest_rect.x += speed_sprite(RIVER_SPEED(game_line), i_line, clock_line);
                    }
                    else {  // si la rivière va vers la gauche
                        dest_rect.x = RECTANGLE_WIDTH + ((SCREEN_WIDTH - RECTANGLE_WIDTH)/2) - 3*TILE_MOD_WIDTH; // on met le décalage horizontal
                        dest_rect.x -= (RIVER_ITH_TRUNK_POSITION(game_line, j) + k) * TILE_MOD_WIDTH;
                        dest_rect.x -= speed_sprite(RIVER_SPEED(game_line),i_line, clock_line);
                    }
                    hitbox_rect.x = dest_rect.x + (dest_rect.w - TILE_MOD_WIDTH)/2 ;
                    hitbox_rect.y = dest_rect.y - (HITBOX_HEIGHT - TILE_MOD_HEIGHT)/2;
                    hitbox_rect.w = TILE_MOD_WIDTH*0.5;
                    if ((check_collision_joueur(game, &hitbox_rect) == true) && (is_player_on_trunk == false)) {
                        SDL_SetRenderDrawColor(game->renderer, 0, 255, 0, 255);
                        printf("\nx: %d, y: %d, buche :%d, pos_joueur:%d\n", dest_rect.x, dest_rect.y, RIVER_ITH_TRUNK_POSITION(game_line, j) - (k-1), y);
                        game->sprite_rect.x = dest_rect.x;
                        is_player_on_trunk = true;
                    }
                    printf("%d", is_player_on_trunk);
                    SDL_RenderCopyEx(game->renderer, game->spriteset, &src_rect, &dest_rect, rotation, NULL, SDL_FLIP_NONE);
                    SDL_RenderDrawRect(game->renderer, &hitbox_rect);
                }
            }
            if (!is_player_on_trunk && x == i_line) {
                printf("%d/n", y);
                game->sprite_rect.x = 0;
                game->sprite_rect.y = 0;
            }
        }
        else if (IS_ROAD(game_line) && ROAD_CAR_NUMBER(game_line) != 0) {  // si c'est une ligne de route et qu'il y a une voiture
            dest_rect.x = (SCREEN_WIDTH - RECTANGLE_WIDTH)/2 ; // on met le décalage horizontal
            dest_rect.w = TILE_MOD_WIDTH*ROAD_CAR_SIZE(game_line);
            dest_rect.h = TILE_MOD_HEIGHT;
            dest_rect.y = i_line * TILE_MOD_HEIGHT ; // on centre le sprite verticalement
            if (ROAD_DIRECTION(game_line) == 'd') {  // si la route va vers la droite
                if (ROAD_CAR_SIZE(game_line) != 3) { // si c'est une voiture

                    src_rect.x = CAR_RIGHT_POS;
                    src_rect.w = CAR_RIGHT_LENGTH;
                    if (ROAD_CAR_SIZE(game_line) == 1){
                        rotation = -33;
                    }
                    else{
                        dest_rect.h *= 1.25;
                        dest_rect.y -= 20;
                        rotation = -25;
                    }
                }
                else { // si c'est un camion
                    dest_rect.h = TILE_MOD_HEIGHT*1.5;
                    dest_rect.y -= 45;
                    src_rect.x = TRUCK_RIGHT_POS;
                    src_rect.w = TRUCK_RIGHT_LENGTH;
                    rotation = -18;
                    hitbox_rect.y += 45;

                }
                hitbox_rect.y += dest_rect.y;
                hitbox_rect.w = dest_rect.w*0.9;
                for (int j = 0; j < ROAD_CAR_NUMBER(game_line); ++j) { // pour chaque voiture/camion
                    if (clock_line[i_line] < 100){
                        dest_rect.x += (ROAD_FIRST_CAR_POSITION(game_line) - j * (ROAD_GAP(game_line))) * TILE_MOD_WIDTH  + speed_sprite(ROAD_SPEED(game_line), i_line, clock_line);
                    }
                    else {
                        dest_rect.x += ((10 + ROAD_FIRST_CAR_POSITION(game_line) - j * (ROAD_GAP(game_line)))%10) * TILE_MOD_WIDTH  + speed_sprite(ROAD_SPEED(game_line), i_line, clock_line);
                    }
                    if (j>0) {
                        dest_rect.x -= ROAD_CAR_SIZE(game_line) * TILE_MOD_WIDTH;
                    }
                    hitbox_rect.x = dest_rect.x ;
                    if (check_collision_joueur(game, &hitbox_rect) == true) {
                        printf("collision voiture\n");
                        game->sprite_rect.x = 0;
                        game->sprite_rect.y = 0;
                    }
                    SDL_RenderDrawRect(game->renderer, &hitbox_rect);            
                    SDL_RenderCopyEx(game->renderer, game->spriteset, &src_rect, &dest_rect, rotation, NULL, SDL_FLIP_NONE);
                    dest_rect.x = (SCREEN_WIDTH - RECTANGLE_WIDTH)/2 ; // on met le décalage horizontal
                }
            }
            else if (ROAD_DIRECTION(game_line) == 'g') {  // si la voiture va vers la gauche
                if (ROAD_CAR_SIZE(game_line) != 3) {
                    src_rect.x = CAR_LEFT_POS;
                    src_rect.w = CAR_LEFT_LENGTH;
                    if (ROAD_CAR_SIZE(game_line) == 1){
                        rotation = -37;
                    }
                    else{
                        dest_rect.h *= 1.25;
                        rotation = -25;
                        dest_rect.y -= 20;
                    }
                }
                else {
                    dest_rect.h = TILE_MOD_HEIGHT*1.5;
                    dest_rect.y -= 35;
                    src_rect.x = TRUCK_LEFT_POS;
                    src_rect.w = TRUCK_LEFT_LENGTH;
                    rotation = -18;
                }
                hitbox_rect.y += dest_rect.y +35;
                hitbox_rect.w = dest_rect.w*0.9;
                for (int j = 0; j < ROAD_CAR_NUMBER(game_line); ++j) { // pour chaque voiture/camion
                    if (clock_line[i_line] < 100){
                        dest_rect.x += (ROAD_FIRST_CAR_POSITION(game_line) + j * (ROAD_GAP(game_line))) * TILE_MOD_WIDTH  - speed_sprite(ROAD_SPEED(game_line), i_line, clock_line);
                    }
                    else {
                        dest_rect.x += ((ROAD_FIRST_CAR_POSITION(game_line) + j * (ROAD_GAP(game_line)))%10) * TILE_MOD_WIDTH  - speed_sprite(ROAD_SPEED(game_line), i_line, clock_line);
                    } 
                    if (j>0) {
                        dest_rect.x += ROAD_CAR_SIZE(game_line) * TILE_MOD_WIDTH;
                    }
                    hitbox_rect.x = dest_rect.x ;
                    if (check_collision_joueur(game, &hitbox_rect) == true) {
                        printf("collision voiture/n");
                        game->sprite_rect.x = 0;
                        game->sprite_rect.y = 0;
                    }
                    SDL_RenderDrawRect(game->renderer, &hitbox_rect);            
                    SDL_RenderCopyEx(game->renderer, game->spriteset, &src_rect, &dest_rect, rotation, NULL, SDL_FLIP_NONE);
                    dest_rect.x = (SCREEN_WIDTH - RECTANGLE_WIDTH)/2 ; // on met le décalage horizontal
                }
            }   
        }
    }
}


void render_sprites(struct Game *game, int line, int col, int threshold, char game_state[MATRIX_HEIGHT_ACCESS][GS_WIDTH]) {
    // Ordre d'affichage : commencer par les éléments du haut puis finir avec ceux du bas et faire de gauche à droite sur une ligne
    // Rappel : le seuil (threshold) est le nombre de cases sur chaque côtés où le joueur ne peut pas aller
    int ind_gs_j = col - threshold + 1;  // indice de la matrice game_state. + 1 car on enlève la première colonne pour le game_state qui dit uniquement si ligne statique ou dynamique.

    if (game_state[line][0] == 's') {  // si c'est une ligne dynamique, on n'affiche pas de sprites statique dessus !
        if (game_state[line][ind_gs_j] == 'o') {  // rocher
            SDL_Rect rock_rect = game->rock_rect;
            rock_rect.w = ROCK_WIDTH;
            rock_rect.h = ROCK_HEIGHT;

            // Centrer le rocher horizontalement dans la case
            rock_rect.x = (col * TILE_MOD_WIDTH) - ((ROCK_WIDTH - TILE_MOD_WIDTH) / 2); // Ajuster pour que le rocher déborde sur les côtés
            rock_rect.y = (line * TILE_MOD_HEIGHT) - (ROCK_HEIGHT - TILE_MOD_HEIGHT);  // Ajuster pour que le rocher déborde vers le haut

            SDL_RenderCopy(game->renderer, game->rock, NULL, &rock_rect);
        }
        if (game_state[line][ind_gs_j] == 'u') {  // nunuphar
            SDL_Rect nunu_rect = game->nunu_rect;
            nunu_rect.w = NUNU_WIDTH;
            nunu_rect.h = NUNU_HEIGHT;

            nunu_rect.x = (col * TILE_MOD_WIDTH) - ((NUNU_WIDTH - TILE_MOD_WIDTH) / 2);
            nunu_rect.y = (line * TILE_MOD_HEIGHT) - ((NUNU_HEIGHT - TILE_MOD_HEIGHT) / 2);
       
            SDL_RenderCopy(game->renderer, game->nunu, NULL, &nunu_rect);
        }
        if (game_state[line][ind_gs_j] == '|') {  // arbre
            SDL_Rect tree_rect = game->tree_rect;
            tree_rect.w = TREE_WIDTH;
            tree_rect.h = TREE_HEIGHT;

            tree_rect.x = (col * TILE_MOD_WIDTH) - ((TREE_WIDTH - TILE_MOD_WIDTH) / 2);
            tree_rect.y = (line * TILE_MOD_HEIGHT) - (TREE_HEIGHT - TILE_MOD_HEIGHT);

            SDL_RenderCopy(game->renderer, game->tree, NULL, &tree_rect);
        }
    }
    else if (game_state[line][1] == 't' && col == (threshold + (MATRIX_WIDTH_ACCESS / 2))) {  // affichage du feu
        SDL_Rect light_rect = game->lights_rect;
        light_rect.w = LIGHT_WIDTH;
        light_rect.h = LIGHT_HEIGHT;

        SDL_Rect source_rect = {0, 0, LIGHT_IMAGE_W, LIGHT_IMAGE_H};  // Rectangle source pour les feux
        //source_rect.x = LIGHT_IMAGE_W;  // on prend la deuxième image du sprite si on veut le feu rouge

        light_rect.x = (col * TILE_MOD_WIDTH);  // le feu est centré entre 2 cases
        light_rect.y = (line * TILE_MOD_HEIGHT) - (LIGHT_HEIGHT - TILE_MOD_HEIGHT);
        SDL_RenderCopy(game->renderer, game->lights, &source_rect, &light_rect);
    }

    // Affichage du personnage principal
    if (line == x && col == (y + threshold)) {  // si le personnage est sur la case
        game->sprite_rect.x = (col * TILE_MOD_WIDTH) - ((SPRITE_WIDTH - TILE_MOD_WIDTH) / 2);
        game->sprite_rect.y = (line * TILE_MOD_HEIGHT) - (SPRITE_HEIGHT - TILE_MOD_HEIGHT);    
    }
}

void render_all(struct Game *game, int *tiles, int y_offset, int x_offset, char game_state[MATRIX_HEIGHT_ACCESS][GS_WIDTH], int clock_line[GS_HEIGHT]) {

    // Création d'une texture intermédiaire qui sera ensuite bien placée pour l'utilisateur
    SDL_Texture *tile_texture = SDL_CreateTexture(game->renderer, SDL_PIXELFORMAT_RGBA8888, SDL_TEXTUREACCESS_TARGET, MATRIX_WIDTH * TILE_MOD_WIDTH, MATRIX_HEIGHT * TILE_MOD_HEIGHT);
    if (!tile_texture) {
        SDL_LogError(SDL_LOG_CATEGORY_APPLICATION, "Error creating temporary texture: %s\n", SDL_GetError());
        return;
    }

    SDL_SetRenderTarget(game->renderer, tile_texture);

    SDL_Rect src_rect = {0, 0, TILE_HEIGHT, TILE_WIDTH};  // Rectangle source pour les tuiles
    SDL_Rect dest_rect = {0, 0, TILE_MOD_HEIGHT, TILE_MOD_WIDTH}; // Rectangle destination pour les tuiles

    for (int i = 0; i < MATRIX_HEIGHT; i++) {
        for (int j = 0; j < MATRIX_WIDTH; j++) {
            int tile_index = i * MATRIX_WIDTH + j;
            // déplacement du rectangle source en fonction du type de tuile voulu
            src_rect.x = TILE_WIDTH * tiles[tile_index];
                 
            // déplacement du rectangle destination au fur et à mesure du placement
            dest_rect.x = j * TILE_MOD_WIDTH;
            dest_rect.y = i * TILE_MOD_HEIGHT;
            
            // applique la texture sur le rendu temporaire
            SDL_RenderCopy(game->renderer, game->tileset, &src_rect, &dest_rect);

            int threshold = (MATRIX_WIDTH - MATRIX_WIDTH_ACCESS) / 2;  // seuil pour savoir si on est dans la partie jouable ou non

            // si c'est en dehors de la matrice de jeu accessible par le joueur, on noirci la case
            if (j < threshold || j >= MATRIX_WIDTH - threshold) {
                SDL_RenderCopy(game->renderer, game->black, NULL, &dest_rect);
            }
            else {  // sinon est dans la partie jouable, on affiche les sprites statiques
                render_sprites(game, i, j, threshold, game_state);  // Affiche les sprites sur le sol à la case correspondante
            }
        }
        render_sprite_mv(game, game_state[i], i, clock_line);  // Afficher les sprites dynamiques

    }
    // ligne temporairement désactivée


    // on va appliquer le sol final sur le rendu principal
    SDL_SetRenderTarget(game->renderer, NULL);
    
    SDL_Rect dest_rect_final = {  // centrage du rectangle de destination
        ((SCREEN_WIDTH - MATRIX_WIDTH * TILE_MOD_WIDTH) / 2) + x_offset,
        ((SCREEN_HEIGHT - MATRIX_HEIGHT * TILE_MOD_HEIGHT) / 2) + y_offset - (TILE_MOD_HEIGHT / 2),
        MATRIX_WIDTH * TILE_MOD_WIDTH,
        MATRIX_HEIGHT * TILE_MOD_HEIGHT
    };

    // tourner les tuiles de x degrés
    SDL_RenderCopyEx(game->renderer, tile_texture, NULL, &dest_rect_final, ROTATION, NULL, SDL_FLIP_NONE);
    // libérer la texture temporaire
    SDL_DestroyTexture(tile_texture);
}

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

void render_title(struct Game *game, bool init) {
    if (init) {
        game->title_rect.x = SCREEN_WIDTH / 2 - game->title_rect.w / 2;  // centrer le texte (affichage initial)
        game->title_rect.y = SCREEN_HEIGHT / 2 - game->title_rect.h / 2;
        game->subtitle_rect.x = SCREEN_WIDTH / 2 - game->subtitle_rect.w / 2;
        game->subtitle_rect.y = SCREEN_HEIGHT / 2 - game->subtitle_rect.h / 2 + TITLE_SIZE;
        SDL_RenderCopy(game->renderer, game->title_image, NULL, &game->title_rect);
        SDL_RenderCopy(game->renderer, game->subtitle_image, NULL, &game->subtitle_rect);  // sous titre
        return;
    }
    if (game->title_rect.y > RECTANGLE_TOP_LEFT_Y - TITLE_SIZE) {  // si le titre n'est pas encore en haut de l'écran
        game->title_rect.y -= SCROLL_TITLE;
    }
    SDL_RenderCopy(game->renderer, game->title_image, NULL, &game->title_rect);
}

void render_interface(struct Game *game) {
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

    // Afficher l'icône mode doom
    if (game->doom_button_icon) {
        SDL_RenderCopy(game->renderer, game->doom_button_icon, NULL, &game->doom_button_rect);
    }
}

void initialize_interface(struct Game *game) {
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
}
