#include "draw_aux.h"
#include "main_sdl.h"
#include "main_loop.h"
#include <SDL2/SDL_pixels.h>
#include <SDL2/SDL_render.h>

// Permet de tracer un rectangle partant du bord de l'écran et creux d'une certaine hauteur et largeur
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



void render_sprite(struct Game *game, int* gameset, int clock) {

    SDL_Rect src_rect = {0, 0, 600, 400};  // Rectangle source pour les tuiles
    SDL_Rect dest_rect = {0, 0, TILE_HEIGHT, TILE_WIDTH}; // Rectangle destination pour les tuiles (taille identique)

    int pret = 0;
    for (int i = 0; i < MATRIX_HEIGHT; ++i) {
        for (int j = 0; j < MATRIX_WIDTH; ++j) {
            
            // déplacement du rectangle source en fonction du type de tuile voulu
            src_rect.x = (600 * i)%3600;
            if ((i%6 == 0 || i%6 == 1) && pret == 0){
                dest_rect.w = TILE_WIDTH*3;
                dest_rect.h = TILE_HEIGHT*2;
                if (i%6 == 1){
                    dest_rect.x = j * TILE_WIDTH - clock%128;
                }
                else {
                    dest_rect.x = j * TILE_WIDTH  + clock%128;
                }
                dest_rect.y = (i) * TILE_HEIGHT;
                pret = 3;
                SDL_RenderCopyEx(game->renderer, game->spriteset, &src_rect, &dest_rect, -ROTATION-15, NULL, SDL_FLIP_NONE);
            }
            else if((i%6 == 2 || i%6 == 3) && pret == 0) {
                dest_rect.w = TILE_WIDTH*2;
                dest_rect.h = TILE_HEIGHT;
                if (i%6 == 2) {
                    dest_rect.x = j * TILE_WIDTH - clock%128;

                }
                else {
                    dest_rect.x = j * TILE_WIDTH + clock%128;
                }
                dest_rect.y = (i + 1) * TILE_HEIGHT ;
                pret = 2;
                SDL_RenderCopyEx(game->renderer, game->spriteset, &src_rect, &dest_rect, -25, NULL, SDL_FLIP_NONE);
            }
            else if(i%6 == 4 && pret == 0) {
                dest_rect.w = TILE_WIDTH*10;
                dest_rect.h = TILE_HEIGHT*5;
                dest_rect.x = j * TILE_WIDTH +2*clock%128;
                dest_rect.y = (i+0.2) * TILE_HEIGHT ;
                pret = 10;
                SDL_RenderCopyEx(game->renderer, game->spriteset, &src_rect, &dest_rect, -20, NULL, SDL_FLIP_NONE);
            }
            else if (pret == 0)  {
                dest_rect.w = TILE_WIDTH*4.5;
                dest_rect.h = TILE_HEIGHT*2;
                dest_rect.x = j * TILE_WIDTH +2*clock%128;
                dest_rect.y = (i-0.2) * TILE_HEIGHT;
                pret = 1;
                SDL_RenderCopyEx(game->renderer, game->spriteset, &src_rect, &dest_rect, -22, NULL, SDL_FLIP_NONE);
            }
            else {
                pret -= 1;
            }
        } 
    }
    SDL_SetRenderTarget(game->renderer, NULL);
}


void render_sprites(struct Game *game, int line, int col, int threshold, char game_state[MATRIX_HEIGHT_ACCESS][GS_WIDTH]) {
    // Attention à l'ordre d'affichage (commencer par les éléments du haut puis finir avec ceux du bas)
    int ind_gs_j = col - threshold;  // indice de la matrice game_state
    col --;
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

    // Affichage du personnage principal
    if (line == sprite_y_matrix) {
        SDL_RenderCopy(game->renderer, game->sprite_image, NULL, &game->sprite_rect);
    }
}

void render_tiles(struct Game *game, int *tiles, int y_offset, int x_offset, char game_state[MATRIX_HEIGHT_ACCESS][GS_WIDTH], int clock) {

    // Création d'une texture intermédiaire pour les tuiles du sol
    SDL_Texture *tile_texture = SDL_CreateTexture(game->renderer, SDL_PIXELFORMAT_RGBA8888, SDL_TEXTUREACCESS_TARGET, MATRIX_WIDTH * TILE_MOD_WIDTH, MATRIX_HEIGHT * TILE_MOD_HEIGHT);
    if (!tile_texture) {
        SDL_LogError(SDL_LOG_CATEGORY_APPLICATION, "Error creating tile texture: %s\n", SDL_GetError());
        return;
    }

    SDL_SetRenderTarget(game->renderer, tile_texture);

    SDL_Rect src_rect = {0, 0, TILE_HEIGHT, TILE_WIDTH};  // Rectangle source pour les tuiles
    SDL_Rect dest_rect = {0, 0, TILE_MOD_HEIGHT, TILE_MOD_WIDTH}; // Rectangle destination pour les tuiles

    for (int i = 0; i < MATRIX_HEIGHT; ++i) {
        for (int j = 0; j < MATRIX_WIDTH; ++j) {
            int tile_index = i * MATRIX_WIDTH + j;
            // déplacement du rectangle source en fonction du type de tuile voulu
            src_rect.x = TILE_WIDTH * tiles[tile_index];
                 
            // déplacement du rectangle destination au fur et à mesure du placement
            dest_rect.x = j * TILE_MOD_WIDTH;
            dest_rect.y = i * TILE_MOD_HEIGHT;
            
            // applique la texture sur le rendu temporaire
            SDL_RenderCopy(game->renderer, game->tileset, &src_rect, &dest_rect);

            int threshold = (int)(MATRIX_WIDTH - MATRIX_WIDTH_ACCESS) / 2;

            // si c'est en dehors de la matrice de jeu accessible par le joueur
            if (j < threshold || j >= MATRIX_WIDTH - threshold) {
                SDL_RenderCopy(game->renderer, game->black, NULL, &dest_rect);  // ajout de la texture noire par dessus
            }
            else {
                // si on est dans la partie jouable, afficher les sprites statiques
                render_sprites(game, i, j, threshold, game_state);  // Affiche les sprites sur le sol de la ligne
            }
            }
    }
    // les deux boucles sont séparées pour éviter que le sol de la tuile suivante n'écrase les sprites
    

    // on va appliquer la fenetre final sur le rendu principal
    render_sprite(game, tiles, clock);  // Affiche les sprites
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


void ground_edge_rect(struct Game *game) {
    // Tracer un rectangle autour de la fenêtre
    SDL_SetRenderDrawColor(game->renderer, 20, 60, 150, 255);
    SDL_Rect outer_rect = { 0, 0, SCREEN_WIDTH, SCREEN_HEIGHT };
    DrawRectEmpty(game->renderer, outer_rect, RECTANGLE_HEIGHT, RECTANGLE_WIDTH);
}

