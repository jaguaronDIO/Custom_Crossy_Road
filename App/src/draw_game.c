#include "draw_game.h"


void render_ground(struct Game *game, int *tiles, int y_offset, int x_offset) {
    
}


// Sert à voir le rectangle des sprites (qui ne sont pas forcément sur le sprite en raison de la rotation)
void render_rect_sprites_debug(SDL_Renderer *renderer, struct Game *game) {  // TEMPORAIRE
    SDL_Rect marker_rect;

    // Centrer le rectangle sur le sprite et l'afficher
    marker_rect.x = game->sprite_rect.x;
    marker_rect.y = game->sprite_rect.y;
    marker_rect.w = game->sprite_rect.w;
    marker_rect.h = game->sprite_rect.h;

    // Définir la couleur rouge
    SDL_SetRenderDrawColor(renderer, 255, 0, 0, 255);

    // Dessiner le rectangle
    SDL_RenderDrawRect(renderer, &marker_rect);
}
