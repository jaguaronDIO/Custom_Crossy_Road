#ifndef MAIN_SDL_H
#define MAIN_SDL_H

// Inclusion des librairies externes
#include <SDL2/SDL.h>
#include <SDL2/SDL_image.h>
#include <SDL2/SDL_rect.h>
#include <SDL2/SDL_render.h>
#include <SDL2/SDL_ttf.h>
#include <SDL2/SDL_mixer.h>
#include <SDL2/SDL_surface.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <sys/time.h>
#include <time.h>
#include <unistd.h>
#include <locale.h>

// Valeurs par défaut pour la fenêtre (SCREEN_WIDTH et SCREEN_HEIGHT)
#define WINDOW_TITLE "Crossy Road"
extern int SCREEN_WIDTH;  // il faut mettre extern car elle sera utilisée dans plusieurs fichiers
extern int SCREEN_HEIGHT;  // elles seront initialisées dans la fonction initialize_screen_resolution
#define FPS_WAIT 16

// Pour la position du joueur
extern int x;
extern int y;

extern int current_score;            // Variable pour le score
extern int current_score_max;       // Variable pour le score maximum actuel
extern int best_score;               // Variable pour le meilleur score

extern bool mute;                       // Variable pour savoir si le son est coupé ou non
extern bool game_running;        // état du jeu
extern bool init;                // pour le premier affichage
extern bool paused;              // pour le texte de pause
extern bool death;              // pour le texte de mort
extern int money;              // pour le nombre de pièces

// Valeurs par défaut pour les images, sons et polices
#define TILESET_PATH "bin/images/tileset_128.png"  // mettre le bon tileset en fonction de la résolution voulue
#define IMAGE_FLAGS IMG_INIT_PNG // constante gardant le type d'image qui sera utilisé
#define TITLE_SIZE 150
#define SUBTITLE_SIZE 40
#define NUMBER_WIDTH 15
#define MIXER_FLAGS MIX_INIT_OGG  // constante gardant le type de fichier audio qui sera utilisé

// ---------------------------------------------------
// Valeurs pour la structure du jeu
#define TILE_HEIGHT 128 // taille des tuiles du TILESET
#define TILE_WIDTH 128
// matrice du jeu souhaitée (cases affichées)
#define MATRIX_WIDTH 16
#define MATRIX_HEIGHT 10
// taille tuile voulue
#define TILE_MOD_HEIGHT 100  // taille des tuiles (redimensionnées par SDL)
#define TILE_MOD_WIDTH 100
// matrice de jeu accessible et gérée par la version terminal
#define MATRIX_WIDTH_ACCESS 10
#define MATRIX_HEIGHT_ACCESS 10
// seuil pour savoir si on est dans la partie jouable ou non
#define THRESHOLD (int)((MATRIX_WIDTH - MATRIX_WIDTH_ACCESS) / 2)  // seuil pour savoir si on est dans la partie jouable ou non


// pour la suppression des contours du jeu (rectange encerclant le sol)
// conseillé (taille pour 100) : 1450 et 620
#define RECTANGLE_WIDTH 1450 // Mettre SCREEN_WIDTH pour désactiver ####
#define RECTANGLE_HEIGHT 620  // Mettre SCREEN_HEIGHT pour désactiver ####
// pour éviter que le sol bouge à vers la gauche quand on remonte le sol. Conseillé : 5. Formule : int(1/tan(ROTATION_GROUND))
#define MAGIC_COOLDOWN 5

// Récupération des points du rectangle de la fenêtre de jeu
#define RECTANGLE_TOP_LEFT_X (SCREEN_WIDTH / 2 - RECTANGLE_WIDTH / 2)
#define RECTANGLE_TOP_LEFT_Y (SCREEN_HEIGHT / 2 - RECTANGLE_HEIGHT / 2)
#define RECTANGLE_BOTTOM_RIGHT_X (SCREEN_WIDTH / 2 + RECTANGLE_WIDTH / 2)
#define RECTANGLE_BOTTOM_RIGHT_Y (SCREEN_HEIGHT / 2 + RECTANGLE_HEIGHT / 2)

// pour les interfaces
#define SCROLL_TITLE 8  // vitesse de montée du titre
#define BUTTON_SIZE 40  // taille des boutons

// Valeurs pour les types de données
#define GS_WIDTH 11  // = Game State Width
#define GS_HEIGHT 10 
#define GRASS 0
#define GRASS_bis 1
#define ROAD_1 2
#define ROAD_2 3
#define WATER 4
#define TRACK 5
#define DEFAULT 0

