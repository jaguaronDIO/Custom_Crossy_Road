#include "main_sdl.h"
#include "main_aux.h"
#include <SDL2/SDL_image.h>
#include <SDL2/SDL_mixer.h>
#include <SDL2/SDL_surface.h>
  
void initialization(struct Game *game) {
    // initialisation des variables pour le mode SDL
    game->y_offset = 0;
    game->x_offset = 0;
    game->counter_offset_y = 0;
    game->velocity = 1;  // vitesse de déplacement de la carte
    game->velocity_default = 1;  // vitesse de déplacement de la carte par défaut
    game->sprite_direction = 0;  // direction du sprite principal (0 = haut, 1 = bas, 2 = droite, 3 = gauche)
    game->ind_sprite_animation = 0;  // pour l'animation du sprite principal (index de l'image)
    game->current_ind_max_animation = IND_MAX_ANIMATION;  // pour l'animation du sprite principal (index de l'image)
    game->current_skin = SKIN_CKICKEN;  // skin actuel du sprite principal
    game->dead = false;  // état du sprite principal (mort ou vivant)
    game->is_moving = false;  // état du sprite principal (en mouvement ou pas)
    game->move_dx = 0;  // déplacement en x (pixels)
    game->move_dy = 0;  // déplacement en y (pixels)
    game->move_steps = 0;  // nombre d'étapes de l'animation
    game->move_progress = 0;  // progression actuelle de l'animation
    game->target_x = 0;  // position cible
    game->target_y = 0;  // position cible
    game->on_trunk = false;
    game->offset_trunk = 0;  // décalage du joueur par rapport au tronc
    
    // initialisation du rectangle extérieur (bord de l'écran)
    game->outer_rect.x = 0;
    game->outer_rect.y = 0;
    game->outer_rect.w = SCREEN_WIDTH;
    game->outer_rect.h = SCREEN_HEIGHT;
    
    // position initiale
    // la position du sprite /!\ X et Y inversés comparé à la version terminal
    x = MATRIX_HEIGHT_ACCESS - 4;
    y = MATRIX_WIDTH_ACCESS / 2;

    // taille des rectangles
    game->sprite_egg_rect.w = SPRITE_WIDTH + 5;
    game->sprite_egg_rect.h = SPRITE_HEIGHT + 5;
    game->sprite_rect.w = SPRITE_WIDTH;
    game->sprite_rect.h = SPRITE_HEIGHT;
    game->sprite_collision_rect.w = SPRITE_WIDTH - 2*REDUCE_COLLISION;
    game->sprite_collision_rect.h = SPRITE_HEIGHT - REDUCE_COLLISION;
}

