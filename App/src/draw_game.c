#include "draw_game.h"
#include "create_print.h"
#include "generate.h"
#include "main_loop.h"
#include "main_sdl.h"
#include "sounds.h"
#include <stdio.h>


void render_ground(struct Game *game, int *tiles, int y_offset, int x_offset) {
    // Création d'une texture intermédiaire qui sera ensuite tournée selon la rotation
    SDL_Texture *ground_texture = SDL_CreateTexture(game->renderer, SDL_PIXELFORMAT_RGBA8888, SDL_TEXTUREACCESS_TARGET, MATRIX_WIDTH * TILE_MOD_WIDTH, MATRIX_HEIGHT * TILE_MOD_HEIGHT);
    if (!ground_texture) {
        SDL_LogError(SDL_LOG_CATEGORY_APPLICATION, "Error creating temporary texture: %s\n", SDL_GetError());
        return;
    }

    // les prochaines opérations de rendu seront appliquées sur cette texture
    SDL_SetRenderTarget(game->renderer, ground_texture);

    SDL_Rect src_rect = {0, 0, TILE_HEIGHT, TILE_WIDTH};  // Rectangle source pour les tuiles
    SDL_Rect dest_rect = {0, 0, TILE_MOD_HEIGHT, TILE_MOD_WIDTH}; // Rectangle destination pour les tuiles

    for (int i = 0; i < MATRIX_HEIGHT; i++) {
        for (int j = 0; j < MATRIX_WIDTH; j++) {
            int tile_index = i * MATRIX_WIDTH + j;
            src_rect.x = TILE_WIDTH * tiles[tile_index];
            dest_rect.x = j * TILE_MOD_WIDTH;
            dest_rect.y = i * TILE_MOD_HEIGHT;
            SDL_RenderCopy(game->renderer, game->tileset, &src_rect, &dest_rect);
    
            if (j < THRESHOLD || j >= MATRIX_WIDTH - THRESHOLD) {
                SDL_RenderCopy(game->renderer, game->black, NULL, &dest_rect);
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
    SDL_RenderCopyEx(game->renderer, ground_texture, NULL, &dest_rect_final, ROTATION_GROUND, NULL, SDL_FLIP_NONE);
    // libérer la texture temporaire
    SDL_DestroyTexture(ground_texture);
}

// Fonction pour afficher le sprite statique d'une case
void render_static_sprite(struct Game *game, int line, int col, char game_state[MATRIX_HEIGHT_ACCESS][GS_WIDTH], int coin_map[MATRIX_HEIGHT_ACCESS][MATRIX_WIDTH_ACCESS]) {
    int ind_gs_j = col - THRESHOLD + 1;  // indice de la matrice game_state correspond à la case. + 1 car on enlève la première colonne pour le game_state qui dit uniquement si ligne statique ou dynamique.

    if (game_state[line][ind_gs_j] == 'o') {  // rocher
        SDL_Rect rock_rect = game->rock_rect;
        rock_rect.w = ROCK_WIDTH;
        rock_rect.h = ROCK_HEIGHT;

        // Centrer le rocher horizontalement dans la case
        rock_rect.x = (col * TILE_MOD_WIDTH) - ((ROCK_WIDTH - TILE_MOD_WIDTH) / 2);
        rock_rect.y = (line * TILE_MOD_HEIGHT) - (ROCK_HEIGHT - TILE_MOD_HEIGHT);
        SDL_RenderCopyEx(game->renderer, game->rock, NULL, &rock_rect, COUNTER_ROTATION_SPRITE, NULL, SDL_FLIP_NONE);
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
        SDL_RenderCopyEx(game->renderer, game->tree, NULL, &tree_rect, COUNTER_ROTATION_SPRITE, NULL, SDL_FLIP_NONE);
    }

    // Pour les pièces
    if (coin_map[line][col - THRESHOLD]) {  // si il y a une pièce
        SDL_Rect coin_rect = game->coin_rect;
        coin_rect.w = COIN_WIDTH;
        coin_rect.h = COIN_HEIGHT;
        coin_rect.x = (col * TILE_MOD_WIDTH) - ((COIN_WIDTH - TILE_MOD_WIDTH) / 2);
        coin_rect.y = (line * TILE_MOD_HEIGHT) - ((COIN_HEIGHT - TILE_MOD_HEIGHT) / 2);
    
        SDL_RenderCopy(game->renderer, game->coin_image, NULL, &coin_rect);
    }
}

void render_main_sprite(struct Game *game) {
    SDL_Rect dest_rect = game->sprite_rect;
    if (game->on_trunk) {
        dest_rect.x = game->offset_trunk;  // on ajoute le décalage du tronc
    }
    // Calcul du rectangle source en fonction de la direction du sprite
    SDL_Rect source_rect;
    source_rect.x = game->ind_sprite_animation * SPRITESET_WIDTH;  // l'index de l'animation donne la colonne
    source_rect.y = game->sprite_direction * SPRITESET_HEIGHT;  // la direction donne la ligne (0 = haut, 1 = bas, 2 = droite, 3 = gauche)
    source_rect.w = SPRITESET_WIDTH;  // largeur de la tuile source du sprite
    source_rect.h = SPRITESET_HEIGHT;  // hauteur de la tuile source du sprite
    // Afficher tout en contrebalancant la rotation du tout pour que le sprite soit orienté comme défini dans le spriteset
    SDL_RenderCopyEx(game->renderer, game->spriteset_image, &source_rect, &dest_rect, -ROTATION_GROUND, NULL, SDL_FLIP_NONE);
}

void render_dynamics_sprite_and_collisions(struct Game *game, char game_line[GS_WIDTH], int i_line, int clock_line[GS_HEIGHT], int train_exit_pos_line[GS_HEIGHT], SaveRectList save_exit_rects[GS_HEIGHT], int background_speed) {
    SDL_Rect src_rect = {0, 0, 0, SPRITE_MV_HEIGHT};  // Rectangle source
    SDL_Rect dest_rect = {0, 0, 0, 0}; // Rectangle destination    
    // Affichage des sprites dynamiques, c'est a-dire les troncs, les voitures, les camions et les trains, en fonction du
    // game state. Pour chaque ligne, selon si l'objet se deplace vers la droite ou vers la gauche, on incremente sa position
    // en fonction de la vitesse de l'objet, du temps écoulé depuis qu'il est à cette position dans le game state et la direction
    // dans laquelle il va.
    if (IS_TRAIN(game_line)) {
        src_rect.x = TRAIN_POS;
        src_rect.w = TRAIN_LENGHT;
        dest_rect.w = 2*MATRIX_WIDTH_ACCESS * TILE_MOD_WIDTH;
        dest_rect.h = TILE_MOD_HEIGHT * 2 * 2;
        dest_rect.y = i_line * TILE_MOD_HEIGHT - TRAIN_GAP - TILE_MOD_HEIGHT;

        //int timer = TRAIN_TIMER(game_line);
        int train_offset = 2*speed_sprite(TRAIN_SPEED(game_line), i_line, clock_line, background_speed);  // offset vitesse train. x2 car le train bouge de 2 cases par 2 en y

        if (TRAIN_DIRECTION(game_line) == 'd') {
            //  if ((timer > 0 && timer <= PRE_DRAW_TRAIN) || (timer == 0 && TRAIN_HEAD_POSITION(game_line) == -1)) {
            //     // Pré-affichage du train à gauche, hors de la fenêtre
            //     // Le train commence à -dest_rect.w (hors écran) et arrive à 0 (entrée de la fenêtre)
            //     float ratio = (float)(PRE_DRAW_TRAIN - timer) / PRE_DRAW_TRAIN;
            //     dest_rect.x = RECTANGLE_TOP_LEFT_X - dest_rect.w + (int)(ratio * dest_rect.w) + train_offset;
            //     dest_rect.y = i_line * TILE_MOD_HEIGHT - TRAIN_GAP;

            //     SDL_RenderCopyEx(game->renderer, game->spriteset, &src_rect, &dest_rect, -ROTATION_GROUND + TRAIN_ROTATION, NULL, SDL_FLIP_NONE);

            //     return; // On ne fait rien d'autre sur cette ligne (éviter double affichage)
            // }

            if (TRAIN_HEAD_POSITION(game_line) != -1) {  // le train est sur la ligne
                // Nouveau train : on réinitialise la position de sortie
                train_exit_pos_line[i_line] = -1;
                dest_rect.x = (TRAIN_HEAD_POSITION(game_line) + THRESHOLD) * TILE_MOD_WIDTH + train_offset - 2*MATRIX_WIDTH_ACCESS * TILE_MOD_WIDTH;
            } else {  // le train n'est pas sur la ligne ou doit sortir
                if (train_exit_pos_line[i_line] == -1) {  // le train n'est pas encore sorti
                    train_exit_pos_line[i_line] = RECTANGLE_BOTTOM_RIGHT_X;  // position actuelle
                } else {
                    train_exit_pos_line[i_line] += train_offset;  // le train continue à avancer
                }
                dest_rect.x = train_exit_pos_line[i_line];
            }
         } else {  // si le train va vers la gauche
            // if ((timer > 0 && timer <= PRE_DRAW_TRAIN) || (timer == 0 && TRAIN_HEAD_POSITION(game_line) == -1)) {
            //     // Pré-affichage du train à droite
            //     float ratio = (float)(PRE_DRAW_TRAIN - timer) / PRE_DRAW_TRAIN;
            //     dest_rect.x = RECTANGLE_BOTTOM_RIGHT_X + dest_rect.w - (int)(ratio * dest_rect.w) - train_offset;

            //     dest_rect.y = i_line * TILE_MOD_HEIGHT - TRAIN_GAP;

            //     SDL_RenderCopyEx(game->renderer, game->spriteset, &src_rect, &dest_rect, -ROTATION_GROUND + TRAIN_ROTATION, NULL, SDL_FLIP_NONE);

            //     return;
            // }

            if (TRAIN_HEAD_POSITION(game_line) != -1) {
                // Nouveau train : on réinitialise la position de sortie
                train_exit_pos_line[i_line] = -1;
                dest_rect.x = (MATRIX_WIDTH_ACCESS-1 - TRAIN_HEAD_POSITION(game_line) + THRESHOLD) * TILE_MOD_WIDTH - train_offset;
             } else {
                if (train_exit_pos_line[i_line] == -1) {
                    train_exit_pos_line[i_line] = RECTANGLE_TOP_LEFT_X - dest_rect.w;  // position actuelle
                } else {
                    train_exit_pos_line[i_line] -= train_offset;
                }
                
                dest_rect.x = train_exit_pos_line[i_line];
            }
        }

        SDL_RenderCopyEx(game->renderer, game->spriteset, &src_rect, &dest_rect, -ROTATION_GROUND + TRAIN_ROTATION, NULL, SDL_FLIP_NONE);
        // Affichage de la hitbox du train et du sprite vu par le train
        // SDL_SetRenderDrawColor(game->renderer, 255, 0, 0, 255);
        // SDL_RenderDrawRect(game->renderer, &dest_rect);
        // render_rect_sprites_debug(game->renderer, game, 0);

        // Test des collisions si le sprite est sur la ligne
        bool condition_check = (x == i_line && !(game->is_moving && game->move_progress >= game->move_steps / 2));  // si le joueur est sur la ligne et ne se déplace pas vers le haut avec la moitié du déplacement déjà fait
        condition_check = condition_check || (x == i_line - 1 && game->is_moving && game->move_dy == TILE_MOD_HEIGHT && game->move_progress >= game->move_steps / 2);  // si le joueur est au dessus de la ligne et se déplace vers le bas avec la moitié du déplacement déjà fait
        condition_check = condition_check || (x == i_line + 1 && game->is_moving && game->move_dy == -TILE_MOD_HEIGHT && game->move_progress >= game->move_steps / 2);  // si le joueur est en dessous de la ligne et se déplace vers le haut avec la moitié du déplacement déjà fait
        if (condition_check) {
            if (check_collision_with_player(game, &dest_rect) == true) {
                game->dead = true;  // le joueur est mort
            }
        }
    }
    else if (IS_RIVER(game_line)) {  // si c'est une ligne de rivière
        src_rect.x = TRUNK_POS;
        src_rect.w = TRUNK_LENGTH;
        dest_rect.w = TILE_WIDTH + 5;
        dest_rect.h = TILE_MOD_HEIGHT;
        int iter;
        for (int i = RIVER_TRUNK_NUMBER(game_line) - 1; i >= 0 ; i--){
            if (RIVER_DIRECTION(game_line) == 'd'){
                iter = RIVER_ITH_TRUNK_POSITION(game_line, i) - RIVER_ITH_TRUNK_SIZE(game_line, i);  // indice dans la ligne où il y a un morceau de bûche
                for (int j = RIVER_ITH_TRUNK_SIZE(game_line, i) - 1; j >= 0 ; j--){
                    dest_rect.y = i_line * TILE_MOD_HEIGHT;
                    dest_rect.x = (iter + THRESHOLD) * TILE_MOD_WIDTH + speed_sprite(RIVER_SPEED(game_line), i_line, clock_line, background_speed) + TILE_MOD_WIDTH/2;
                    

                    // Calcul de la transparence
                    Uint8 alpha = 255;
                    int pos_log = iter + 1;
                    if (pos_log >= MATRIX_WIDTH_ACCESS - 1) {  // disparition en fondu
                        if (pos_log >= MATRIX_WIDTH_ACCESS) {
                            alpha = 0;
                        } else {
                            int sp = speed_sprite(RIVER_SPEED(game_line), i_line, clock_line, background_speed);
                            alpha = (Uint8)(255 - sp);
                            if (alpha < 0) {alpha = 0;}
                        }
                        SDL_SetTextureAlphaMod(game->spriteset, alpha);
                    }
                    if (pos_log <= -THRESHOLD + 1) {  // apparition en fondu
                        if (pos_log <= -THRESHOLD) {
                            alpha = 0;
                        } else {
                            int sp = speed_sprite(RIVER_SPEED(game_line), i_line, clock_line, background_speed);
                            alpha = (Uint8)(50 + sp);
                            if (alpha > 255) {alpha = 255;}
                        }
                        SDL_SetTextureAlphaMod(game->spriteset, alpha);
                    }

                    // affichage normal
                    SDL_RenderCopyEx(game->renderer, game->spriteset, &src_rect, &dest_rect, -ROTATION_GROUND + LOG_ROTATION, NULL, SDL_FLIP_NONE);

                    // Réinitialiser l'alpha pour les autres morceaux
                    SDL_SetTextureAlphaMod(game->spriteset, 255);
                    
                    if (x == i_line) {
                        game->on_trunk = true;  // le joueur est sur un tronc
                        game->offset_trunk = (y + THRESHOLD)*TILE_MOD_WIDTH + speed_sprite(RIVER_SPEED(game_line), i_line, clock_line, background_speed) - SPRITE_WIDTH/4; 
                    }

                    iter ++;  // on incrémente l'indice pour le prochain morceau de bûche
                }
            }
            else {
                iter = RIVER_ITH_TRUNK_POSITION(game_line, i);  // indice dans la ligne où il y a un morceau de bûche
                for (int j = RIVER_ITH_TRUNK_SIZE(game_line, i) - 1; j >= 0 ; j--){
                    dest_rect.y = i_line * TILE_MOD_HEIGHT;
                    
                    dest_rect.x = (MATRIX_WIDTH_ACCESS - 1 - iter + THRESHOLD) * TILE_MOD_WIDTH - speed_sprite(RIVER_SPEED(game_line), i_line, clock_line, background_speed) + TILE_MOD_WIDTH/2;

                    // Calcul de la transparence pour les bûches de gauche
                    Uint8 alpha = 255;
                    int pos_log = MATRIX_WIDTH_ACCESS - iter;
                    if (pos_log <= 1) {  // disparition en fondu
                        if (pos_log <= 0) {
                            alpha = 0;
                        } else {
                            int sp = speed_sprite(RIVER_SPEED(game_line), i_line, clock_line, background_speed);
                            alpha = (Uint8)(255 - sp);
                            if (alpha < 0) {alpha = 0;}
                        }
                        SDL_SetTextureAlphaMod(game->spriteset, alpha);
                    }
                    if (pos_log >= MATRIX_WIDTH_ACCESS - 1) {  // apparition en fondu
                        if (pos_log >= MATRIX_WIDTH_ACCESS) {
                            alpha = 0;
                        } else {
                            int sp = speed_sprite(RIVER_SPEED(game_line), i_line, clock_line, background_speed);
                            alpha = (Uint8)(50 + sp);
                            if (alpha > 255) {alpha = 255;}
                        }
                        SDL_SetTextureAlphaMod(game->spriteset, alpha);
                    }

                    SDL_RenderCopyEx(game->renderer, game->spriteset, &src_rect, &dest_rect, -ROTATION_GROUND + LOG_ROTATION, NULL, SDL_FLIP_NONE);

                    // Réinitialiser l'alpha pour les autres morceaux
                    SDL_SetTextureAlphaMod(game->spriteset, 255);


                    if (x == i_line) {
                        game->on_trunk = true;  // le joueur est sur un tronc
                        game->offset_trunk = (y + THRESHOLD)*TILE_MOD_WIDTH - speed_sprite(RIVER_SPEED(game_line), i_line, clock_line, background_speed) + SPRITE_WIDTH; 
                    }

                    iter --;
                }
            }
        }
    }
    else if (IS_ROAD(game_line) && ROAD_CAR_NUMBER(game_line) != 0) {  // si c'est une ligne de route et qu'il y a au moins un véhicule
        int rotation = 0; // rotation des sprites pour matche la position de la map
        int type = ROAD_CAR_SIZE(game_line); // type de véhicule
        int ind;
        // Paramétrage des rectangles
        dest_rect.w = TILE_MOD_WIDTH*type;
        dest_rect.h = TILE_MOD_HEIGHT;
        dest_rect.y = i_line * TILE_MOD_HEIGHT; // on centre le sprite verticalement à la ligne
        SDL_Rect dest_rect2;  // pour la voiture qui entre dans l'écran, copie du rectangle aux bonnes dimensions

        bool condition_check = (x == i_line && !(game->is_moving && game->move_dy == -TILE_MOD_HEIGHT && game->move_progress >= game->move_steps / 2));  // si le joueur est sur la route et ne se déplace pas vers le haut avec la moitié du déplacement déjà fait
        condition_check = condition_check || (x == i_line - 1 && game->is_moving && game->move_dy == TILE_MOD_HEIGHT && game->move_progress >= game->move_steps / 2);  // si le joueur est au dessus de la route et se déplace vers le bas avec la moitié du déplacement déjà fait

        if (ROAD_DIRECTION(game_line) == 'd') {  // si la route va vers la droite
            // Sélection du sprite
            if (type == 1) {  // si c'est une voiture
                src_rect.x = CAR_RIGHT_POS;
                src_rect.w = CAR_RIGHT_LENGTH;
                rotation = -ROTATION_GROUND + CAR_RIGHT_ROTATION;
            }
            else if (type == 2) {  // si c'est un camion
                dest_rect.h = HEIGHT_MOD_TRUCK;
                dest_rect.y += OFFSET_TRUCK_Y;
                src_rect.x = TRUCK_RIGHT_POS;
                src_rect.w = TRUCK_RIGHT_LENGTH;
                rotation = -ROTATION_GROUND + TRUCK_RIGHT_ROTATION;
            }
            else if (type == 3) {  // si c'est un bus
                dest_rect.h = HEIGHT_MOD_TRUCK;
                dest_rect.y += OFFSET_BUS_Y;
                src_rect.x = BUS_POS;
                src_rect.w = BUS_LENGTH;
                rotation = -ROTATION_GROUND + BUS_RIGHT_ROTATION;
            } 

            dest_rect2 = dest_rect;
            
            // Placement du sprite
            // Pour chaque voiture/camion/bus
            for (int j = 0; j < ROAD_CAR_NUMBER(game_line); ++j) {
                // Calcul de la position horizontale de la voiture
                int base_position = ROAD_FIRST_CAR_POSITION(game_line) - j * ROAD_GAP(game_line) - j * ROAD_CAR_SIZE(game_line); // x du game_state
                base_position -= ROAD_CAR_SIZE(game_line)-1;  // pour correspondre au game_state

                if (base_position < 0) {
                    base_position += MATRIX_WIDTH_ACCESS ;  // Pour gérer la rotation des voitures (passage de droite à gauche)
                }

                // Calcul de la position finale
                dest_rect.x = (base_position + THRESHOLD) * TILE_MOD_WIDTH + speed_sprite(ROAD_SPEED(game_line), i_line, clock_line, background_speed);

                if (base_position >= MATRIX_WIDTH_ACCESS - THRESHOLD - 1) {
                    // Vérifier si la voiture est déjà dans save_exit_rects
                    bool already_in_list = false;
                    for (int k = 0; k < save_exit_rects[i_line].count; k++) {
                        if (save_exit_rects[i_line].save[k].id == j+ROAD_CAR_NUMBER(game_line)) {
                            already_in_list = true;
                            break;
                        }
                    }

                    // Ajouter la voiture à save_exit_rects si elle n'y est pas déjà
                    if (!already_in_list && save_exit_rects[i_line].count < MATRIX_WIDTH) {
                    //voiture entrante
                        int add = base_position - (MATRIX_WIDTH_ACCESS - THRESHOLD - 1); // pour gérer la première apparition
                        if (add != 0 || (clock_line[i_line]) % (background_speed * (SPEED(ROAD_SPEED(game_line)) + 1)) != 0) {
                            add ++; 
                        }
                        dest_rect2.x = 0;
                        ind = save_exit_rects[i_line].count;
                        save_exit_rects[i_line].save[ind].rect = dest_rect2;
                        save_exit_rects[i_line].save[ind].active = 1;
                        save_exit_rects[i_line].save[ind].id = j+ROAD_CAR_NUMBER(game_line);
                        save_exit_rects[i_line].count++;
                        save_exit_rects[i_line].save[ind].x_save = -THRESHOLD-2+add;
                    }
                    
                }

                // Vérifier si la voiture atteint la dernière case
                if (base_position == MATRIX_WIDTH_ACCESS - 1) {
                    // Vérifier si la voiture est déjà dans save_exit_rects
                    bool already_in_list = false;
                    for (int k = 0; k < save_exit_rects[i_line].count; k++) {
                        if (save_exit_rects[i_line].save[k].id == j) {
                            already_in_list = true;
                            break;
                        }
                    }

                    // Ajouter la voiture à save_exit_rects si elle n'y est pas déjà
                    if (!already_in_list && save_exit_rects[i_line].count < MATRIX_WIDTH) {
                        // voiture sortante
                        ind = save_exit_rects[i_line].count;
                        save_exit_rects[i_line].save[ind].rect = dest_rect;
                        save_exit_rects[i_line].save[ind].active = 1;
                        save_exit_rects[i_line].save[ind].id = j;
                        save_exit_rects[i_line].count++;
                        save_exit_rects[i_line].save[ind].x_save = MATRIX_WIDTH_ACCESS - 2;
                    }
                } else {
                    dest_rect.x -= TILE_MOD_WIDTH/2; // pour recentrer la voiture sur la case
                    // Rendu des voitures normales
                    SDL_RenderCopyEx(game->renderer, game->spriteset, &src_rect, &dest_rect, rotation, NULL, SDL_FLIP_NONE);
                    
                    // Affichage de la hitbox de la voiture
                    // SDL_SetRenderDrawColor(game->renderer, 255, 0, 0, 255);
                    // SDL_RenderDrawRect(game->renderer, &dest_rect);
                    //render_rect_sprites_debug(game->renderer, game, 0);

                    // Gestions des collisions
                    if (condition_check) {
                        if (check_collision_with_player(game, &dest_rect) == true) {
                            game->dead = true;  // le joueur est mort
                        } else {
                            // Vérifier si le joueur est dans la case suivante selon le déplacement du sprite dynamique
                            int next_x = dest_rect.x + TILE_MOD_WIDTH;
                            int next_y = dest_rect.y;

                            SDL_Rect next_rect = {next_x, next_y, dest_rect.w, dest_rect.h};
                            if (check_collision_with_player(game, &next_rect)) {
                                if (type == 3) {
                                    play_sound_once(game->bell_tram_sound);  // Jouer le son de la clochette
                                } else {
                                    play_sound_once(game->klaxon_sound);  // Jouer le son du klaxon
                                }
                            }
                        }
                    }
                }
            }
            // Gérer les voitures qui sortent de l'écran
            for (int k = 0; k < save_exit_rects[i_line].count; k++) {
                if (save_exit_rects[i_line].save[k].active) {

                    // simule avancée du game_state
                    if ((clock_line[i_line]) % (background_speed * (SPEED(ROAD_SPEED(game_line)) + 1)) == 0) {
                        save_exit_rects[i_line].save[k].x_save ++;
                    }

                    // Faire avancer la voiture en fonction de sa vitesse
                    save_exit_rects[i_line].save[k].rect.x = (save_exit_rects[i_line].save[k].x_save + THRESHOLD) * TILE_MOD_WIDTH + speed_sprite(ROAD_SPEED(game_line), i_line, clock_line, background_speed);

                    // Vérifier si la voiture est complètement hors de l'écran ou entre dans la zone jouable
                    if (save_exit_rects[i_line].save[k].rect.x > RECTANGLE_BOTTOM_RIGHT_X + TILE_MOD_WIDTH || (save_exit_rects[i_line].save[k].x_save < 9 && save_exit_rects[i_line].save[k].x_save >= 0)) {
                        // Supprimer complètement la voiture de la structure
                        for (int m = k; m < save_exit_rects[i_line].count - 1; m++) {
                            save_exit_rects[i_line].save[m] = save_exit_rects[i_line].save[m + 1]; // Décaler les voitures suivantes
                        }
                        save_exit_rects[i_line].count--; // Réduire le compteur
                        k--; // Réajuster l'indice après suppression
                    } else {
                        save_exit_rects[i_line].save[k].rect.x -= TILE_MOD_WIDTH/2; // pour recentrer la voiture sur la case
                        // Rendu de la voiture
                        SDL_RenderCopyEx(game->renderer, game->spriteset, &src_rect, &save_exit_rects[i_line].save[k].rect, rotation, NULL, SDL_FLIP_NONE);;
                        
                        if (condition_check) {
                            if (check_collision_with_player(game, &save_exit_rects[i_line].save[k].rect) == true) {
                                game->dead = true;  // le joueur est mort
                            }
                        }
                    }
                }
            }
        }
        else if (ROAD_DIRECTION(game_line) == 'g') {  // si la voiture va vers la gauche
            // Sélection du sprite
            if (type == 1) {  // si c'est une voiture
                src_rect.x = CAR_LEFT_POS;
                src_rect.w = CAR_LEFT_LENGTH;
                rotation = -ROTATION_GROUND + CAR_LEFT_ROTATION;
            }
            else if (type == 2) {  // si c'est un camion
                dest_rect.h = HEIGHT_MOD_TRUCK;
                dest_rect.y += OFFSET_TRUCK_Y;
                src_rect.x = TRUCK_LEFT_POS;
                src_rect.w = TRUCK_LEFT_LENGTH;
                rotation = -ROTATION_GROUND + TRUCK_LEFT_ROTATION;
            }
            else if (type == 3) {  // si c'est un tram :)
                dest_rect.h = HEIGHT_MOD_TRUCK;
                dest_rect.y += OFFSET_TRAM_Y;
                src_rect.x = TRAM_POS;
                src_rect.w = TRAM_LENGTH;
                rotation = -ROTATION_GROUND + TRAM_LEFT_ROTATION;
            }

            dest_rect2 = dest_rect;

            // Placement du sprite
            // Pour chaque voiture/camion/bus
            for (int j = 0; j < ROAD_CAR_NUMBER(game_line); ++j) {
                // Calcul de la position horizontale de la voiture
                int base_position = ROAD_FIRST_CAR_POSITION(game_line) + j * ROAD_GAP(game_line) + j * ROAD_CAR_SIZE(game_line); // x du game_state

                if (base_position > 9) {
                    base_position -= MATRIX_WIDTH_ACCESS ;  // Pour gérer la rotation des voitures
                }

                // Calcul de la position finale
                dest_rect.x = (base_position + THRESHOLD) * TILE_MOD_WIDTH - speed_sprite(ROAD_SPEED(game_line), i_line, clock_line, background_speed);
                

                if (base_position <= THRESHOLD) {
                    // Vérifier si la voiture est déjà dans save_exit_rects
                    bool already_in_list = false;
                    for (int k = 0; k < save_exit_rects[i_line].count; k++) {
                        if (save_exit_rects[i_line].save[k].id == j+ROAD_CAR_NUMBER(game_line)) {
                            already_in_list = true;
                            break;
                        }
                    }

                    // Ajouter la voiture à save_exit_rects si elle n'y est pas déjà
                    if (!already_in_list && save_exit_rects[i_line].count < MATRIX_WIDTH) {
                    //voiture entrante
                        int add = base_position - THRESHOLD; // pour gérer la première apparition
                        if (add != 0 || (clock_line[i_line]) % (background_speed * (SPEED(ROAD_SPEED(game_line)) + 1)) != 0) {
                            add --; 
                        }
                        dest_rect2.x = 0;
                        ind = save_exit_rects[i_line].count;
                        save_exit_rects[i_line].save[ind].rect = dest_rect2;
                        save_exit_rects[i_line].save[ind].active = 1;
                        save_exit_rects[i_line].save[ind].id = j+ROAD_CAR_NUMBER(game_line);
                        save_exit_rects[i_line].count++;
                        save_exit_rects[i_line].save[ind].x_save = add + MATRIX_WIDTH_ACCESS + THRESHOLD + 1;
                    }
                    
                }


                // Vérifier si la voiture atteint la première case
                if (base_position == 0) {
                    // Vérifier si la voiture est déjà dans save_exit_rects
                    bool already_in_list = false;
                    for (int k = 0; k < save_exit_rects[i_line].count; k++) {
                        if (save_exit_rects[i_line].save[k].id == j) {
                            already_in_list = true;
                            break;
                        }
                    }

                    // Ajouter la voiture à save_exit_rects si elle n'y est pas déjà
                    if (!already_in_list && save_exit_rects[i_line].count < MATRIX_WIDTH) {
                        // voiture sortante
                        int ind = save_exit_rects[i_line].count;
                        save_exit_rects[i_line].save[ind].rect = dest_rect;
                        save_exit_rects[i_line].save[ind].active = 1;
                        save_exit_rects[i_line].save[ind].id = j; // Attribuer l'identifiant à la voiture
                        save_exit_rects[i_line].count++;
                        save_exit_rects[i_line].save[ind].x_save = 1;
                    }
                } else {
                    dest_rect.x += TILE_MOD_WIDTH/2; // pour recentrer la voiture sur la case
                    // Rendu de la voiture
                    SDL_RenderCopyEx(game->renderer, game->spriteset, &src_rect, &dest_rect, rotation, NULL, SDL_FLIP_NONE);
                    
                    // Affichage de la hitbox de la voiture
                    // SDL_SetRenderDrawColor(game->renderer, 255, 0, 0, 255);
                    // SDL_RenderDrawRect(game->renderer, &dest_rect);
                    //render_rect_sprites_debug(game->renderer, game, 0);

                    // Gestions des collisions
                    if (condition_check) {
                        if (check_collision_with_player(game, &dest_rect) == true) {
                            game->dead = true;  // le joueur est mort
                        } else {
                            // Vérifier si le joueur est dans la case suivante selon le déplacement du sprite dynamique
                            int next_x = dest_rect.x + (ROAD_DIRECTION(game_line) == 'd' ? TILE_MOD_WIDTH : -TILE_MOD_WIDTH);
                            int next_y = dest_rect.y;

                            SDL_Rect next_rect = {next_x, next_y, dest_rect.w, dest_rect.h};
                            if (check_collision_with_player(game, &next_rect)) {
                                if (type == 3) {
                                    play_sound_once(game->bell_tram_sound);  // Jouer le son de la clochette
                                } else {
                                    play_sound_once(game->klaxon_sound);  // Jouer le son du klaxon
                                }
                            }
                        }
                    }
                }
            }
            // Supprimer et gérer les voitures qui sortent de l'écran
            for (int k = 0; k < save_exit_rects[i_line].count; k++) {
                if (save_exit_rects[i_line].save[k].active) {

                    // simule avancée du game_state
                    if ((clock_line[i_line]) % (background_speed * (SPEED(ROAD_SPEED(game_line)) + 1)) == 0) {
                        save_exit_rects[i_line].save[k].x_save --;
                    }

                    // Faire avancer la voiture en fonction de sa vitesse
                    save_exit_rects[i_line].save[k].rect.x = (save_exit_rects[i_line].save[k].x_save + THRESHOLD) * TILE_MOD_WIDTH - speed_sprite(ROAD_SPEED(game_line), i_line, clock_line, background_speed);

                    // Vérifier si la voiture est complètement hors de l'écran ou entre dans la zone jouable
                    if (save_exit_rects[i_line].save[k].rect.x < RECTANGLE_TOP_LEFT_X + - 5*TILE_MOD_WIDTH || (save_exit_rects[i_line].save[k].x_save <= 9 && save_exit_rects[i_line].save[k].x_save > 0)) {
                        // Supprimer complètement la voiture de la structure
                        for (int m = k; m < save_exit_rects[i_line].count - 1; m++) {
                            save_exit_rects[i_line].save[m] = save_exit_rects[i_line].save[m + 1]; // Décaler les voitures suivantes
                        }
                        save_exit_rects[i_line].count--; // Réduire le compteur
                        k--; // Réajuster l'indice après suppression
                    } else {
                        save_exit_rects[i_line].save[k].rect.x += TILE_MOD_WIDTH/2; // pour recentrer la voiture sur la case
                        // Rendu de la voiture
                        SDL_RenderCopyEx(game->renderer, game->spriteset, &src_rect, &save_exit_rects[i_line].save[k].rect, rotation, NULL, SDL_FLIP_NONE);
                        
                        if (condition_check) {
                            if (check_collision_with_player(game, &save_exit_rects[i_line].save[k].rect) == true) {
                                game->dead = true;  // le joueur est mort
                            }
                        }

                    }
                }
            }
        }
    }
}

// Fonction pour afficher le feu
void render_light(struct Game *game, int i_line, int timer) {
    SDL_Rect light_rect = game->lights_rect;
    light_rect.w = LIGHT_WIDTH;
    light_rect.h = LIGHT_HEIGHT;

    SDL_Rect source_rect = {0, 0, LIGHT_IMAGE_W, LIGHT_IMAGE_H};  // Rectangle source pour les feux
    if (timer < WARNING_TRAIN) {
        source_rect.x = LIGHT_IMAGE_W;  // on prend la deuxième image du sprite si on veut le feu rouge
    }

    light_rect.x = ((MATRIX_WIDTH / 2) * TILE_MOD_WIDTH) - (LIGHT_WIDTH / 2);
    light_rect.y = (i_line * TILE_MOD_WIDTH);
    SDL_RenderCopyEx(game->renderer, game->lights, &source_rect, &light_rect, COUNTER_ROTATION_SPRITE, NULL, SDL_FLIP_NONE);
}


void render_sprites_and_collide(struct Game *game, int *tiles, int y_offset, int x_offset, char game_state[GS_HEIGHT][GS_WIDTH], int clock_line[GS_HEIGHT], int train_exit_pos_line[GS_HEIGHT], SaveRectList save_exit_rects[GS_HEIGHT], int background_speed, int coin_map[MATRIX_HEIGHT_ACCESS][MATRIX_WIDTH_ACCESS]) {
    // Création d'une texture temporaire transparente
    SDL_Texture *sprite_texture = SDL_CreateTexture(
        game->renderer, 
        SDL_PIXELFORMAT_RGBA8888, 
        SDL_TEXTUREACCESS_TARGET, 
        MATRIX_WIDTH * TILE_MOD_WIDTH, 
        MATRIX_HEIGHT * TILE_MOD_HEIGHT
    );

    if (!sprite_texture) {
        SDL_LogError(SDL_LOG_CATEGORY_APPLICATION, "Error creating temporary sprite texture: %s\n", SDL_GetError());
        return;
    }

    // Définir la texture comme transparente
    SDL_SetTextureBlendMode(sprite_texture, SDL_BLENDMODE_BLEND);
    SDL_SetRenderTarget(game->renderer, sprite_texture);
    SDL_SetRenderDrawColor(game->renderer, 0, 0, 0, 0); // Couleur transparente
    SDL_RenderClear(game->renderer);

    adapt_main_sprite_collision(game);
    game->on_trunk = false;  // réinitialisation de la variable on_trunk
    game->offset_trunk = 0;  // réinitialisation de la variable offset_trunk

    // Gestion des buches à l'aide de la p_matrix
    char p_matrix[MATRIX_HEIGHT_ACCESS][MATRIX_WIDTH_ACCESS];
    create_print_game_state(GS_HEIGHT, GS_WIDTH, game_state, p_matrix);

    // Dessiner les sprites sur la texture temporaire
    // Ordre d'affichage : commencer par les éléments du haut puis finir avec ceux du bas et faire de gauche à droite sur une ligne
    // Rappel : le seuil (threshold) est le nombre de cases sur chaque côtés où le joueur ne peut pas aller
    for (int i = 0; i < MATRIX_HEIGHT; i++) {
        if (IS_STATIC(game_state[i])) {  // Sprite statique sur la ligne
            for (int j = 0; j < MATRIX_WIDTH; j++) {
            // Sprite statique sur la case
            if (j >= THRESHOLD && j < MATRIX_WIDTH - THRESHOLD) {
                render_static_sprite(game, i, j, game_state, coin_map);
            }
            }
        } else if (IS_DYNAMIC(game_state[i])) {  // Sprite dynamique sur la ligne
            render_dynamics_sprite_and_collisions(game, game_state[i], i, clock_line, train_exit_pos_line, save_exit_rects, background_speed);  // afficher le sprite dynamique et gérer les collisions
            // affichage du feu
            if (IS_TRAIN(game_state[i])) {
                int timer = TRAIN_TIMER(game_state[i]);
                render_light(game, i, timer);
            }
            if (IS_RIVER(game_state[i])) {
                if (p_matrix[x][y] == '~' && !game->is_moving) {
                    game->dead = true;
                    play_sound_once(game->plouf_sound);
                }
            }
        }

        if (x == i && !game->dead) {  // si le joueur est sur la ligne
            render_main_sprite(game);  // afficher le sprite principal (après obstacles dynamiques pour qu'il soit au dessus des bûches)
        }
    }


    // Afficher le sprite de l'oeuf si mort
    if (game->dead) {
        SDL_RenderCopyEx(game->renderer, game->sprite_egg_image, NULL, &game->sprite_egg_rect, ROTATION_GROUND, NULL, SDL_FLIP_NONE);
    }
    
    // Revenir au rendu principal
    SDL_SetRenderTarget(game->renderer, NULL);

    // Appliquer la texture temporaire sur le sol avec rotation et décalage
    SDL_Rect dest_rect_final = {
        ((SCREEN_WIDTH - MATRIX_WIDTH * TILE_MOD_WIDTH) / 2) + x_offset,
        ((SCREEN_HEIGHT - MATRIX_HEIGHT * TILE_MOD_HEIGHT) / 2) + y_offset - (TILE_MOD_HEIGHT / 2),
        MATRIX_WIDTH * TILE_MOD_WIDTH,
        MATRIX_HEIGHT * TILE_MOD_HEIGHT
    };

    SDL_RenderCopyEx(game->renderer, sprite_texture, NULL, &dest_rect_final, ROTATION_GROUND, NULL, SDL_FLIP_NONE);

    // Libérer la texture temporaire
    SDL_DestroyTexture(sprite_texture);
}

// Sert à voir le rectangle des sprites (qui ne sont pas forcément sur le sprite en raison de la rotation)
void render_rect_sprites_debug(SDL_Renderer *renderer, struct Game *game, int color) {  // TEMPORAIRE
    SDL_Rect marker_rect;

    // Centrer le rectangle sur le sprite et l'afficher
    marker_rect.x = game->sprite_collision_rect.x;
    marker_rect.y = game->sprite_collision_rect.y;
    marker_rect.w = game->sprite_collision_rect.w;
    marker_rect.h = game->sprite_collision_rect.h;

    // Définir la couleur rouge
    if (color == 1) {
        SDL_SetRenderDrawColor(renderer, 0, 255, 0, 255);
    } else if (color == 2) {
        SDL_SetRenderDrawColor(renderer, 0, 0, 255, 255);
    } else {
        SDL_SetRenderDrawColor(renderer, 255, 0, 0, 255);
    }

    // Dessiner le rectangle
    SDL_RenderDrawRect(renderer, &marker_rect);
}