// Taille pour le sprite principal (le poulet)
#define SPRITE_WIDTH 64  // taille voulue sur le rendu
#define SPRITE_HEIGHT 64
#define SPRITESET_WIDTH 96
#define SPRITESET_HEIGHT 96
#define IND_MAX_ANIMATION 6  // nombre d'images de l'animation du sprite principal
#define IND_MAX_ANIMATION_2 4  // nombre d'images de l'animation pour skin 2
#define COOLDOWN_ANIMATION 3  // temps d'attente entre chaque image de l'animation (xSDL_Delay)
#define SPRITE_SLIDE_VEL 10 // en combien d'étapes le sprite glisse d'une case à l'autre

// Taille pour les autres sprites
#define TREE_WIDTH 80
#define TREE_HEIGHT 150
#define ROCK_WIDTH 80
#define ROCK_HEIGHT 80
#define NUNU_WIDTH 90
#define NUNU_HEIGHT 90
#define LIGHT_WIDTH 40
#define LIGHT_HEIGHT 100
#define LIGHT_IMAGE_W 400
#define LIGHT_IMAGE_H 1000
#define COIN_WIDTH 50
#define COIN_HEIGHT 50


// Valeurs pour les sprites en mouvement
// Longueur des sprites sur le spriteset
#define SPRITE_MV_HEIGHT 180
#define TRAIN_LENGHT 341
#define CAR_RIGHT_LENGTH 210
#define TRUCK_LEFT_LENGTH 240
#define CAR_LEFT_LENGTH 245
#define TRUNK_LENGTH 270
#define TRUCK_RIGHT_LENGTH 190
#define BUS_LENGTH 272
#define TRAM_LENGTH 265
// Position d'origine
#define TRAIN_POS 0
#define CAR_RIGHT_POS TRAIN_POS + TRAIN_LENGHT
#define TRUCK_LEFT_POS CAR_RIGHT_POS + CAR_RIGHT_LENGTH
#define CAR_LEFT_POS TRUCK_LEFT_POS + TRUCK_LEFT_LENGTH
#define TRUNK_POS CAR_LEFT_POS + CAR_LEFT_LENGTH
#define TRUCK_RIGHT_POS TRUNK_POS + TRUNK_LENGTH + 5 // on rajoute un léger offset pour garder la meme taille de tronc
#define BUS_POS 1505
#define TRAM_POS 1790
// Rotation des éléments et ajustement position
#define TRAIN_ROTATION 1
#define TRAIN_GAP 60

#define CAR_RIGHT_ROTATION -21
#define CAR_LEFT_ROTATION -25

#define HEIGHT_MOD_TRUCK 150
#define OFFSET_TRUCK_Y -45
#define TRUCK_RIGHT_ROTATION -13
#define TRUCK_LEFT_ROTATION -13

#define OFFSET_BUS_Y -45
#define OFFSET_TRAM_Y -45
#define BUS_RIGHT_ROTATION -5
#define TRAM_LEFT_ROTATION -5

#define LOG_ROTATION -21
#define EMERGING_LOG_SIZE 128

// Autre paramètres
#define PRE_DRAW_TRAIN 3  // Temps du timer où il faut commencer à aficher le train
#define WARNING_TRAIN 10  // Temps du timer où il faut commencer à afficher le feu rouge

#define REDUCE_COLLISION 15 // pour réduire la taille de la collision du sprite principal

typedef struct {
    SDL_Rect rect;
    int active; // 1 si l'élément est encore visible, 0 sinon
    int id; // identifiant de l'élément
    int x_save; // position de l'élément (case)
} SaveRect;

typedef struct {
    SaveRect save[MATRIX_WIDTH]; // à définir selon le max possible d'éléments sur une ligne
    int count;
} SaveRectList;