void change_skin(struct Game *game, int skin) {  // changer le skin du sprite principal
    SDL_DestroyTexture(game->spriteset_image);
    SDL_Surface *surface = NULL;
    if (skin == 0) {
        surface = IMG_Load(SPRITESET_PATH);
        game->current_skin = SKIN_CKICKEN;
    }
    else if (skin == 1) {
        surface = IMG_Load(SPRITESET_PATH_1);
        game->current_skin = SKIN_AXOLOTL;
    } else if (skin == 2) {
        surface = IMG_Load(SPRITESET_PATH_2);
        game->current_skin = SKIN_FOX;
    } else if (skin ==3) {
        surface = IMG_Load(SPRITESET_PATH_3);
        game->current_skin = SKIN_PARROT;
    } else if (skin == 4) {
        surface = IMG_Load(SPRITESET_PATH_4);
        game->current_skin = SKIN_BEE;
    } else if (skin == 5) {
        surface = IMG_Load(SPRITESET_PATH_5);
        game->current_skin = SKIN_FROG;
    } else if (skin == 6) {
        surface = IMG_Load(SPRITESET_PATH_6);
        game->current_skin = SKIN_DOOM_GUY;
    }
    game->spriteset_image = SDL_CreateTextureFromSurface(game->renderer, surface);
    if (skin == SKIN_AXOLOTL){  // l'axolotl a une animation différente (moins d'étapes)
        game->current_ind_max_animation = IND_MAX_ANIMATION_2;
    }
    else {
        game->current_ind_max_animation = IND_MAX_ANIMATION;
    }
    SDL_FreeSurface(surface);

    if (!game->spriteset_image) {
        game->spriteset_image = SDL_CreateTextureFromSurface(game->renderer, surface);
        SDL_LogError(SDL_LOG_CATEGORY_APPLICATION, "Error creating/loading Texture (spriteset_image) : %s\n", IMG_GetError());
        game->current_ind_max_animation = IND_MAX_ANIMATION;  // pour l'animation du sprite principal (nb images animation)
        return;
    }

    // Charger la texture pour l'image de mort (oeuf ou os)
    if (game->current_skin == SKIN_CKICKEN) {
        surface = IMG_Load("bin/images/sprite_iso/egg.png");
        game->sprite_egg_image = SDL_CreateTextureFromSurface(game->renderer, surface);
    } else {
        surface = IMG_Load("bin/images/sprite_iso/bone.png");
        game->sprite_egg_image = SDL_CreateTextureFromSurface(game->renderer, surface);
    }
    SDL_FreeSurface(surface);

    if (!game->sprite_egg_image) {
        SDL_LogError(SDL_LOG_CATEGORY_APPLICATION, "Error creating/loading Texture (sprite_egg_image) or bone : %s\n", IMG_GetError());
        return;
    }

    // Met à jour skin équipe
    if (game->current_skin != SKIN_DOOM_GUY) {
        save_sdl(MODE_SKIN, game->current_skin);  // sauvegarde le skin actuel
    }
}


