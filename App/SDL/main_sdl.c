#include <SDL2/SDL.h>
#include <SDL2/SDL_image.h>
#include <SDL2/SDL_ttf.h>
#include <SDL2/SDL_mixer.h>
#include <stdbool.h>
#include <stdio.h>
#include <time.h>
#include <stdlib.h>
#include "main_sdl.h"


int main(void) {
    struct Game game = {  // Initialisation de la structure
        .window = NULL,
        .renderer = NULL,

        // graphiques principaux
        .tileset = NULL,

        // pour le texte crossy road
        .text_font = NULL,
        .text_color = {255, 255, 255, 255},  // couleur blanche opaque par défaut
        .text_rect = {100, 10, 0, 0},  // rectangle pour le texte x, y, largeur, hauteur
        .text_image = NULL,

        // pour le personnage
        .sprite_image = NULL,
        .sprite_rect = {0, 0, 0, 0},
        .sprite_vel = 5,
        .keystate = SDL_GetKeyboardState(NULL),
    };

    if (sdl_initialize(&game)) {
        game_cleanup(&game, EXIT_FAILURE);
    }
    if (load_media(&game)) {
        game_cleanup(&game, EXIT_FAILURE);
    }


    // test -------------------------

    char game_state[10][11] = {
        { 's', '|', '#', '|', 'o', 'o', '#', '#', '#', '#', '#' }, 
        { 's', '|', '#', '|', 'o', 'o', '#', '#', '#', '#', '#' }, 
        { 's', '~', 'u', '~', 'u', '~', '~', '~', 'u', '~', '~' }, 
        {'d', 'r', 1, 2, 2, 'd', 2, 3, '*', '*', '*'},
        {'d', 'r', 1, 2, 2, 'g', 2, 3, '*', '*', '*'},
        {'d', 'e', 1, 'd', 2, 3, 2, 8, 3, '*', '*'},
        {'d', 'e', 1, 'g', 2, 3, 2, 8, 3, '*', '*'}, 
        {'d', 't', 'd', 1, 3, 3, '*', '*', '*', '*', '*'},
        {'d', 't', 'g', 1, 3, 3, '*', '*', '*', '*', '*'},
        {'d', 't', 'd', 1, 15, 3, '*', '*', '*', '*', '*'},
        };

    int *tiles = conversion(game_state);  // conversion du game_state en matrice de nombres

    // ------------------------------


    while (true) {
        SDL_Event event;
        while(SDL_PollEvent(&event)) {
            switch (event.type)
            {
                case SDL_QUIT:  // action de fermer la fenêtre
                    game_cleanup(&game, EXIT_SUCCESS);
                
                case SDL_KEYDOWN:
                    switch (event.key.keysym.scancode)
                    {
                        case SDL_SCANCODE_ESCAPE:
                            game_cleanup(&game, EXIT_SUCCESS);
                            break;
                        default:
                            break;
                    }
                    break;

                default:
                    break;
            }
        }

        sprite_update(&game);
        SDL_RenderClear(game.renderer);  // efface ce qui a été appliqué----       
        
        render_tiles(&game, tiles);  // Affiche les tuiles
        
        SDL_RenderCopy(game.renderer, game.text_image, NULL, &game.text_rect);  // affiche le texte. Rectangle source = NULL car on prend son contenu en entier. Rectangle destination : prendre l'adresse
        SDL_RenderCopy(game.renderer, game.sprite_image, NULL, &game.sprite_rect);

        SDL_RenderPresent(game.renderer);  // affiche ce qui a été appliqué ----

        SDL_Delay(16);
    }
    

    return 0;
}

void game_cleanup(struct Game *game, int exit_status) {  // bien quitter/détruire tout ce qui est initialisé
    // Détruire les textures et autres éléments chargés
    SDL_DestroyTexture(game->sprite_image);
    TTF_CloseFont(game->text_font);
    SDL_DestroyTexture(game->text_image);
    SDL_DestroyTexture(game->tileset);
    SDL_DestroyRenderer(game->renderer);
    SDL_DestroyWindow(game->window);

    Mix_HaltMusic();
    Mix_HaltChannel(-1);  // -1 = tous
    Mix_CloseAudio();


    // Quitter les éléments de SDL
    IMG_Quit();
    TTF_Quit();
    Mix_Quit();
    SDL_Quit();

    exit(exit_status);
}