// paramètres pour les menus
#define BUTTON_MENU_HEIGHT 150
#define BUTTON_MENU_WIDTH 250
#define DECALAGE_CADRE 30
#define CADRE_WIDTH 300
#define CADRE_HEIGHT 300
#define DECALAGE 125
#define NB_DECALAGE 3
#define OFFSET_ROAD_MENU 50
#define BUTTON_MENU_X (SCREEN_WIDTH / 2 - BUTTON_MENU_WIDTH / 2) - (NB_DECALAGE * (DECALAGE + BUTTON_MENU_WIDTH))/2
#define BUTTON_MENU_Y_TOP SCREEN_HEIGHT / 2 - BUTTON_MENU_HEIGHT + OFFSET_ROAD_MENU
#define BUTTON_MENU_Y_BOTTOM (SCREEN_HEIGHT / 2) + OFFSET_ROAD_MENU + TILE_MOD_HEIGHT;
#define HOVER_OFFSET_X BUTTON_MENU_WIDTH / 5
#define HOVER_OFFSET_Y BUTTON_MENU_HEIGHT / 2
#define SECONDARY_BUTTON_SIZE 50 // taille des boutons secondaires (bouton de son, ia)
 

// rotation du sol
#define ROTATION_GROUND 12.0  // selon des expérimentations, il faut mettre 12.0
#define COUNTER_ROTATION_SPRITE -6 // Pour que les sprites soient orientés de 12 - 6 = 6°.
#define SMOOTHING_VEL 3  // clock a atteindre pour que la vitesse soit lissée

// ---------------------------------------------------

// Pour le jeu
#define STAGE_DIFFICULTY_MEDIUM 100
#define STAGE_DIFFICULTY_HARD 200
#define GAP_LINES_BETWEEN_STAGE MATRIX_HEIGHT_ACCESS - 3  // nombre de lignes entre chaque difficulté


// Pour les skins
#define UNIT_PRICE 25
#define SKIN_PRICE(i) i*UNIT_PRICE
#define AMOUNT_OF_SKIN_SDL 6  // nombre de skins disponibles
#define SKIN_CKICKEN 0
#define SKIN_AXOLOTL 1
#define SKIN_FOX 2
#define SKIN_PARROT 3
#define SKIN_BEE 4
#define SKIN_FROG 5
#define SKIN_DOOM_GUY 6

#define SPRITESET_PATH "bin/images/sprite_iso/spriteset.png"  // chemin vers le spriteset principal
#define SPRITESET_PATH_1 "bin/images/sprite_iso/spriteset_1.png"  // chemin vers un autre spriteset
#define SPRITESET_PATH_2 "bin/images/sprite_iso/spriteset_2.png"  // chemin vers un autre spriteset
#define SPRITESET_PATH_3 "bin/images/sprite_iso/spriteset_3.png"  // chemin vers un autre spriteset
#define SPRITESET_PATH_4 "bin/images/sprite_iso/spriteset_4.png"  // chemin vers un autre spriteset
#define SPRITESET_PATH_5 "bin/images/sprite_iso/spriteset_5.png"  // chemin vers un autre spriteset
#define SPRITESET_PATH_6 "bin/images/sprite_iso/spriteset_6.png"  // chemin vers un autre spriteset
// ---------------------------------------------------


struct Game {  // définition de la structure principale /!\ certain sont des pointeurs et d'autres non
    int y_offset;  // pour le décalage vertical
    int x_offset;  // pour le décalage horizontal
    int counter_offset_y;  // pour le décalage horizontal
    int velocity;  // vitesse de déplacement de la carte
    int velocity_default;  // vitesse de déplacement de la carte par défaut
    int sprite_direction;  // direction du sprite principal (0 = haut, 1 = bas, 2 = droite, 3 = gauche)
    int ind_sprite_animation;  // pour l'animation du sprite principal (index de l'image)
    int current_ind_max_animation;  // pour l'animation du sprite principal (index de l'image)
    bool dead;
    // Animation de déplacement
    bool is_moving;
    int move_dx; // déplacement en x (pixels)
    int move_dy; // déplacement en y (pixels)
    int move_steps; // nombre d'étapes de l'animation
    int move_progress; // progression actuelle de l'animation
    int target_x, target_y; // position cible
    // pour le mouvement du joueur sur une rivière
    bool on_trunk; // joueur sur un tronc
    int offset_trunk; // décalage du joueur par rapport au tronc
    // autre
    int current_skin;  // skin actuel du sprite principal


    // SDL
    SDL_Window *window;
    SDL_Renderer *renderer;

    SDL_Texture *tileset;
    SDL_Texture *black;

    SDL_Texture *rock;
    SDL_Rect rock_rect;
    SDL_Texture *nunu;
    SDL_Rect nunu_rect;
    SDL_Texture *tree;
    SDL_Rect tree_rect;
    SDL_Texture *spriteset;
    SDL_Texture *lights;
    SDL_Rect lights_rect;

