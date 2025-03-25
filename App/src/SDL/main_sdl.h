#ifndef MAIN_SDL_H
#define MAIN_SDL_H

// Inclusion des librairies
#include <SDL2/SDL.h>
#include <SDL2/SDL_image.h>
#include <SDL2/SDL_ttf.h>
#include <SDL2/SDL_mixer.h>
#include <stdbool.h>
#include <stdio.h>
#include <time.h>
#include <stdlib.h>

// Valeurs par défaut pour la fenêtre (SCREEN_WIDTH et SCREEN_HEIGHT)
#define WINDOW_TITLE "Crossy Road"
extern int SCREEN_WIDTH;  // il faut mettre extern car elle sera utilisée dans plusieurs fichiers
extern int SCREEN_HEIGHT;  // elles seront initialisées dans la fonction initialize_screen_resolution

// Valeurs par défaut pour les images, sons et polices
#define TILESET_PATH "images/tileset_128.png"  // mettre le bon tileset en fonction de la taille #####################################""
#define IMAGE_FLAGS IMG_INIT_PNG // constante gardant le type d'image qui sera utilisé
#define TEXT_SIZE 78
#define MIXER_FLAGS MIX_INIT_OGG  // constante gardant le type de fichier audio qui sera utilisé

// ---------------------------------------------------
// Valeurs pour la structure du jeu
#define TILE_HEIGHT 128 // #####################################
#define TILE_WIDTH 128 // #####################################
// matrice du jeu souhaitée (cases)
#define MATRIX_WIDTH 20
#define MATRIX_HEIGHT 10
#define MATRIX_WIDTH_ACCESS 10
#define MATRIX_HEIGHT_ACCESS 10


// pour la suppression des contours du jeu (rectange encerclant le sol)
#define RECTANGLE_WIDTH 1400  // conseillé : 780 pour taille de tuile 64 et 1400 pour 128. Mettre SCREEN_WIDTH pour désactiver #####################################
#define RECTANGLE_HEIGHT 900  // conseillé : 450 et 900 pour 128. Mettre SCREEN_HEIGHT pour désactiver #####################################
#define MAGIC_OFFSET 5  // pour éviter que le sol bouge à vers la gauche quand on remonte le sol. Conseillé : 5. Formule : int(1/tan(ROTATION))

// Valeurs pour les types de données
#define GS_WIDTH 11  // = Game State Width
#define GRASS 0
#define GRASS_bis 1
#define ROAD_1 2
#define ROAD_2 3
#define WATER 4
#define TRACK 5
#define DEFAULT 0


#define SPRITE_MV_WIDTH 600
#define SPRITE_MV_HEIGHT 400

// Valeurs pour les sprites en mouvement
#define TRUCK_RIGHT 1*SPRITE_MV_WIDTH
#define TRUCK_LEFT 2*SPRITE_MV_WIDTH
#define CAR_LEFT 3*SPRITE_MV_WIDTH
#define CAR_RIGHT 4*SPRITE_MV_WIDTH
#define TRAIN 5*SPRITE_MV_WIDTH
#define LOG 6*SPRITE_MV_WIDTH




// ---------------------------------------------------

// rotation du sol
#define ROTATION 12.0  // selon des expérimentations, il faut mettre 12.0

struct Game {  // définition de la structure principale /!\ certain sont des pointeurs et d'autres non
    SDL_Window *window;
    SDL_Renderer *renderer;

    SDL_Texture *tileset;
    SDL_Texture *spriteset;

    TTF_Font *text_font;
    SDL_Color text_color;
    SDL_Rect text_rect;
    SDL_Texture *text_image;


    SDL_Texture *sprite_image;
    SDL_Rect sprite_rect;
    int sprite_vel;

    const Uint8* keystate;
};


// Déclaration des fonctions
// initialisation
bool load_media(struct Game *game);
bool sdl_initialize(struct Game *game);
void initialize_screen_resolution(void);

// fin du jeu
void game_cleanup(struct Game *game, int exit_status);
#endif
