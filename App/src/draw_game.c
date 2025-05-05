#include "generate.h"
#include "main_aux.h"
#include "main_loop.h"
#include "draw_game.h"
#include <SDL2/SDL_pixels.h>
#include <SDL2/SDL_render.h>
#include <stdio.h>


void render_sprite_mv(struct Game *game, char game_line[GS_WIDTH], int i_line, int clock_line[GS_HEIGHT]) {
    bool is_player_on_trunk = false; // pour savoir si le joueur est sur un tronc
    int rotation = 0; // rotation des sprites pour matche la position de la map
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
}

void render_all(struct Game *game, int *tiles, int y_offset, int x_offset, char game_state[MATRIX_HEIGHT_ACCESS][GS_WIDTH], int clock_line[GS_HEIGHT]) {

    // Création d'une texture intermédiaire qui sera ensuite tournée selon la rotation
    SDL_Texture *tile_texture = SDL_CreateTexture(game->renderer, SDL_PIXELFORMAT_RGBA8888, SDL_TEXTUREACCESS_TARGET, MATRIX_WIDTH * TILE_MOD_WIDTH, MATRIX_HEIGHT * TILE_MOD_HEIGHT);
    if (!tile_texture) {
        SDL_LogError(SDL_LOG_CATEGORY_APPLICATION, "Error creating temporary texture: %s\n", SDL_GetError());
        return;
    }

    SDL_SetRenderTarget(game->renderer, tile_texture);

    SDL_Rect src_rect = {0, 0, TILE_HEIGHT, TILE_WIDTH};  // Rectangle source pour les tuiles
    SDL_Rect dest_rect = {0, 0, TILE_MOD_HEIGHT, TILE_MOD_WIDTH}; // Rectangle destination pour les tuiles

    int threshold = (MATRIX_WIDTH - MATRIX_WIDTH_ACCESS) / 2;  // seuil pour savoir si on est dans la partie jouable ou non

    for (int i = 0; i < MATRIX_HEIGHT; i++) {
        for (int j = 0; j < MATRIX_WIDTH; j++) {
            int tile_index = i * MATRIX_WIDTH + j;
            src_rect.x = TILE_WIDTH * tiles[tile_index];
            dest_rect.x = j * TILE_MOD_WIDTH;
            dest_rect.y = i * TILE_MOD_HEIGHT;
            SDL_RenderCopy(game->renderer, game->tileset, &src_rect, &dest_rect);
    
            if (j < threshold || j >= MATRIX_WIDTH - threshold) {
                SDL_RenderCopy(game->renderer, game->black, NULL, &dest_rect);
            }
    
            // Sprite statique
            if (j >= threshold && j < MATRIX_WIDTH - threshold) {
                render_sprites(game, i, j, threshold, game_state);
            }
    
            // Sprite dynamique
            render_sprite_mv(game, game_state[i], i, clock_line);
        }
    
        // Affichage du sprite principal à la bonne ligne
        if (game->is_moving && game->target_x > x && !game->dead) {
            // Si descente, afficher le sprite après la ligne suivante (x+1)
            if (i == x + 1) {
                render_main_sprite(game, threshold);
            }
        } else {
            // Sinon, comportement normal : après la ligne du joueur
            if (i == x && !game->dead) {
                render_main_sprite(game, threshold);
            }
        }
    }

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

void render_main_sprite(struct Game *game, int threshold) {
    // Ajustement de la position du sprite principal
    game->sprite_rect.w = SPRITE_WIDTH;  // réinitialisation de la taille du sprite en fonction de l'image et non des collisions voulues
    game->sprite_rect.h = SPRITE_HEIGHT;
    int col = y + threshold;  // colonne du sprite principal
    int line = x;  // ligne du sprite principal
    int x_sprite_normal = (col * TILE_MOD_WIDTH) - ((SPRITE_WIDTH - TILE_MOD_WIDTH) / 2);
    int y_sprite_normal = (line * TILE_MOD_HEIGHT) - ((SPRITE_HEIGHT - TILE_MOD_HEIGHT) / 2);

    if (game->is_moving) {
        game->move_progress++;
        // déplacement progressif
        float ratio = (float)game->move_progress / game->move_steps;
        if (game->move_progress >= game->move_steps) {
            // Fin de l'animation
            x = game->target_x;
            y = game->target_y;
            game->is_moving = false;
            // Réinitialiser la position du sprite par la toute nouvelle
            game->sprite_rect.x = (y + threshold) * TILE_MOD_WIDTH - ((SPRITE_WIDTH - TILE_MOD_WIDTH) / 2);
            game->sprite_rect.y = x * TILE_MOD_HEIGHT - ((SPRITE_HEIGHT - TILE_MOD_HEIGHT) / 2);
        } else {  // continuer l'animation
            game->sprite_rect.x = x_sprite_normal + (game->move_dx * ratio);
            game->sprite_rect.y = y_sprite_normal + (game->move_dy * ratio);
        }
        } else {
            // Position normale
            game->sprite_rect.x = x_sprite_normal;
            game->sprite_rect.y = y_sprite_normal;
        }
    

    // Calcul du rectangle source en fonction de la direction du sprite
    SDL_Rect source_rect;
    source_rect.x = game->ind_sprite_animation * SPRITESET_WIDTH;  // l'index de l'animation donne la colonne
    source_rect.y = game->sprite_direction * SPRITESET_HEIGHT;  // la direction donne la ligne (0 = haut, 1 = bas, 2 = droite, 3 = gauche)
    source_rect.w = SPRITESET_WIDTH;  // largeur de la tuile source du sprite
    source_rect.h = SPRITESET_HEIGHT;  // hauteur de la tuile source du sprite
    // Afficher tout en contrebalancant la rotation du tout pour que le sprite soit orienté comme défini dans le spriteset
    SDL_RenderCopyEx(game->renderer, game->spriteset_image, &source_rect, &game->sprite_rect, -ROTATION, NULL, SDL_FLIP_NONE);
}