    TTF_Font *title_font;
    TTF_Font *subtitle_font;
    SDL_Color title_color;
    SDL_Rect title_rect;
    SDL_Texture *title_image;
    SDL_Color subtitle_color;
    SDL_Rect subtitle_rect;
    SDL_Texture *subtitle_image;

    SDL_Rect pause_rect;
    SDL_Texture *pause_text_image;
    SDL_Rect death_rect;
    SDL_Texture *death_text_image;

    SDL_Rect outer_rect;  // rectangle pour le contour de l'écran

    SDL_Texture *spriteset_image;
    SDL_Rect sprite_rect;
    SDL_Rect sprite_collision_rect;
    SDL_Texture *sprite_egg_image;
    SDL_Rect sprite_egg_rect;

    SDL_Texture *coin_image;
    SDL_Rect coin_rect;

    Mix_Chunk *bell_sound;
    Mix_Chunk *bell_tram_sound;
    Mix_Chunk *klaxon_sound;
    Mix_Chunk *train_sound;
    Mix_Chunk *plouf_sound;
    Mix_Chunk *dead_sound;
    Mix_Chunk *cotcot_sound;
    Mix_Chunk *fox_sound;
    Mix_Chunk *fox_dead_sound;
    Mix_Chunk *parrot_sound;
    Mix_Chunk *parrot_dead_sound;
    Mix_Chunk *bee_sound;
    Mix_Chunk *bee_dead_sound;
    Mix_Chunk *frog_sound;
    Mix_Chunk *frog_dead_sound;
    Mix_Chunk *doom_guy_sound;
    Mix_Chunk *doom_guy_dead_sound;
    Mix_Chunk *coin_sound;
    Mix_Chunk *xp_sound;
    Mix_Chunk *axolotl_sound;
    Mix_Chunk *axolotl_dead_sound;
    Mix_Chunk *xp_error_sound;
    Mix_Music *menu_music;
    Mix_Music *game_music;
    Mix_Music *doom_music;
    Mix_Music *skin_menu_music;
    

    SDL_Rect mute_button_rect;  // rectangle pour le bouton de son
    SDL_Texture *music_icon; // icône du bouton mute
    SDL_Texture *music_mute_icon; // icône du bouton son
    SDL_Rect paused_button_rect;  // rectangle pour le bouton de pause
    SDL_Texture *paused_icon; // icône du bouton pause    
    SDL_Rect doom_button_rect;
    SDL_Texture *doom_button_icon; // icône du bouton doom
    SDL_Rect skin_menu_button_rect;  // rectangle pour le bouton de skin
    SDL_Texture *skin_menu_icon; // icône du bouton skin
    SDL_Rect nouvelle_partie_rect;
    SDL_Texture *nouvelle_partie_icon;
    SDL_Texture *menu_backround;
    SDL_Texture *hardcore;
    SDL_Rect hardcore_rect;
    SDL_Texture *tableau1;
    SDL_Texture *tableau2;
    SDL_Rect tableau_rect2;
    SDL_Rect tableau_rect[AMOUNT_OF_SKIN_SDL];  // rectangles pour les skins
    SDL_Texture *music_on;
    SDL_Texture *music_off;
    SDL_Rect music_rect;
    SDL_Texture *ia_on;
    SDL_Texture *ia_off;
    SDL_Rect ia_rect;
    SDL_Texture *skin_menu_backround;
    SDL_Texture *home_interface_icon;
    SDL_Rect home_interface_icon_rect;
    SDL_Texture *home_menu_icon;
    SDL_Rect home_menu_icon_rect;
    SDL_Texture *skin_menu_doom;
    SDL_Rect skin_menu_doom_rect;
    SDL_Texture *fais_moi_mal;
    SDL_Rect fais_moi_mal_rect;
    SDL_Texture *skins[AMOUNT_OF_SKIN_SDL];
    SDL_Rect skin_rects[AMOUNT_OF_SKIN_SDL];  // rectangles pour les skins
    SDL_Texture *hover;
    SDL_Rect hover_rect;  // rectangle pour le survol du bouton
    SDL_Rect skin_price_rects[AMOUNT_OF_SKIN_SDL];  // rectangles pour les prix des skins
    SDL_Rect total_money_rect;  // rectangle pour le nombre de pièces

    const Uint8* keystate;
};


void initialization(struct Game *game);
void change_skin(struct Game *game, int skin);
void game_cleanup(struct Game *game);
bool sdl_initialize(struct Game *game);
bool load_media(struct Game *game);
void initialize_screen_resolution(void);

#endif
