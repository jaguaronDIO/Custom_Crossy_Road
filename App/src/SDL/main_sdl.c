#include "main_sdl.h"
#include "draw_aux.h"
#include "main_loop.h"
#include <SDL2/SDL_image.h>
#include <SDL2/SDL_surface.h>

// Définition des variables externes 
int SCREEN_WIDTH = 0;  // est changé automatiquement lors de l'initialisation
int SCREEN_HEIGHT = 0;


// Fonction pour changer le game_state  (test) ---------------------A SUPPRIMER---------------------------
void changer_game_state_test(char game_state[10][11], struct Game *game) {
    char temp[11];
    // Copier la dernière ligne dans une variable temporaire
    memcpy(temp, game_state[9], sizeof(temp));
    // Déplacer toutes les lignes vers le bas
    for (int i = 9; i > 0; i--) {
        memcpy(game_state[i], game_state[i - 1], sizeof(game_state[i]));
    }
    // Mettre la dernière ligne en haut
    memcpy(game_state[0], temp, sizeof(game_state[0]));

    // Modifier position sprite;
    game->sprite_y_matrix ++;
}
// -----------------------------------------------------------------------------------------------------------------

void initialization(struct Game *game) {
    // initialisation des variables
    game->y_offset = 0;
    game->x_offset = 0;
    game->counter_offset_y = 0;
    game->velocity = 1;  // vitesse de déplacement de la carte
    // initialisation du rectangle extérieur (bord de l'écran)
    game->outer_rect.x = 0;
    game->outer_rect.y = 0;
    game->outer_rect.w = SCREEN_WIDTH;
    game->outer_rect.h = SCREEN_HEIGHT;

    // initialisation du rectangle de la fenêtre de jeu (rectangle intérieur)
    int coef1 = (SCREEN_HEIGHT - RECTANGLE_HEIGHT) / 2;
    int coef2 = (SCREEN_WIDTH - RECTANGLE_WIDTH - coef1 * 2) / 2;
    game->boudary_window_game_rect.x = coef1 + coef2;
    game->boudary_window_game_rect.y = coef1;
    game->boudary_window_game_rect.w = SCREEN_WIDTH - 2 * (coef1 + coef2);
    game->boudary_window_game_rect.h = SCREEN_HEIGHT - 2 * coef1;

    // position initiale
    game->sprite_x_matrix = (MATRIX_WIDTH_ACCESS / 2);
    game->sprite_y_matrix = MATRIX_HEIGHT_ACCESS - 4;
}

