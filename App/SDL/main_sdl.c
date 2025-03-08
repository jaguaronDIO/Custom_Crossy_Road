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
        .herbe = NULL,
        .text_font = NULL,
        .text_color = {255, 255, 255, 255},  // couleur blanche opaque par défaut
        .text_rect = {100, 10, 0, 0},  // rectangle pour le texte x, y, largeur, hauteur
        .text_image = NULL,
        .text_xvel = 3,
        .text_yvel = 3,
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


    while (true) {
        SDL_Event event;
        while(SDL_PollEvent(&event)) {
            switch (event.type)
            {
                case SDL_QUIT:  // action de fermer la fenêtre
                    game_cleanup(&game, EXIT_SUCCESS);
                    break;  // toujours mettre break dans un switch
                
                case SDL_KEYDOWN:
                    switch (event.key.keysym.scancode)
                    {
                        case SDL_SCANCODE_ESCAPE:
                            game_cleanup(&game, EXIT_SUCCESS);
                            break;
                        case SDL_SCANCODE_SPACE:
                            game.text_color.r = (Uint8)rand() % 256;
                            game.text_color.g = (Uint8)rand() % 256;
                            game.text_color.b = (Uint8)rand() % 256;

                            // Libérer l'ancienne texture du texte
                            SDL_DestroyTexture(game.text_image);

                            // Créer une nouvelle surface avec la nouvelle couleur
                            SDL_Surface *surface = TTF_RenderText_Blended(game.text_font, "Crossy Road", game.text_color);
                            if (!surface) {
                                fprintf(stderr, "Error creating/loading Surface: %s\n", SDL_GetError());
                                game_cleanup(&game, EXIT_FAILURE);
                            }

                            // Créer une nouvelle texture à partir de cette surface
                            game.text_image = SDL_CreateTextureFromSurface(game.renderer, surface);
                            SDL_FreeSurface(surface);
                            if (!game.text_image) {
                                fprintf(stderr, "Error creating/loading TextTexture: %s\n", SDL_GetError());
                                game_cleanup(&game, EXIT_FAILURE);
                            }

                            break;
                        
                            case SDL_SCANCODE_P:
                                if (Mix_PausedMusic()) {
                                    Mix_ResumeMusic();
                                }
                                else {
                                    Mix_PauseMusic();
                                }
                            break;
                        default:
                            break;
                    }
                    break;

                default:
                    break;
            }
        }

        text_update(&game);
        sprite_update(&game);
        SDL_RenderClear(game.renderer);  // efface ce qui a été appliqué----


        SDL_RenderCopy(game.renderer, game.herbe, NULL, NULL);  // game renderer, texture à afficher, rectangle source, rectangle destination : NULL pour tout prendre (taille maxi iamge, taille maxi fenêtre)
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
    SDL_DestroyTexture(game->herbe);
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



void text_update(struct Game *game) {
    game->text_rect.x += game->text_xvel;
    game->text_rect.y += game->text_yvel;

    if (game->text_rect.x < 0 || game->text_rect.x + game->text_rect.w > SCREEN_WIDTH) {
        game->text_xvel = -game->text_xvel;  // change la direction x en inversant la vitesse
    }
    if (game->text_rect.y < 0 || game->text_rect.y + game->text_rect.h > SCREEN_HEIGHT) {
        game->text_yvel = -game->text_yvel;
    }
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

bool sdl_initialize(struct Game *game) {  // Initialisation des éléments de sdl
    if (SDL_Init(SDL_INIT_EVERYTHING)) {
        fprintf(stderr, "Error initializing SDL: %s\n", SDL_GetError());
        return true;
    }

    int img_init = IMG_Init(IMAGE_FLAGS);  // retourne un nombre binaire qui indique les formats d'images supportés
    if ((img_init & IMAGE_FLAGS) != IMAGE_FLAGS) {  // il faut que les bits de img_init activés soient les mêmes que ceux voulus (png ici)
        fprintf(stderr, "Error initializing SDL_Image: %s\n", IMG_GetError());
        return true;
    }

    // initialisation texte
    if (TTF_Init()) {
        fprintf(stderr, "Error initializing SDL_TTF: %s\n", TTF_GetError());
        return true;
    }

    // Appeler la fonction pour définir la résolution de l'écran
    initialize_screen_resolution();


    game->window = SDL_CreateWindow(WINDOW_TITLE, SDL_WINDOWPOS_CENTERED,
                                    SDL_WINDOWPOS_CENTERED, SCREEN_WIDTH,
                                    SCREEN_HEIGHT, 0);
    if (!game->window) {
        fprintf(stderr, "Error creating window: %s\n", SDL_GetError());
        return true;
    }

    game->renderer = SDL_CreateRenderer(game->window, -1, 0);
    if (!game->renderer) {
        fprintf(stderr, "Error creating renderer: %s\n", SDL_GetError());
        return true;
    }

    // pour l'icone (surface locale pour l'image)
    SDL_Surface *icon_surf = IMG_Load("images/chick.png");
    if (!icon_surf) {
        fprintf(stderr, "Error initializing Surface (icone): %s\n", IMG_GetError());
        return true;
    }
    SDL_SetWindowIcon(game->window, icon_surf);
    SDL_FreeSurface(icon_surf);

    srand((unsigned)time(NULL));  // initialisation de la graine pour les fonctions aléatoires (sinon donne toujours la même chose)

    int mix_init = Mix_Init(MIXER_FLAGS);  // retourne un nombre binaire qui indique les formats d'images supportés
    if ((mix_init & MIXER_FLAGS) != MIXER_FLAGS) {  // il faut que les bits de img_init activés soient les mêmes que ceux voulus (png ici)
        fprintf(stderr, "Error initializing SDL_Mixer: %s\n", Mix_GetError());
        return true;
    }

    if (Mix_OpenAudio(MIX_DEFAULT_FREQUENCY, MIX_DEFAULT_FORMAT, MIX_DEFAULT_CHANNELS, 1024)) { 
        fprintf(stderr, "Error initializing SDL_Mixer : OpenAudio: %s\n", Mix_GetError());
        return true;
    }

    return false;
}

bool load_media(struct Game *game) {
    game->herbe = IMG_LoadTexture(game->renderer, "images/herbe.png");
    if (!game->herbe) {
        fprintf(stderr, "Error creating/loading Texture: %s\n", IMG_GetError());
        return true;
    }

    game->sprite_image = IMG_LoadTexture(game->renderer, "images/chick.png");
    if (!game->sprite_image) {
        fprintf(stderr, "Error creating/loading Texture: %s\n", IMG_GetError());
        return true;
    }
    // il faut un rectangle sinon la texture sera affichée sur tout l'écran
    if (SDL_QueryTexture(game->sprite_image, NULL, NULL, &game->sprite_rect.w, &game->sprite_rect.h)) {  // références du rectangle et non pas valeur
        fprintf(stderr, "Error querying texture: %s\n", SDL_GetError());
        return true;
    }

    game->text_font = TTF_OpenFont("fonts/Micro5.ttf", TEXT_SIZE);
    if (!game->text_font) {
        fprintf(stderr, "Error creating/loading Font: %s\n", TTF_GetError());
        return true;
    }

    SDL_Surface *surface = TTF_RenderText_Blended(game->text_font, "Crossy Road", game->text_color);  // pour afficher du texte, fonction renvoie une surface
    if (!surface) {
        fprintf(stderr, "Error creating/loading Surface: %s\n", SDL_GetError());
        return true;
    }
    game->text_rect.w = surface->w;  // récupère la largeur de la surface pour l'appliquer au rectangle qui nous servira à afficher le texte au bon endroit
    game->text_rect.h = surface->h;
    game->text_image = SDL_CreateTextureFromSurface(game->renderer, surface);  // crée une texture à partir de la surface
    SDL_FreeSurface(surface);  // libère la surface qui n'est plus utile
    if (!game->text_image) {
        fprintf(stderr, "Error creating/loading TextTexture: %s\n", SDL_GetError());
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



// librairie pour charger différents types de format d'image, texte, etc :
// sudo apt-get install libsdl2-image-dev
// sudo apt-get install libsdl2-ttf-dev
// sudo apt-get install libsdl2-mixer-dev
// pour compiler :
// clang -Wall -Wextra -std=gnu99 -fsanitize=address -g -o main main.c $(sdl2-config --cflags --libs) -lSDL2_image -lSDL2_ttf -lSDL2_mixer