void game_cleanup(struct Game *game) {  // bien quitter/détruire tout ce qui est initialisé
    // Détruire les textures et autres éléments chargés
    SDL_DestroyTexture(game->spriteset_image);
    SDL_DestroyTexture(game->title_image);
    SDL_DestroyTexture(game->subtitle_image);
    SDL_DestroyTexture(game->pause_text_image);
    SDL_DestroyTexture(game->death_text_image);
    SDL_DestroyTexture(game->tileset);
    SDL_DestroyTexture(game->black);
    SDL_DestroyTexture(game->rock);
    SDL_DestroyTexture(game->lights);
    SDL_DestroyTexture(game->nunu);
    SDL_DestroyTexture(game->tree);
    SDL_DestroyTexture(game->spriteset);
    SDL_DestroyTexture(game->sprite_egg_image);
    SDL_DestroyTexture(game->coin_image);
    SDL_DestroyTexture(game->music_icon);
    SDL_DestroyTexture(game->music_mute_icon);
    SDL_DestroyTexture(game->paused_icon);
    SDL_DestroyTexture(game->doom_button_icon);
    SDL_DestroyTexture(game->skin_menu_icon);
    SDL_DestroyTexture(game->menu_backround);
    SDL_DestroyTexture(game->nouvelle_partie_icon);
    SDL_DestroyTexture(game->hardcore);
    SDL_DestroyTexture(game->tableau1);
    SDL_DestroyTexture(game->fais_moi_mal);
    SDL_DestroyTexture(game->skin_menu_backround);
    SDL_DestroyTexture(game->home_menu_icon);
    SDL_DestroyTexture(game->home_interface_icon);
    SDL_DestroyTexture(game->music_on);
    SDL_DestroyTexture(game->music_off);
    SDL_DestroyTexture(game->ia_on);
    SDL_DestroyTexture(game->ia_off);
    SDL_DestroyTexture(game->skin_menu_doom);
    SDL_DestroyTexture(game->hover);
    for (int i = 0; i < AMOUNT_OF_SKIN_SDL; i++) {
        SDL_DestroyTexture(game->skins[i]);
    }


    SDL_DestroyRenderer(game->renderer);
    SDL_DestroyWindow(game->window);


    Mix_FreeMusic(game->doom_music);
    Mix_FreeMusic(game->menu_music);
    Mix_FreeMusic(game->game_music);
    Mix_FreeMusic(game->skin_menu_music);
    Mix_FreeChunk(game->bell_sound);
    Mix_FreeChunk(game->bell_tram_sound);
    Mix_FreeChunk(game->klaxon_sound);
    Mix_FreeChunk(game->train_sound);
    Mix_FreeChunk(game->plouf_sound);
    Mix_FreeChunk(game->dead_sound);
    Mix_FreeChunk(game->cotcot_sound);
    Mix_FreeChunk(game->coin_sound);
    Mix_FreeChunk(game->xp_sound);
    Mix_FreeChunk(game->axolotl_sound);
    Mix_FreeChunk(game->axolotl_dead_sound);
    Mix_FreeChunk(game->fox_sound);
    Mix_FreeChunk(game->fox_dead_sound);
    Mix_FreeChunk(game->parrot_sound);
    Mix_FreeChunk(game->parrot_dead_sound);
    Mix_FreeChunk(game->bee_sound);
    Mix_FreeChunk(game->bee_dead_sound);
    Mix_FreeChunk(game->frog_sound);
    Mix_FreeChunk(game->frog_dead_sound);
    Mix_FreeChunk(game->doom_guy_sound);
    Mix_FreeChunk(game->doom_guy_dead_sound);
    Mix_FreeChunk(game->xp_error_sound);
    Mix_HaltMusic();
    Mix_HaltChannel(-1);  // -1 = tous
    Mix_CloseAudio();


    TTF_CloseFont(game->title_font);
    TTF_CloseFont(game->subtitle_font);
    game->subtitle_font = NULL;
    game->title_font = NULL;

    // Quitter les éléments de SDL
    IMG_Quit();
    TTF_Quit();
    Mix_Quit();
    SDL_Quit();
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
    SDL_Surface *icon_surf = IMG_Load("bin/images/logo.png");
    if (!icon_surf) {
        SDL_LogError(SDL_LOG_CATEGORY_APPLICATION, "Error initializing Surface (icone): %s\n", IMG_GetError());
        return true;
    }
    SDL_SetWindowIcon(game->window, icon_surf);
    SDL_FreeSurface(icon_surf);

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
    // images ----------------------------------------------------------------

    game->skins[0] = IMG_LoadTexture(game->renderer, SPRITESET_PATH);
    game->skins[1] = IMG_LoadTexture(game->renderer, SPRITESET_PATH_1);
    game->skins[2] = IMG_LoadTexture(game->renderer, SPRITESET_PATH_2);
    game->skins[3] = IMG_LoadTexture(game->renderer, SPRITESET_PATH_3);
    game->skins[4] = IMG_LoadTexture(game->renderer, SPRITESET_PATH_4);
    game->skins[5] = IMG_LoadTexture(game->renderer, SPRITESET_PATH_5);

        game->tileset = IMG_LoadTexture(game->renderer, TILESET_PATH);
    if (!game->tileset) {
        SDL_LogError(SDL_LOG_CATEGORY_APPLICATION, "Error creating/loading Texture: %s\n", IMG_GetError());
        return true;
    }

    game->black = IMG_LoadTexture(game->renderer, "bin/images/black.png");
    if (!game->tileset) {
        SDL_LogError(SDL_LOG_CATEGORY_APPLICATION, "Error creating/loading Texture: %s\n", IMG_GetError());
        return true;
    }

    game->rock = IMG_LoadTexture(game->renderer, "bin/images/sprite_iso/rock.png");
    if (!game->rock) {
        SDL_LogError(SDL_LOG_CATEGORY_APPLICATION, "Error creating/loading Texture: %s\n", IMG_GetError());
        return true;
    }

    game->lights = IMG_LoadTexture(game->renderer, "bin/images/sprite_iso/lights.png");
    if (!game->lights) {
        SDL_LogError(SDL_LOG_CATEGORY_APPLICATION, "Error creating/loading Texture: %s\n", IMG_GetError());
        return true;
    }

    game->nunu = IMG_LoadTexture(game->renderer, "bin/images/sprite_iso/nunuphar.png");
    if (!game->nunu) {
        SDL_LogError(SDL_LOG_CATEGORY_APPLICATION, "Error creating/loading Texture: %s\n", IMG_GetError());
        return true;
    }

    game->tree = IMG_LoadTexture(game->renderer, "bin/images/sprite_iso/tree.png");
    if (!game->tree) {
        SDL_LogError(SDL_LOG_CATEGORY_APPLICATION, "Error creating/loading Texture: %s\n", IMG_GetError());
        return true;
    }

    game->spriteset_image = IMG_LoadTexture(game->renderer, SPRITESET_PATH);
    if (!game->spriteset_image) {
        SDL_LogError(SDL_LOG_CATEGORY_APPLICATION, "Error creating/loading Texture: %s\n", IMG_GetError());
        return true;
    }

    game->sprite_egg_image = IMG_LoadTexture(game->renderer, "bin/images/sprite_iso/egg.png");
    if (!game->sprite_egg_image) {
        SDL_LogError(SDL_LOG_CATEGORY_APPLICATION, "Error creating/loading Texture: %s\n", IMG_GetError());
        return true;
    }

    game->coin_image = IMG_LoadTexture(game->renderer, "bin/images/sprite_iso/coin.png");
    if (!game->coin_image) {
        SDL_LogError(SDL_LOG_CATEGORY_APPLICATION, "Error creating/loading Texture: %s\n", IMG_GetError());
        return true;
    }

    game->music_icon = IMG_LoadTexture(game->renderer, "bin/images/interface/music.png");
    if (!game->music_icon) {
        SDL_LogError(SDL_LOG_CATEGORY_APPLICATION, "Erreur chargement icône musique : %s\n", IMG_GetError());
        return true;
    }

    game->music_mute_icon = IMG_LoadTexture(game->renderer, "bin/images/interface/music_mute.png");
    if (!game->music_mute_icon) {
        SDL_LogError(SDL_LOG_CATEGORY_APPLICATION, "Erreur chargement icône musique : %s\n", IMG_GetError());
        return true;
    }

    game->paused_icon = IMG_LoadTexture(game->renderer, "bin/images/interface/pause-play.png");
    if (!game->paused_icon) {
        SDL_LogError(SDL_LOG_CATEGORY_APPLICATION, "Erreur chargement icône pause : %s\n", IMG_GetError());
        return true;
    }

    game->doom_button_icon = IMG_LoadTexture(game->renderer, "bin/images/interface/difficult.png");
    if (!game->doom_button_icon) {
        SDL_LogError(SDL_LOG_CATEGORY_APPLICATION, "Erreur chargement icône difficult : %s\n", IMG_GetError());
        return true;
    }

    game->skin_menu_icon = IMG_LoadTexture(game->renderer, "bin/images/interface/menu_skin.png");
    if( !game->skin_menu_icon) {
        SDL_LogError(SDL_LOG_CATEGORY_APPLICATION, "Erreur chargement icône skin : %s\n", IMG_GetError());
        return true;
    }
    
    game->skin_menu_doom = IMG_LoadTexture(game->renderer, "bin/images/interface/menu_skin_doom.png");
    if (!game->skin_menu_doom) {
        SDL_LogError(SDL_LOG_CATEGORY_APPLICATION, "Erreur chargement icône skin menu : %s\n", IMG_GetError());
        return true;
    }

    game->nouvelle_partie_icon = IMG_LoadTexture(game->renderer, "bin/images/interface/new_game_button.png");
    if (!game->nouvelle_partie_icon) {
        SDL_LogError(SDL_LOG_CATEGORY_APPLICATION, "Erreur chargement icône nouvelle partie : %s\n", IMG_GetError());
        return true;
    }

    game->menu_backround = IMG_LoadTexture(game->renderer, "bin/images/interface/background.png");
    if (!game->menu_backround) {
        SDL_LogError(SDL_LOG_CATEGORY_APPLICATION, "Erreur chargement icône menu backround : %s\n", IMG_GetError());
        return true;
    }

    game->hardcore = IMG_LoadTexture(game->renderer, "bin/images/interface/menu_subtitle.png");
    if (!game->hardcore) {
        SDL_LogError(SDL_LOG_CATEGORY_APPLICATION, "Erreur chargement icône hardcore : %s\n", IMG_GetError());
        return true;
    }

    game->fais_moi_mal = IMG_LoadTexture(game->renderer, "bin/images/interface/mal.png");
    if (!game->fais_moi_mal) {
        SDL_LogError(SDL_LOG_CATEGORY_APPLICATION, "Erreur chargement icône fais moi mal : %s\n", IMG_GetError());
        return true;
    }

    game->tableau1 = IMG_LoadTexture(game->renderer, "bin/images/interface/cadre_1.png");
    if (!game->tableau1) {
        SDL_LogError(SDL_LOG_CATEGORY_APPLICATION, "Erreur chargement icône tableau1 : %s\n", IMG_GetError());
        return true;
    }
    game->tableau2 = IMG_LoadTexture(game->renderer, "bin/images/interface/cadre_2.png");
    if (!game->tableau2) {
        SDL_LogError(SDL_LOG_CATEGORY_APPLICATION, "Erreur chargement icône tableau2 : %s\n", IMG_GetError());
        return true;
    }

    game->music_on = IMG_LoadTexture(game->renderer, "bin/images/interface/music_menu_on.png");
    if (!game->music_on) {
        SDL_LogError(SDL_LOG_CATEGORY_APPLICATION, "Erreur chargement icône musique : %s\n", IMG_GetError());
        return true;
    }

    game->music_off = IMG_LoadTexture(game->renderer, "bin/images/interface/music_menu_off.png");
    if (!game->music_off) {
        SDL_LogError(SDL_LOG_CATEGORY_APPLICATION, "Erreur chargement icône musique : %s\n", IMG_GetError());
        return true;
    }
    game->ia_on = IMG_LoadTexture(game->renderer, "bin/images/interface/ia_playing.png");
    if (!game->ia_on) {
        SDL_LogError(SDL_LOG_CATEGORY_APPLICATION, "Erreur chargement icône IA on : %s\n", IMG_GetError());
        return true;
    }
    game->ia_off = IMG_LoadTexture(game->renderer, "bin/images/interface/human_playing.png");
    if (!game->ia_off) {
        SDL_LogError(SDL_LOG_CATEGORY_APPLICATION, "Erreur chargement icône IA off : %s\n", IMG_GetError());
        return true;
    }

    game->skin_menu_backround = IMG_LoadTexture(game->renderer, "bin/images/interface/grange.png");
    if (!game->skin_menu_backround) {
        SDL_LogError(SDL_LOG_CATEGORY_APPLICATION, "Erreur chargement icône skin menu : %s\n", IMG_GetError());
        return true;
    }

    game->home_interface_icon = IMG_LoadTexture(game->renderer, "bin/images/interface/home3.png");
    if (!game->home_interface_icon) {
        SDL_LogError(SDL_LOG_CATEGORY_APPLICATION, "Erreur chargement icône home : %s\n", IMG_GetError());
        return true;
    }

    game->home_menu_icon = IMG_LoadTexture(game->renderer, "bin/images/interface/home2.png");
    if (!game->home_menu_icon) {
        SDL_LogError(SDL_LOG_CATEGORY_APPLICATION, "Erreur chargement icône home : %s\n", IMG_GetError());
        return true;
    }
    game->hover = IMG_LoadTexture(game->renderer, "bin/images/interface/hover.png");
    if (!game->hover) {
        SDL_LogError(SDL_LOG_CATEGORY_APPLICATION, "Erreur chargement icône hover : %s\n", IMG_GetError());
        return true;
    }
    game->control = IMG_LoadTexture(game->renderer, "bin/images/interface/deplacement.png");
    if (!game->control) {
        SDL_LogError(SDL_LOG_CATEGORY_APPLICATION, "Erreur chargement icône control : %s\n", IMG_GetError());
        return true;
    }

    SDL_Surface *temp_surface = IMG_Load("bin/images/sprite_iso/tileset_sprite_en_mvt.png");
    // Convert the surface to a texture
    game->spriteset = SDL_CreateTextureFromSurface(game->renderer, temp_surface);
    SDL_FreeSurface(temp_surface);

    if (!game->spriteset) {
        SDL_LogError(SDL_LOG_CATEGORY_APPLICATION, "Unable to create texture: %s\n", SDL_GetError());
        return true;
    }

    SDL_SetTextureBlendMode(game->spriteset, SDL_BLENDMODE_BLEND);


    // textes ----------------------------------------------------------------
    game->title_font = TTF_OpenFont("bin/fonts/Micro5.ttf", TITLE_SIZE);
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

    game->subtitle_font = TTF_OpenFont("bin/fonts/ExpletusSans.ttf", SUBTITLE_SIZE);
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

    // sons ----------------------------------------------------------------
    game->bell_sound = Mix_LoadWAV("bin/sounds/bell_sound.ogg");
    if (!game->bell_sound) {
        fprintf(stderr, "Error loading Chunk (sounds): %s\n", Mix_GetError());
        return true;
    }
    game->xp_error_sound = Mix_LoadWAV("bin/sounds/xp_error.ogg");
    if (!game->xp_error_sound) {
        fprintf(stderr, "Error loading Chunk (sounds): %s\n", Mix_GetError());
        return true;
    }

    game->bell_tram_sound = Mix_LoadWAV("bin/sounds/cloche_tram.ogg");
    if (!game->bell_tram_sound) {
        fprintf(stderr, "Error loading Chunk (sounds): %s\n", Mix_GetError());
        return true;
    }

    game->klaxon_sound = Mix_LoadWAV("bin/sounds/klaxon.ogg");
    if (!game->klaxon_sound) {
        fprintf(stderr, "Error loading Chunk (sounds): %s\n", Mix_GetError());
        return true;
    }

    game->train_sound = Mix_LoadWAV("bin/sounds/train_sound.ogg");
    if (!game->train_sound) {
        fprintf(stderr, "Error loading Chunk (sounds): %s\n", Mix_GetError());
        return true;
    }

    game->plouf_sound = Mix_LoadWAV("bin/sounds/plouf_sound.ogg");
    if (!game->plouf_sound) {
        fprintf(stderr, "Error loading Chunk (sounds): %s\n", Mix_GetError());
        return true;
    }

    game->dead_sound = Mix_LoadWAV("bin/sounds/dead_sound.ogg");
    if (!game->dead_sound) {
        fprintf(stderr, "Error loading Chunk (sounds): %s\n", Mix_GetError());
        return true;
    }

    game->cotcot_sound = Mix_LoadWAV("bin/sounds/cotcotcot.ogg");
    if (!game->cotcot_sound) {
        fprintf(stderr, "Error loading Chunk (sounds): %s\n", Mix_GetError());
        return true;
    }

    game->doom_music = Mix_LoadMUS("bin/sounds/doom_music.ogg");
    if (!game->doom_music) {
        fprintf(stderr, "Error loading Music : %s\n", Mix_GetError());
        return true;
    }

    game->game_music = Mix_LoadMUS("bin/sounds/game_music.ogg");
    if (!game->game_music) {
        fprintf(stderr, "Error loading Music : %s\n", Mix_GetError());
        return true;
    }

    game->menu_music = Mix_LoadMUS("bin/sounds/menu_music.ogg");
    if (!game->menu_music) {
        fprintf(stderr, "Error loading Music : %s\n", Mix_GetError());
        return true;
    }

    game->skin_menu_music = Mix_LoadMUS("bin/sounds/menu_skin_music.ogg");
    if (!game->skin_menu_music) {
        fprintf(stderr, "Error loading Music : %s\n", Mix_GetError());
        return true;
    }

    game->coin_sound = Mix_LoadWAV("bin/sounds/amethyst.ogg");
    if (!game->coin_sound) {
        fprintf(stderr, "Error loading Chunk (sounds): %s\n", Mix_GetError());
        return true;
    }

    game->xp_sound = Mix_LoadWAV("bin/sounds/xp.ogg");
    if (!game->xp_sound) {
        fprintf(stderr, "Error loading Chunk (sounds): %s\n", Mix_GetError());
        return true;
    }

    game->axolotl_sound = Mix_LoadWAV("bin/sounds/axolotl.ogg");
    if (!game->axolotl_sound) {
        fprintf(stderr, "Error loading Chunk (sounds): %s\n", Mix_GetError());
        return true;
    }

    game->axolotl_dead_sound = Mix_LoadWAV("bin/sounds/axolotl_dead.ogg");
    if (!game->axolotl_dead_sound) {
        fprintf(stderr, "Error loading Chunk (sounds): %s\n", Mix_GetError());
        return true;
    }

    game->fox_sound = Mix_LoadWAV("bin/sounds/fox.ogg");
    if (!game->fox_sound) {
        fprintf(stderr, "Error loading Chunk (sounds): %s\n", Mix_GetError());
        return true;
    }

    game->fox_dead_sound = Mix_LoadWAV("bin/sounds/fox_dead.ogg");
    if (!game->fox_dead_sound) {
        fprintf(stderr, "Error loading Chunk (sounds): %s\n", Mix_GetError());
        return true;
    }

    game->parrot_sound = Mix_LoadWAV("bin/sounds/parrot.ogg");
    if (!game->parrot_sound) {
        fprintf(stderr, "Error loading Chunk (sounds): %s\n", Mix_GetError());
        return true;
    }
    game->parrot_dead_sound = Mix_LoadWAV("bin/sounds/parrot_dead.ogg");
    if (!game->parrot_dead_sound) {
        fprintf(stderr, "Error loading Chunk (sounds): %s\n", Mix_GetError());
        return true;
    }

    game->bee_sound = Mix_LoadWAV("bin/sounds/bee.ogg");
    if (!game->bee_sound) {
        fprintf(stderr, "Error loading Chunk (sounds): %s\n", Mix_GetError());
        return true;
    }
    game->bee_dead_sound = Mix_LoadWAV("bin/sounds/bee_dead.ogg");
    if (!game->bee_dead_sound) {
        fprintf(stderr, "Error loading Chunk (sounds): %s\n", Mix_GetError());
        return true;
    }

    game->frog_sound = Mix_LoadWAV("bin/sounds/frog.ogg");
    if (!game->frog_sound) {
        fprintf(stderr, "Error loading Chunk (sounds): %s\n", Mix_GetError());
        return true;
    }
    game->frog_dead_sound = Mix_LoadWAV("bin/sounds/frog_dead.ogg");
    if (!game->frog_dead_sound) {
        fprintf(stderr, "Error loading Chunk (sounds): %s\n", Mix_GetError());
        return true;
    }

    game->doom_guy_sound = Mix_LoadWAV("bin/sounds/doom_guy.ogg");
    if (!game->doom_guy_sound) {
        fprintf(stderr, "Error loading Chunk (sounds): %s\n", Mix_GetError());
        return true;
    }
    game->doom_guy_dead_sound = Mix_LoadWAV("bin/sounds/doom_guy_dead.ogg");
    if (!game->doom_guy_dead_sound) {
        fprintf(stderr, "Error loading Chunk (sounds): %s\n", Mix_GetError());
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