int main(void) {
    struct Game game = {  // Initialisation de la structure
        // SDL
        .window = NULL,
        .renderer = NULL,

        // graphiques principaux
        .tileset = NULL,
        .black = NULL,

        // pour les sprites
        .rock = NULL,
        .rock_rect = {0, 0, ROCK_WIDTH, ROCK_HEIGHT},
        .nunu = NULL,
        .nunu_rect = {0, 0, NUNU_WIDTH, NUNU_HEIGHT},
        .tree = NULL,
        .tree_rect = {0, 0, TREE_WIDTH, TREE_HEIGHT},
        .spruce = NULL,
        .spruce_rect = {0, 0, SPRUCE_WIDTH, SPRUCE_HEIGHT},


        // pour le texte crossy road
        .title_font = NULL,
        .subtitle_font = NULL,
        .title_color = {255, 255, 255, 255},  // couleur blanche opaque par défaut
        .title_rect = {100, 10, 0, 0},  // rectangle pour le texte x, y, largeur, hauteur
        .title_image = NULL,
        .subtitle_color = {255, 255, 255, 255},
        .subtitle_rect = {100, 50, 0, 0},
        .subtitle_image = NULL,

        .pause_rect = {100, 50, 0, 0},
        .pause_text_image = NULL,
        .death_rect = {100, 50, 0, 0},
        .death_text_image = NULL,

        // pour le personnage
        .sprite_image = NULL,
        .sprite_rect = {0, 0, 0, 0},

        // autres
        .keystate = SDL_GetKeyboardState(NULL),
        .outer_rect = { 0, 0, SCREEN_WIDTH, SCREEN_HEIGHT },  // rectangle pour le contour de la fenêtre
        .boudary_window_game_rect = { 0, 0, SCREEN_WIDTH, SCREEN_HEIGHT },  // rectangle pour le contour de la fenêtre de jeu
    };

    if (sdl_initialize(&game)) {
        game_cleanup(&game, EXIT_FAILURE);
    }
    if (load_media(&game)) {
        game_cleanup(&game, EXIT_FAILURE);
    }

    // test ------------------------------------------------------------------------------------

    char game_state[10][11] = {
        { 's', '|', '#', '|', 'o', 'o', '#', '#', '#', '#', '#' }, 
        { 's', '|', '#', '|', 'o', 'o', 'o', 'o', 'o', 'o', '#' }, 
        { 's', '~', 'u', '~', 'u', '~', '~', '~', 'u', '~', '~' }, 
        {'d', 'r', 1, 2, 2, 'd', 2, 3, '*', '*', '*'},
        {'d', 'r', 1, 2, 2, 'g', 2, 3, '*', '*', '*'},
        {'d', 'e', 1, 'd', 2, 3, 2, 8, 3, '*', '*'},
        {'d', 'e', 1, 'g', 2, 3, 2, 8, 3, '*', '*'}, 
        {'d', 't', 'd', 1, 3, 3, '*', '*', '*', '*', '*'},
        {'d', 't', 'g', 1, 3, 3, '*', '*', '*', '*', '*'},
        {'d', 't', 'd', 1, 15, 3, '*', '|', '*', '*', '*'},
        };
    
    // Normalement, il est passé en paramètre à main_sdl
    // -------------------------------------------------------------------------------------------
    
    bool game_running = true;  // état du jeu
    bool init = true;  // pour le premier affichage
    bool pause = false;  // pour le texte de pause
    bool death = false;  // pour le texte de mort
    initialization(&game);  // initialisation des variables
    int clock_sprite = 0;  // pour deplacement des obstacles dynamiques


    while (true) {
        int *tiles = conversion(game_state);  // conversion du game_state en matrice de nombres
        SDL_Event event;
        while(SDL_PollEvent(&event)) {
            switch (event.type)
            {
                case SDL_QUIT:  // action de fermer la fenêtre
                    game_cleanup(&game, EXIT_SUCCESS);
                
                case SDL_KEYDOWN:  // action de presser une touche
                    switch (event.key.keysym.scancode)
                    {
                        case SDL_SCANCODE_ESCAPE:
                            game_cleanup(&game, EXIT_SUCCESS);
                            break;
                        
                        case SDL_SCANCODE_SPACE:
                            if (game_running) {
                                pause = true;
                            } else {
                                if (death) {  // reprise du jeu au début
                                    initialization(&game);  // réinitialisation des variables
                                    death = false;
                                }
                                game_running = true;
                                pause = false;
                                SDL_Delay(150);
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
        // Vérifie si le jeu est en pause
        if (game_running) {
            clock_sprite += 1;  // incrémentation de l'horloge
            check_if_move(&game);  // vérifie si le personnage doit bouger (input clavier)
            SDL_RenderClear(game.renderer);  // efface ce qui a été appliqué----       
            
            render_all(&game, tiles, game.y_offset, game.x_offset, game_state, clock_sprite);  // affiche les tuiles et les sprites
            
            SDL_SetRenderDrawColor(game.renderer, 20, 60, 150, 255);  // Couleur du contour de la fenêtre du jeu
            DrawRectEmpty(game.renderer, game.outer_rect, RECTANGLE_HEIGHT, RECTANGLE_WIDTH);

            sprites_update_collide(&game);  // met à jour la position des rectangles de collision des sprites
            // TEMPORAIRE -------------------------------------------------------/////!!!!!//§!!!!!!!!!!!!!!!!
            render_rect_sprites_debug(game.renderer, &game);
            // ---------- -------------------------------------------------------/////!!!!!//§!!!!!!!!!!!!!!!!
            
            SDL_RenderPresent(game.renderer);  // affiche ce qui a été appliqué ----

            SDL_Delay(16);

            if (check_collision(&game)) {  // vérifie si le sprite principal est en dehors de la fenêtre ou autre collision
                death = true;
            }

            // Incrémente le décalage vertical en fonction des pixels déjà parcourus vers le bas
            game.y_offset += game.velocity;
            game.counter_offset_y += game.velocity;
            if (ROTATION != 0.0) {  // décalage horizontal si rotation
                while(game.counter_offset_y >= MAGIC_COOLDOWN) {
                    game.x_offset -= 1;  // décalage horizontal
                    game.counter_offset_y = game.counter_offset_y - MAGIC_COOLDOWN;
                }
            }
        
            if (game.y_offset >= TILE_MOD_HEIGHT) {  // on passe les lignes et on remonte le ground tile
                game.y_offset = 0;
                game.x_offset = 0;
                // Recrée le sol avec une nouvelle matrice
                changer_game_state_test(game_state, &game);  // A ENLEVER/ADAPTER C EST UN TEST /!| 
                // On réadapte la position des sprites
                // dans changer_game_state_test, on a incrémenté sprite_y_matrix
            }
            

            // -----------------------------------------------états du jeu -------------------------------------
            // Affichage du texte de pause
            if (pause) {
                game.pause_rect.x = SCREEN_WIDTH / 2 - game.pause_rect.w / 2;
                game.pause_rect.y = SCREEN_HEIGHT / 2 - game.pause_rect.h / 2;
                SDL_RenderCopy(game.renderer, game.pause_text_image, NULL, &game.pause_rect);
                SDL_RenderPresent(game.renderer);
                game_running = false;
                SDL_Delay(150);  // pour éviter les spams
            }

            // Affichage du texte de mort
            if (death) {
                game.death_rect.x = SCREEN_WIDTH / 2 - game.death_rect.w / 2;
                game.death_rect.y = SCREEN_HEIGHT / 2 - game.death_rect.h / 2;
                SDL_RenderCopy(game.renderer, game.death_text_image, NULL, &game.death_rect);
                SDL_RenderPresent(game.renderer);
                game_running = false;
            }

            if (init) {
                init = false;  // l'initialisation est faite, on l'arrête
                game_running = false;  // on arrête le jeu juste après le premier affichage

                game.title_rect.x = SCREEN_WIDTH / 2 - game.title_rect.w / 2;  // centrer le texte
                game.title_rect.y = SCREEN_HEIGHT / 2 - game.title_rect.h / 2;
                SDL_RenderCopy(game.renderer, game.title_image, NULL, &game.title_rect);  // affiche le texte. Rectangle source = NULL car on prend son contenu en entier. Rectangle destination : prendre l'adresse
                game.subtitle_rect.x = SCREEN_WIDTH / 2 - game.subtitle_rect.w / 2;
                game.subtitle_rect.y = SCREEN_HEIGHT / 2 - game.subtitle_rect.h / 2 + TITLE_SIZE;
                SDL_RenderCopy(game.renderer, game.subtitle_image, NULL, &game.subtitle_rect);
                SDL_RenderPresent(game.renderer);
            }
        }
    }
    return 0;
}

void game_cleanup(struct Game *game, int exit_status) {  // bien quitter/détruire tout ce qui est initialisé
    // Détruire les textures et autres éléments chargés
    SDL_DestroyTexture(game->sprite_image);
    TTF_CloseFont(game->title_font);
    TTF_CloseFont(game->subtitle_font);
    SDL_DestroyTexture(game->title_image);
    SDL_DestroyTexture(game->subtitle_image);
    SDL_DestroyTexture(game->pause_text_image);
    SDL_DestroyTexture(game->death_text_image);
    SDL_DestroyTexture(game->tileset);
    SDL_DestroyTexture(game->black);
    SDL_DestroyTexture(game->rock);
    SDL_DestroyTexture(game->nunu);
    SDL_DestroyTexture(game->tree);
    SDL_DestroyTexture(game->spruce);
    SDL_DestroyTexture(game->spriteset);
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
    SDL_Surface *icon_surf = IMG_Load("images/logo.png");
    if (!icon_surf) {
        SDL_LogError(SDL_LOG_CATEGORY_APPLICATION, "Error initializing Surface (icone): %s\n", IMG_GetError());
        return true;
    }
    SDL_SetWindowIcon(game->window, icon_surf);
    SDL_FreeSurface(icon_surf);

    srand((unsigned)time(NULL));  // initialisation de la graine pour les fonctions aléatoires (sinon donne toujours la même chose)

    int mix_init = Mix_Init(MIXER_FLAGS);  // retourne un nombre binaire qui indique les formats d'images supportés
    if ((mix_init & MIXER_FLAGS) != MIXER_FLAGS) {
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

    game->black = IMG_LoadTexture(game->renderer, "images/black.png");
    if (!game->tileset) {
        SDL_LogError(SDL_LOG_CATEGORY_APPLICATION, "Error creating/loading Texture: %s\n", IMG_GetError());
        return true;
    }

    game->rock = IMG_LoadTexture(game->renderer, "images/sprite_iso/rock.png");
    if (!game->rock) {
        SDL_LogError(SDL_LOG_CATEGORY_APPLICATION, "Error creating/loading Texture: %s\n", IMG_GetError());
        return true;
    }

    game->nunu = IMG_LoadTexture(game->renderer, "images/sprite_iso/nunuphar.png");
    if (!game->nunu) {
        SDL_LogError(SDL_LOG_CATEGORY_APPLICATION, "Error creating/loading Texture: %s\n", IMG_GetError());
        return true;
    }

    game->tree = IMG_LoadTexture(game->renderer, "images/sprite_iso/tree.png");
    if (!game->tree) {
        SDL_LogError(SDL_LOG_CATEGORY_APPLICATION, "Error creating/loading Texture: %s\n", IMG_GetError());
        return true;
    }

    game->spruce = IMG_LoadTexture(game->renderer, "images/sprite_iso/spruce.png");
    if (!game->spruce) {
        SDL_LogError(SDL_LOG_CATEGORY_APPLICATION, "Error creating/loading Texture: %s\n", IMG_GetError());
        return true;
    }

    game->sprite_image = IMG_LoadTexture(game->renderer, "images/sprite_iso/poulet.png");
    if (!game->sprite_image) {
        SDL_LogError(SDL_LOG_CATEGORY_APPLICATION, "Error creating/loading Texture: %s\n", IMG_GetError());
        return true;
    }

    SDL_Surface *temp_surface = IMG_Load("images/sprite_iso/tileset_sprite_en_mvt.png");
    // Convert the surface to a texture
    game->spriteset = SDL_CreateTextureFromSurface(game->renderer, temp_surface);
    SDL_FreeSurface(temp_surface);

    if (!game->spriteset) {
        SDL_LogError(SDL_LOG_CATEGORY_APPLICATION, "Unable to create texture: %s\n", SDL_GetError());
        return true;
    }

    SDL_SetTextureBlendMode(game->spriteset, SDL_BLENDMODE_BLEND);



    game->title_font = TTF_OpenFont("fonts/Micro5.ttf", TITLE_SIZE);
    if (!game->title_font) {
        SDL_LogError(SDL_LOG_CATEGORY_APPLICATION, "Error creating/loading Font: %s\n", TTF_GetError());
        return true;
    }
    
    SDL_Surface *surface = TTF_RenderText_Blended(game->title_font, "Crossy Road", game->title_color);  // pour afficher du texte, fonction renvoie une surface
    if (!surface) {
        SDL_LogError(SDL_LOG_CATEGORY_APPLICATION, "Error creating/loading Surface: %s\n", SDL_GetError());
        return true;
    }
    game->title_rect.w = surface->w;  // récupère la largeur de la surface pour l'appliquer au rectangle qui nous servira à afficher le texte au bon endroit
    game->title_rect.h = surface->h;
    game->title_image = SDL_CreateTextureFromSurface(game->renderer, surface);  // crée une texture à partir de la surface
    SDL_FreeSurface(surface);  // libère la surface qui n'est plus utile
    if (!game->title_image) {
        SDL_LogError(SDL_LOG_CATEGORY_APPLICATION, "Error creating/loading TextTexture: %s\n", SDL_GetError());
        return true;
    }

    game->subtitle_font = TTF_OpenFont("fonts/ExpletusSans.ttf", SUBTITLE_SIZE);
    if (!game->subtitle_font) {
        SDL_LogError(SDL_LOG_CATEGORY_APPLICATION, "Error creating/loading Font: %s\n", TTF_GetError());
        return true;
    }

    surface = TTF_RenderText_Blended(game->subtitle_font, "Appuyez sur espace pour commencer", game->subtitle_color);
    if (!surface) {
        SDL_LogError(SDL_LOG_CATEGORY_APPLICATION, "Error creating/loading Surface: %s\n", SDL_GetError());
        return true;
    }
    game->subtitle_rect.w = surface->w;
    game->subtitle_rect.h = surface->h;
    game->subtitle_image = SDL_CreateTextureFromSurface(game->renderer, surface);
    SDL_FreeSurface(surface);
    if (!game->subtitle_image) {
        SDL_LogError(SDL_LOG_CATEGORY_APPLICATION, "Error creating/loading TextTexture: %s\n", SDL_GetError());
        return true;
    }

    surface = TTF_RenderText_Blended(game->subtitle_font, "En pause (espace pour reprendre)", game->subtitle_color);
    if (!surface) {
        SDL_LogError(SDL_LOG_CATEGORY_APPLICATION, "Error creating/loading Surface: %s\n", SDL_GetError());
        return true;
    }
    game->pause_rect.w = surface->w;
    game->pause_rect.h = surface->h;
    game->pause_text_image = SDL_CreateTextureFromSurface(game->renderer, surface);
    SDL_FreeSurface(surface);
    if (!game->pause_text_image) {
        SDL_LogError(SDL_LOG_CATEGORY_APPLICATION, "Error creating/loading TextTexture: %s\n", SDL_GetError());
        return true;
    }

    surface = TTF_RenderUTF8_Blended(game->subtitle_font, "Vous êtes mort (espace pour recommencer)", game->subtitle_color);
    if (!surface) {
        SDL_LogError(SDL_LOG_CATEGORY_APPLICATION, "Error creating/loading Surface: %s\n", SDL_GetError());
        return true;
    }
    game->death_rect.w = surface->w;
    game->death_rect.h = surface->h;
    game->death_text_image = SDL_CreateTextureFromSurface(game->renderer, surface);
    SDL_FreeSurface(surface);
    if (!game->death_text_image) {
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

// librairies à installer :
// sudo apt-get install libsdl2-dev
// sudo apt-get install libsdl2-image-dev
// sudo apt-get install libsdl2-ttf-dev
// sudo apt-get install libsdl2-mixer-dev
