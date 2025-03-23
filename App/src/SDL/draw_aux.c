#include "draw_aux.h"
#include "main_sdl.h"
#include <SDL2/SDL_pixels.h>
#include <SDL2/SDL_render.h>

// Permet de tracer un rectangle creux avec une certaine épaisseur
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
        ((SCREEN_WIDTH - MATRIX_WIDTH * TILE_WIDTH) / 2) + x_offset,
        ((SCREEN_HEIGHT - MATRIX_HEIGHT * TILE_HEIGHT) / 2) + y_offset - (TILE_HEIGHT / 2),
        MATRIX_WIDTH * TILE_WIDTH,
        MATRIX_HEIGHT * TILE_HEIGHT
    };

    // tourner les tuiles de x degrés
    SDL_RenderCopyEx(game->renderer, tile_texture, NULL, &dest_rect_final, ROTATION, NULL, SDL_FLIP_NONE);
    // libérer la texture temporaire
    SDL_DestroyTexture(tile_texture);
}

void render_sprite(struct Game *game, int y_offset, int x_offset) {

    // Création d'une texture intermédiaire pour les tuiles du sol
    SDL_Texture *sprite_texture = SDL_CreateTexture(game->renderer, SDL_PIXELFORMAT_RGBA8888, SDL_TEXTUREACCESS_TARGET, MATRIX_WIDTH * TILE_WIDTH, MATRIX_HEIGHT * TILE_HEIGHT);
    if (!sprite_texture) {
        SDL_LogError(SDL_LOG_CATEGORY_APPLICATION, "Error creating tile texture: %s\n", SDL_GetError());
        return;
    }

    SDL_SetRenderTarget(game->renderer, sprite_texture);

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
                dest_rect.x = j * TILE_WIDTH;
                dest_rect.y = (i - 0.5) * TILE_HEIGHT;
                pret = 3;
                SDL_RenderCopy(game->renderer, game->spriteset, &src_rect, &dest_rect);
            }
            else if((i%6 == 2 || i%6 == 3) && pret == 0) {
                dest_rect.w = TILE_WIDTH*2;
                dest_rect.h = TILE_HEIGHT;
                dest_rect.x = j * TILE_WIDTH;
                dest_rect.y = i * TILE_HEIGHT;
                pret = 2;
                SDL_RenderCopy(game->renderer, game->spriteset, &src_rect, &dest_rect);
            }
            else if(i%6 == 4 && pret == 0) {
                dest_rect.w = TILE_WIDTH*10;
                dest_rect.h = TILE_HEIGHT*2;
                dest_rect.x = j * TILE_WIDTH*1.5;
                dest_rect.y = (i - 0.5) * TILE_HEIGHT;
                pret = 10;
                SDL_RenderCopy(game->renderer, game->spriteset, &src_rect, &dest_rect);
            }
            else if (pret == 0)  {
                dest_rect.w = TILE_WIDTH;
                dest_rect.h = TILE_HEIGHT;
                dest_rect.x = j * TILE_WIDTH;
                dest_rect.y = i * TILE_HEIGHT;
                pret = 1;
                SDL_RenderCopy(game->renderer, game->spriteset, &src_rect, &dest_rect);
    
            }
            else {
                pret -= 1;
            }
        }
    }

    // on va appliquer le sol final sur le rendu principal
    SDL_SetRenderTarget(game->renderer, NULL);
    
    SDL_Rect dest_rect_final = {  // centrage
        ((SCREEN_WIDTH - MATRIX_WIDTH * TILE_WIDTH) / 2) + x_offset,
        ((SCREEN_HEIGHT - MATRIX_HEIGHT * TILE_HEIGHT) / 2) + y_offset - (TILE_HEIGHT / 2),
        MATRIX_WIDTH * TILE_WIDTH,
        MATRIX_HEIGHT * TILE_HEIGHT
    };

    // tourner les tuiles de x degrés
    SDL_RenderCopyEx(game->renderer, sprite_texture, NULL, &dest_rect_final, ROTATION, NULL, SDL_FLIP_NONE);
    // libérer la texture temporaire
    SDL_DestroyTexture(sprite_texture);
}

void ground_edge_rect(struct Game *game) {
    // Tracer un rectangle autour de la fenêtre
    SDL_SetRenderDrawColor(game->renderer, 20, 60, 150, 255);
    SDL_Rect outer_rect = { 0, 0, SCREEN_WIDTH, SCREEN_HEIGHT };
    DrawRectEmpty(game->renderer, outer_rect, RECTANGLE_HEIGHT, RECTANGLE_WIDTH);
}
