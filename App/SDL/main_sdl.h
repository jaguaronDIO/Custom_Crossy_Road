#define WINDOW_TITLE "Crossy Road"

// Valeurs par défaut pour SCREEN_WIDTH et SCREEN_HEIGHT
int SCREEN_WIDTH = 1000;
int SCREEN_HEIGHT = 800;

// Valeurs par défaut pour les images, sons et polices
#define TILESET_PATH "images/tileset.png"
#define IMAGE_FLAGS IMG_INIT_PNG // constante gardant le type d'image qui sera utilisé
#define TEXT_SIZE 78
#define MIXER_FLAGS MIX_INIT_OGG  // constante gardant le type de fichier audio qui sera utilisé

// ---------------------------------------------------
// Valeurs pour la structure du jeu
#define TILE_HEIGHT 64
#define TILE_WIDTH 64
// matrice du jeu (cases)
#define MATRIX_WIDTH 20
#define MATRIX_HEIGHT 10

// Valeurs pour les types de données
#define GS_WIDTH 11  // = Game State Width
#define GRASS 0
#define GRASS_bis 1
#define ROAD_1 2
#define ROAD_2 3
#define WATER 4
#define TRACK 5
#define DEFAULT 0

// ---------------------------------------------------

// rotation du sol
#define ROTATION 0.0  // selon des expérimentations, il faut mettre 12.0

struct Game {  // définition de la structure principale /!\ certain sont des pointeurs et d'autres non
    SDL_Window *window;
    SDL_Renderer *renderer;

    SDL_Texture *tileset;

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

// à chaque boucle de jeu
void render_tiles(struct Game *game, int *tiles);
void sprite_update(struct Game *game);
int* conversion(char game_state[MATRIX_HEIGHT][GS_WIDTH]);

// fin du jeu
void game_cleanup(struct Game *game, int exit_status);