void sprite_update(struct Game *game) {

    // mode QWERTY ...
    if ((game->keystate[SDL_SCANCODE_UP] || game->keystate[SDL_SCANCODE_W]) && game->sprite_rect.y > 0) {
        game->sprite_rect.y -= game->sprite_vel;
    }
    if ((game->keystate[SDL_SCANCODE_DOWN] || game->keystate[SDL_SCANCODE_S]) && game->sprite_rect.y + game->sprite_rect.h < SCREEN_HEIGHT) {
        game->sprite_rect.y += game->sprite_vel;
    }
    if ((game->keystate[SDL_SCANCODE_LEFT] || game->keystate[SDL_SCANCODE_A]) && game->sprite_rect.x > 0) {
        game->sprite_rect.x -= game->sprite_vel;
    }
    if ((game->keystate[SDL_SCANCODE_RIGHT] || game->keystate[SDL_SCANCODE_D]) && game->sprite_rect.x + game->sprite_rect.w < SCREEN_WIDTH) {
        game->sprite_rect.x += game->sprite_vel;
    }
}

// Conversion du game_state en matrice de nombres
int* conversion(char game_state[MATRIX_HEIGHT][GS_WIDTH]) {
    static int ground_matrix[MATRIX_HEIGHT][MATRIX_WIDTH];
    
    int grass_modulo = 0;  // pour alterner les textures de l'herbe
    int road_modulo = 0;  // pour alterner les textures de la route

    for (int i = 0; i < MATRIX_HEIGHT; i++) {  // pour chaque ligne du game_state on va la convertir en texture de sol
        if (game_state[i][1] == 'r'){  // si la ligne est une route
            for (int j = 0; j < MATRIX_WIDTH; j++) {
                if (road_modulo == 0) {
                    ground_matrix[i][j] = ROAD_1;
                }
                else {
                    ground_matrix[i][j] = ROAD_2;
                    road_modulo = 0;
                }
                road_modulo ++;
                
            }
        }
        else if (game_state[i][1] == 'e') {  // une rivière
            for (int j = 0; j < MATRIX_WIDTH; j++) {
                ground_matrix[i][j] = WATER;
            }
        }
        else if (game_state[i][1] == 't') {  // une voie ferrée
            for (int j = 0; j < MATRIX_WIDTH; j++) {
                ground_matrix[i][j] = TRACK;
            }
        }
        else {  // parcourir pour lignes non dynamiques
                if (game_state[i][1] == 'o' || game_state[i][1] == '|' || game_state[i][1] == '#') {  // pour l'herbe
                    for (int j = 0; j < MATRIX_WIDTH; j++) {
                        if (grass_modulo == 0) {
                            ground_matrix[i][j] = GRASS;
                            
                        }
                        else {
                            ground_matrix[i][j] = GRASS_bis;
                        }
                    }
                }
                else if (game_state[i][1] == 'u' || game_state[i][1] == '~') {  // pour les rivières statiques
                    for (int j = 0; j < MATRIX_WIDTH; j++) {
                        ground_matrix[i][j] = WATER;
                    }
                }
                else {  // si on ne trouve pas de correspondance, on met la texture par défaut
                    for (int j = 0; j < MATRIX_WIDTH; j++) {
                        ground_matrix[i][j] = DEFAULT;
                    }
                }
                grass_modulo = (grass_modulo + 1) % 2;  // on alterne les textures de l'herbe
        }
        road_modulo = 0; // on réinitialise le modulo pour les routes sinon bug graphique à la prochaine ligne de route
    }
    return (int*)ground_matrix;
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
}

// ----------------- Fonctions d'initialisation --------------------------------------------------------------------
// -----------------------------------------------------------------------------------------------------------------
bool sdl_initialize(struct Game *game) {  // Initialisation des éléments de sdl
    if (SDL_Init(SDL_INIT_EVERYTHING)) {
        SDL_LogError(SDL_LOG_CATEGORY_APPLICATION, "Error initializing SDL: %s\n", SDL_GetError());
        return true;
    }

    int img_init = IMG_Init(IMAGE_FLAGS);  // retourne un nombre binaire qui indique les formats d'images supportés
    if ((img_init & IMAGE_FLAGS) != IMAGE_FLAGS) {  // il faut que les bits de img_init activés soient les mêmes que ceux voulus (png ici)
        SDL_LogError(SDL_LOG_CATEGORY_APPLICATION, "Error initializing SDL_Image: %s\n", IMG_GetError());
        return true;
    }

    // initialisation texte
    if (TTF_Init()) {
        SDL_LogError(SDL_LOG_CATEGORY_APPLICATION, "Error initializing SDL_TTF: %s\n", TTF_GetError());
        return true;
    }

    // Appeler la fonction pour définir la résolution de l'écran
    initialize_screen_resolution();


    game->window = SDL_CreateWindow(WINDOW_TITLE, SDL_WINDOWPOS_CENTERED,
                                    SDL_WINDOWPOS_CENTERED, SCREEN_WIDTH,
                                    SCREEN_HEIGHT, 0);
    if (!game->window) {
        SDL_LogError(SDL_LOG_CATEGORY_APPLICATION, "Error creating window: %s\n", SDL_GetError());
        return true;
    }

    game->renderer = SDL_CreateRenderer(game->window, -1, 0);
    if (!game->renderer) {
        SDL_LogError(SDL_LOG_CATEGORY_APPLICATION, "Error creating renderer: %s\n", SDL_GetError());
        return true;
    }

    // pour l'icone (surface locale pour l'image)
    SDL_Surface *icon_surf = IMG_Load("images/chick.png");
    if (!icon_surf) {
        SDL_LogError(SDL_LOG_CATEGORY_APPLICATION, "Error initializing Surface (icone): %s\n", IMG_GetError());
        return true;
    }
    SDL_SetWindowIcon(game->window, icon_surf);
    SDL_FreeSurface(icon_surf);

    srand((unsigned)time(NULL));  // initialisation de la graine pour les fonctions aléatoires (sinon donne toujours la même chose)

    int mix_init = Mix_Init(MIXER_FLAGS);  // retourne un nombre binaire qui indique les formats d'images supportés
    if ((mix_init & MIXER_FLAGS) != MIXER_FLAGS) {  // il faut que les bits de img_init activés soient les mêmes que ceux voulus (png ici)
        SDL_LogError(SDL_LOG_CATEGORY_APPLICATION, "Error initializing SDL_Mixer: %s\n", Mix_GetError());
        return true;
    }

    if (Mix_OpenAudio(MIX_DEFAULT_FREQUENCY, MIX_DEFAULT_FORMAT, MIX_DEFAULT_CHANNELS, 1024)) { 
        SDL_LogError(SDL_LOG_CATEGORY_APPLICATION, "Error initializing SDL_Mixer : OpenAudio: %s\n", Mix_GetError());
        return true;
    }

    return false;
}

