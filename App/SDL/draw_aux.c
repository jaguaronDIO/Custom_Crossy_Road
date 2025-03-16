#include "draw_aux.h"
#include "main_sdl.h"

// Permet de tracer un rectangle creux avec une certaine épaisseur
void DrawRectThick(SDL_Renderer *renderer, SDL_Rect rect, int thickness) {
    for (int i = 0; i < thickness; i++) {
        SDL_RenderDrawRect(renderer, &rect);
        rect.x++;
        rect.y++;
        rect.w -= 2;
        rect.h -= 2;
    }
}

void render_tiles(struct Game *game, int *tiles) {

    // Création d'une texture intermédiaire pour les tuiles du sol
    SDL_Texture *tile_texture = SDL_CreateTexture(game->renderer, SDL_PIXELFORMAT_RGBA8888, SDL_TEXTUREACCESS_TARGET, MATRIX_WIDTH * TILE_WIDTH, MATRIX_HEIGHT * TILE_HEIGHT);
    if (!tile_texture) {
        SDL_LogError(SDL_LOG_CATEGORY_APPLICATION, "Error creating tile texture: %s\n", SDL_GetError());
        return;
    }

    SDL_SetRenderTarget(game->renderer, tile_texture);

    SDL_Rect src_rect = {0, 0, TILE_HEIGHT, TILE_WIDTH};  // Rectangle source pour les tuiles
    SDL_Rect dest_rect = {0, 0, TILE_HEIGHT, TILE_WIDTH}; // Rectangle destination pour les tuiles (taille identique)

    for (int i = 0; i < MATRIX_HEIGHT; ++i) {
        for (int j = 0; j < MATRIX_WIDTH; ++j) {
            int tile_index = i * MATRIX_WIDTH + j;  // à changer si changement de structure de données

            // déplacement du rectangle source en fonction du type de tuile voulu
            src_rect.x = TILE_WIDTH * tiles[tile_index];
                 
            // déplacement du rectangle destination au fur et à mesure du placement
            dest_rect.x = j * TILE_WIDTH;
            dest_rect.y = i * TILE_HEIGHT;
            
            // applique la texture sur le rendu temporaire
            SDL_RenderCopy(game->renderer, game->tileset, &src_rect, &dest_rect);
        }
    }

    // on va appliquer le sol final sur le rendu principal
    SDL_SetRenderTarget(game->renderer, NULL);

    SDL_Rect dest_rect_final = {  // centrage
        (SCREEN_WIDTH - MATRIX_WIDTH * TILE_WIDTH) / 2,
        (SCREEN_HEIGHT - MATRIX_HEIGHT * TILE_HEIGHT) / 2,
        MATRIX_WIDTH * TILE_WIDTH,
        MATRIX_HEIGHT * TILE_HEIGHT
    };

    // tourner les tuiles de x degrés
    SDL_RenderCopyEx(game->renderer, tile_texture, NULL, &dest_rect_final, ROTATION, NULL, SDL_FLIP_NONE);
    // libérer la texture temporaire
    SDL_DestroyTexture(tile_texture);

    // Définir la couleur pour le rectangle qui contourne le jeu (gris)
    SDL_SetRenderDrawColor(game->renderer, 169, 169, 169, 255);

    // Tracer le rectangle creux
    SDL_Rect outer_rect = {0, 0, SCREEN_WIDTH, SCREEN_HEIGHT};
    SDL_RenderDrawRect(game->renderer, &outer_rect);

    // Définir la couleur pour le centre (transparent)
    SDL_SetRenderDrawColor(game->renderer, 0, 0, 0, 0);

    // Tracer le rectangle intérieur (creux)
    SDL_Rect inner_rect = {
        (SCREEN_WIDTH - MATRIX_WIDTH * TILE_WIDTH) / 2,
        (SCREEN_HEIGHT - MATRIX_HEIGHT * TILE_HEIGHT) / 2,
        MATRIX_WIDTH * TILE_WIDTH,
        MATRIX_HEIGHT * TILE_HEIGHT
    };
    SDL_RenderDrawRect(game->renderer, &inner_rect);
}
