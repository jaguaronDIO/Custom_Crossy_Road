#include "draw_aux.h"
#include "main_sdl.h"
#include "main_loop.h"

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

void render_tiles(struct Game *game, int *tiles, int y_offset, int x_offset) {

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

            // si c'est en dehors de la matrice de jeu accessible par le joueur
            int threshold = (int)(MATRIX_WIDTH - MATRIX_WIDTH_ACCESS) / 2;
            if (j < threshold || j >= MATRIX_WIDTH - threshold) {
                SDL_RenderCopy(game->renderer, game->black, NULL, &dest_rect);
            }
        }
    }

    render_sprites(game);  // Affiche les sprites sur le sol

    // on va appliquer la fenetre final sur le rendu principal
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

void render_sprites(struct Game *game) {
    // Attention à l'ordre d'affichage (commencer par les éléments du haut puis finir avec ceux du bas)
    for (int i=0; i<MATRIX_HEIGHT; i++) {  // pour chaque ligne de la matrice
        if (i == sprite_y_matrix) {
            // Affiche le sprite principal
            SDL_RenderCopy(game->renderer, game->sprite_image, NULL, &game->sprite_rect);
        }
    }
    
}