bool load_media(struct Game *game) {
    game->tileset = IMG_LoadTexture(game->renderer, TILESET_PATH);
    if (!game->tileset) {
        SDL_LogError(SDL_LOG_CATEGORY_APPLICATION, "Error creating/loading Texture: %s\n", IMG_GetError());
        return true;
    }

    game->sprite_image = IMG_LoadTexture(game->renderer, "images/chick.png");
    if (!game->sprite_image) {
        SDL_LogError(SDL_LOG_CATEGORY_APPLICATION, "Error creating/loading Texture: %s\n", IMG_GetError());
        return true;
    }
    // il faut un rectangle sinon la texture sera affichée sur tout l'écran
    if (SDL_QueryTexture(game->sprite_image, NULL, NULL, &game->sprite_rect.w, &game->sprite_rect.h)) {  // références du rectangle et non pas valeur
        SDL_LogError(SDL_LOG_CATEGORY_APPLICATION, "Error querying texture: %s\n", SDL_GetError());
        return true;
    }

    game->text_font = TTF_OpenFont("fonts/Micro5.ttf", TEXT_SIZE);
    if (!game->text_font) {
        SDL_LogError(SDL_LOG_CATEGORY_APPLICATION, "Error creating/loading Font: %s\n", TTF_GetError());
        return true;
    }

    SDL_Surface *surface = TTF_RenderText_Blended(game->text_font, "Crossy Road", game->text_color);  // pour afficher du texte, fonction renvoie une surface
    if (!surface) {
        SDL_LogError(SDL_LOG_CATEGORY_APPLICATION, "Error creating/loading Surface: %s\n", SDL_GetError());
        return true;
    }
    game->text_rect.w = surface->w;  // récupère la largeur de la surface pour l'appliquer au rectangle qui nous servira à afficher le texte au bon endroit
    game->text_rect.h = surface->h;
    game->text_image = SDL_CreateTextureFromSurface(game->renderer, surface);  // crée une texture à partir de la surface
    SDL_FreeSurface(surface);  // libère la surface qui n'est plus utile
    if (!game->text_image) {
        SDL_LogError(SDL_LOG_CATEGORY_APPLICATION, "Error creating/loading TextTexture: %s\n", SDL_GetError());
        return true;
    }


    return false;
}


// Fonction pour initialiser la résolution de l'écran
void initialize_screen_resolution(void) {
    SDL_DisplayMode DM;
    if (SDL_GetCurrentDisplayMode(0, &DM) == 0) {
        SCREEN_WIDTH = DM.w;
        SCREEN_HEIGHT = DM.h - 100;  // à cause de la barre des tâches
    }
}
// -----------------------------------------------------------------------------------------------------------------



// librairie pour charger différents types de format d'image, texte, etc :
// sudo apt-get install libsdl2-image-dev
// sudo apt-get install libsdl2-ttf-dev
// sudo apt-get install libsdl2-mixer-dev
// pour compiler :
// clang -Wall -Wextra -std=gnu99 -fsanitize=address -g -o main main.c $(sdl2-config --cflags --libs) -lSDL2_image -lSDL2_ttf -lSDL2_mixer
