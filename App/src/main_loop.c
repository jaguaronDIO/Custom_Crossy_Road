#include "main_sdl.h"
#include "main_loop.h"
#include "sounds.h"
#include "generate.h"
#include "draw_game.h"
#include <SDL2/SDL_render.h>
#include <stdbool.h>
#include "create_print.h"

// Variables pour les déplacements : pour éviter de bouger plusieurs fois en une seule pression
bool move_up_auth;
bool move_down_auth;
bool move_left_auth;
bool move_right_auth;

int grass_modulo = 0;  // pour alterner les textures de l'herbe au bon moment

void initialize_move(struct Game *game, int dy, int dx) {
    game->is_moving = true;
    game->move_dx = dx * TILE_MOD_WIDTH;
    game->move_dy = dy * TILE_MOD_HEIGHT;
    game->move_steps = SPRITE_SLIDE_VEL;
    game->move_progress = 0;
}

// Fonction gestionnaire des déplacements
void check_if_move(struct Game *game, char game_state[MATRIX_HEIGHT_ACCESS][GS_WIDTH], int ai, char ch) {

    char p_matrix[MATRIX_HEIGHT_ACCESS][MATRIX_WIDTH_ACCESS];
    create_print_game_state(MATRIX_HEIGHT_ACCESS, GS_WIDTH, game_state, p_matrix);  // création de la matrice à afficher

    if (((game->keystate[SDL_SCANCODE_UP] || game->keystate[SDL_SCANCODE_W]) && !ai) || (ch == 'z' && ai)) {
        if (move_up_auth && !game->is_moving) {
            move_up_auth = false;
            game->sprite_direction = 0;  // direction du sprite principal (0 = haut, 1 = bas, 2 = droite, 3 = gauche)
            game->ind_sprite_animation = 1;  // lancement de l'animation
            int test = check_move_sdl(game, x - 1, y, game_state);
            if (test == 10) {  // si le mouvement est possible
                if (IS_RIVER(game_state[x-1])) {
                    if (p_matrix[x-1][y] == '~') {
                        if (RIVER_DIRECTION(game_state[x-1]) == 'd') {
                            if (p_matrix[x-1][y-1] == 'b') {
                                initialize_move(game, -1, -1);  // on initialise le mouvement
                                game->target_x = x - 1;
                                game->target_y = y-1;
                                current_score ++; // on incrémente le score si le joueur avance
                            }
                            else if (p_matrix[x-1][y+1] == 'b') {
                                initialize_move(game, -1, 1);  // on initialise le mouvement
                                game->target_x = x - 1;
                                game->target_y = y+1;
                                current_score ++; // on incrémente le score si le joueur avance
                            }
                            else {
                                game->target_x--;
                                x --;
                                game->dead = true;
                            }
                        }
                        else {
                            if (p_matrix[x-1][y+1] == 'b') {
                                initialize_move(game, -1, 1);  // on initialise le mouvement
                                game->target_x = x - 1;
                                game->target_y = y+1;
                                current_score ++; // on incrémente le score si le joueur avance
                            }
                            else if (p_matrix[x-1][y-1] == 'b') {
                                initialize_move(game, -1, -1);  // on initialise le mouvement
                                game->target_x = x - 1;
                                game->target_y = y-1;
                                current_score ++; // on incrémente le score si le joueur avance
                            }
                            else {
                                game->target_x--;
                                x --;
                                game->dead = true;
                            }
                        }
                    }
                    else {
                        initialize_move(game, -1, 0);  // on initialise le mouvement
                        game->target_x = x - 1;
                        game->target_y = y;
                        current_score ++; // on incrémente le score si le joueur avance
                    }
                }
                else {
                    initialize_move(game, -1, 0);  // on initialise le mouvement
                    game->target_x = x - 1;
                    game->target_y = y;
                    current_score ++; // on incrémente le score si le joueur avance
                }
            }
            else if (test == 1) {  // si le mouvement est mortel
                if (IS_RIVER(game_state[x])) {
                    if (RIVER_DIRECTION(game_state[x]) == 'g' && check_move_sdl(game, x - 1, y-1, game_state)) {
                        initialize_move(game, -1, -1);  // on initialise le mouvement
                        game->target_x = x - 1;
                        game->target_y = y-1;
                        current_score ++; // on incrémente le score si le joueur avance
                    }
                    else if (RIVER_DIRECTION(game_state[x]) == 'd' && check_move_sdl(game, x - 1, y+1, game_state)) {
                        initialize_move(game, -1, 1);  // on initialise le mouvement
                        game->target_x = x - 1;
                        game->target_y = y+1;
                        current_score ++; // on incrémente le score si le joueur avance
                    }
                    else {
                        game->target_y--;
                        x --;
                        game->dead = true;
                    }
                }
                else {
                    game->target_y--;
                    x --;
                    game->dead = true;
                }
            }
            else if (test == 0 && IS_RIVER(game_state[x])) {  // si le mouvement est impossible
                if (RIVER_DIRECTION(game_state[x]) == 'g' && check_move_sdl(game, x - 1, y-1, game_state)) {
                        initialize_move(game, -1, -1);  // on initialise le mouvement
                        game->target_x = x - 1;
                        game->target_y = y-1;
                        current_score ++; // on incrémente le score si le joueur avance
                    }
                else if (RIVER_DIRECTION(game_state[x]) == 'd' && check_move_sdl(game, x - 1, y+1, game_state)) {
                        initialize_move(game, -1, 1);  // on initialise le mouvement
                        game->target_x = x - 1;
                        game->target_y = y+1;
                        current_score ++; // on incrémente le score si le joueur avance
                    }
            
            }
        }
    }
    else {
        move_up_auth = true;
    }
    if (((game->keystate[SDL_SCANCODE_DOWN] || game->keystate[SDL_SCANCODE_S])&& !ai) || (ch == 's' && ai)) {
        if (move_down_auth && !game->is_moving) {
            move_down_auth = false;
            game->sprite_direction = 1;  // direction du sprite principal (0 = haut, 1 = bas, 2 = droite, 3 = gauche)
            game->ind_sprite_animation = 1;  // lancement de l'animation
            int test = check_move_sdl(game, x + 1, y, game_state);
            if (test == 10) {  // si le mouvement est possible
                if (IS_RIVER(game_state[x+1])) {
                    if (p_matrix[x+1][y] == '~') {
                        if (RIVER_DIRECTION(game_state[x+1]) == 'd') {
                            if (p_matrix[x+1][y-1] == 'b') {
                                initialize_move(game, 1, -1);  // on initialise le mouvement
                                game->target_x = x + 1;
                                game->target_y = y-1;
                                current_score --; // on incrémente le score si le joueur avance
                            }
                            else if (p_matrix[x+1][y+1] == 'b') {
                                initialize_move(game, 1, 1);  // on initialise le mouvement
                                game->target_x = x + 1;
                                game->target_y = y+1;
                                current_score --; // on incrémente le score si le joueur avance
                            }
                            else {
                                game->target_x++;
                                x ++;
                                game->dead = true;
                            }
                        }
                        else {
                            if (p_matrix[x+1][y+1] == 'b') {
                                initialize_move(game, 1, 1);  // on initialise le mouvement
                                game->target_x = x + 1;
                                game->target_y = y+1;
                                current_score --; // on incrémente le score si le joueur avance
                            }
                            else if (p_matrix[x+1][y-1] == 'b') {
                                initialize_move(game, 1, -1);  // on initialise le mouvement
                                game->target_x = x + 1;
                                game->target_y = y-1;
                                current_score --; // on incrémente le score si le joueur avance
                            }
                            else {
                                game->target_x++;
                                x ++;
                                game->dead = true;
                            }
                        }
                    
                    }
                    else {
                        initialize_move(game, 1, 0);  // on initialise le mouvement
                        game->target_x = x + 1;
                        game->target_y = y;
                        current_score --; // on décrémente le score si le joueur recule
                    }
                }
                else{
                    initialize_move(game, 1, 0);  // on initialise le mouvement
                    game->target_x = x + 1;
                    game->target_y = y;
                    current_score --; // on décrémente le score si le joueur recule
                }
            }
            else if (test == 1) {  // si le mouvement est mortel
                if (IS_RIVER(game_state[x])) {
                    if (RIVER_DIRECTION(game_state[x]) == 'g' && check_move_sdl(game, x + 1, y-1, game_state)) {
                        initialize_move(game, 1, -1);  // on initialise le mouvement
                        game->target_x = x + 1;
                        game->target_y = y-1;
                        current_score ++; // on incrémente le score si le joueur avance
                    }
                    else if (RIVER_DIRECTION(game_state[x]) == 'd' && check_move_sdl(game, x + 1, y+1, game_state)) {
                        initialize_move(game, 1, 1);  // on initialise le mouvement
                        game->target_x = x + 1;
                        game->target_y = y+1;
                        current_score ++; // on incrémente le score si le joueur avance
                    }
                    else {
                        game->target_y++;
                        x ++;
                        game->dead = true;
                    }
                }
                else {
                    game->target_y++;
                    x++;
                    game->dead = true;
                }
            }
            else if (test == 0 && IS_RIVER(game_state[x])) {  // si le mouvement est impossible
                if (RIVER_DIRECTION(game_state[x]) == 'g' && check_move_sdl(game, x + 1, y-1, game_state)) {
                        initialize_move(game, 1, -1);  // on initialise le mouvement
                        game->target_x = x + 1;
                        game->target_y = y-1;
                        current_score ++; // on incrémente le score si le joueur avance
                    }
                else if (RIVER_DIRECTION(game_state[x]) == 'd' && check_move_sdl(game, x + 1, y+1, game_state)) {
                        initialize_move(game, 1, 1);  // on initialise le mouvement
                        game->target_x = x + 1;
                        game->target_y = y+1;
                        current_score ++; // on incrémente le score si le joueur avance
                    }
            }
        }
    }
    else {
        move_down_auth = true;
    }
    if (((game->keystate[SDL_SCANCODE_LEFT] || game->keystate[SDL_SCANCODE_A]) && !ai) || (ch == 'q' && ai)) {
        if (move_left_auth && !game->is_moving) {
            move_left_auth = false;
            game->sprite_direction = 3;  // direction du sprite principal (0 = haut, 1 = bas, 2 = droite, 3 = gauche)
            game->ind_sprite_animation = 1;  // lancement de l'animation
            int test = check_move_sdl(game, x, y - 1, game_state);
            if (test == 10) {  // si le mouvement est possible
                initialize_move(game, 0, -1);  // on initialise le mouvement
                game->target_x = x;
                game->target_y = y - 1;
            }
            else if (test == 1) {  // si le mouvement est mortel
                game->target_y--;
                y --; // déplacer pour savoir où il est mort
                game->dead = true;
            }
        }
    }
    else {
        move_left_auth = true;
    }
    if (((game->keystate[SDL_SCANCODE_RIGHT] || game->keystate[SDL_SCANCODE_D]) && !ai) || (ch == 'd' && ai)) {
        if (move_right_auth && !game->is_moving) {
            move_right_auth = false;
            game->sprite_direction = 2;  // direction du sprite principal (0 = haut, 1 = bas, 2 = droite, 3 = gauche)
            game->ind_sprite_animation = 1;  // lancement de l'animation
            int test = check_move_sdl(game, x, y + 1,  game_state);
            if (test == 10) {  // si le mouvement est possible
                initialize_move(game, 0, 1);  // on initialise le mouvement
                game->target_x = x;
                game->target_y = y + 1;
            }
            else if (test == 1) {  // si le mouvement est mortel
                game->target_y++;
                y++;
                game->dead = true;
            }
        }
    }
    else {
        move_right_auth = true;
    }
}

int check_move_sdl(struct Game *game, int new_x, int new_y,  char game_state[MATRIX_HEIGHT_ACCESS][GS_WIDTH]) {
    // renvoie 0 si on ne peut pas se déplacer
    // renvoie 1 si le coup est mortel (tombé dans l'eau statique)
    // les collisions avec les sprites dynamiques seront gérées ailleurs
    // regarde sur les côtés

    if (new_y < 0 || new_y >= MATRIX_WIDTH_ACCESS) {
        return 0;  // hors de la matrice sur les côtés
    }

    new_y ++; // le game state donne des infos utiles à partir de la 2ème colonne
    // Si c'est un arbre (|), un rocher (o), ou de l'eau (~) on ne peut pas se déplacer
    if (game_state[new_x][0] == 'd') {  // si c'est une ligne dynamique, on ne vérifie pas et on dit oui
        return 10;
    }

    if (game_state[new_x][new_y] == '|') {
        return 0;
    }
    if (game_state[new_x][new_y] == 'o') {
        return 0;
    }
    if (game_state[new_x][new_y] == '~') {
        play_sound(game->plouf_sound);  // son tombé dans l'eau
        return 1;
    }
    return 10;
}

// Adapter la position du rectangle principal en fonction des coordonnées et des déplacements
void adapt_main_sprite_display(struct Game *game) {
    // Ajustement de la position du sprite principal
    int col = y + THRESHOLD;  // colonne du sprite principal
    int x_sprite_normal = (col * TILE_MOD_WIDTH) - ((SPRITE_WIDTH - TILE_MOD_WIDTH) / 2);

    int y_sprite_normal = (x * TILE_MOD_HEIGHT) - ((SPRITE_HEIGHT - TILE_MOD_HEIGHT) / 2);

    if (game->is_moving) {
        game->move_progress++;
        // déplacement progressif
        float ratio = (float)game->move_progress / game->move_steps;
        if (game->move_progress >= game->move_steps) {
            // Fin de l'animation
            x = game->target_x;
            y = game->target_y;
            game->is_moving = false;
            game->move_progress = 0;
            game->move_dx = 0;
            game->move_dy = 0;
            // Réinitialiser la position du sprite par la toute nouvelle
            game->sprite_rect.x = (y + THRESHOLD) * TILE_MOD_WIDTH - ((SPRITE_WIDTH - TILE_MOD_WIDTH) / 2);
            game->sprite_rect.y = x * TILE_MOD_HEIGHT - ((SPRITE_HEIGHT - TILE_MOD_HEIGHT) / 2);
        } else {  // continuer l'animation
            game->sprite_rect.x = x_sprite_normal + (game->move_dx * ratio);
            game->sprite_rect.y = y_sprite_normal + (game->move_dy * ratio);
        }
    } else {
        // Position normale
        if (game->on_trunk) {
            game->sprite_rect.x = game->offset_trunk;
            game->sprite_rect.y = y_sprite_normal;
        } else {
            game->sprite_rect.x = x_sprite_normal;
            game->sprite_rect.y = y_sprite_normal;
        }
    }
}

// Sert à modifier le rectangle de collision du sprite principal pour qu'il soit superposé sur l'affichage principal de ce dit sprite
void adapt_main_sprite_collision(struct Game *game) {
    // Centrer le rectangle de collision sur le sprite principal
    game->sprite_collision_rect.x = game->sprite_rect.x + REDUCE_COLLISION;
    game->sprite_collision_rect.y = game->sprite_rect.y + REDUCE_COLLISION;
    game->sprite_collision_rect.w = game->sprite_rect.w - 2 * REDUCE_COLLISION;
    game->sprite_collision_rect.h = game->sprite_rect.h - 2 * REDUCE_COLLISION;

    // On met à jour le rectangle de collision de l'oeuf (sprite principal mort)
    game->sprite_egg_rect.x = game->sprite_collision_rect.x - 2 * REDUCE_COLLISION;
    game->sprite_egg_rect.y = game->sprite_collision_rect.y - REDUCE_COLLISION;
}

void adapt_main_sprite_collision_after_display(struct Game *game) {
    // Offsets de rotation (calculés par rapport au centre de la texture temporaire)
    int offset_rot_x = (int)(((game->sprite_rect.x - MATRIX_WIDTH * TILE_MOD_WIDTH / 2) * cos(ROTATION_GROUND * 3.1416 / 180.0f) - (game->sprite_rect.y - MATRIX_HEIGHT * TILE_MOD_HEIGHT / 2) * sin(ROTATION_GROUND * 3.1416 / 180.0f)) - (game->sprite_rect.x - MATRIX_WIDTH * TILE_MOD_WIDTH / 2));
    int offset_rot_y = (int)(((game->sprite_rect.x - MATRIX_WIDTH * TILE_MOD_WIDTH / 2) * sin(ROTATION_GROUND * 3.1416 / 180.0f) + (game->sprite_rect.y - MATRIX_HEIGHT * TILE_MOD_HEIGHT / 2) * cos(ROTATION_GROUND * 3.1416 / 180.0f)) - (game->sprite_rect.y - MATRIX_HEIGHT * TILE_MOD_HEIGHT / 2));

    // Application des offsets + recentrage (comme la fenetre du jeu est centrée)
    game->sprite_collision_rect.x += game->x_offset + offset_rot_x + ((SCREEN_WIDTH - MATRIX_WIDTH * TILE_MOD_WIDTH) / 2);
    game->sprite_collision_rect.y += game->y_offset + offset_rot_y + ((SCREEN_HEIGHT - MATRIX_HEIGHT * TILE_MOD_HEIGHT) / 2) - (TILE_MOD_HEIGHT / 2);


}

// Conversion du game_state en matrice de nombres
int* conversion(char game_state[MATRIX_HEIGHT][GS_WIDTH]) {
    static int ground_matrix[MATRIX_HEIGHT][MATRIX_WIDTH];
    int road_modulo = 0;  // pour alterner les textures de la route
    grass_modulo = (grass_modulo + 1) % 2;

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
                    if (((i + grass_modulo) % 2) == 0) {
                        ground_matrix[i][j] = GRASS;
                    } else {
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
        }
        road_modulo = 0; // on réinitialise le modulo pour les routes sinon bug graphique à la prochaine ligne de route
    }
    return (int*)ground_matrix;
}

void check_collision_window(struct Game *game) {
    SDL_Rect actual_boundary = {
        RECTANGLE_TOP_LEFT_X,
        RECTANGLE_TOP_LEFT_Y + RECTANGLE_HEIGHT + SPRITE_HEIGHT,
        RECTANGLE_WIDTH,
        TILE_MOD_HEIGHT
    };

    // Vérification des collisions avec la limite réelle et non le rectangle affiché
    if (check_collision_with_player(game, &actual_boundary)) {
        game->dead = true;
    }

    // Vérification sortie de la matrice à cause des buches
    if (y < 0 || y >= MATRIX_WIDTH_ACCESS) {
        game->dead = true;  // si le joueur sort de la matrice sur les côtés
        play_sound_once(game->plouf_sound);  // son tombé dans l'eau
    }
}

void switch_clocks(int clock_line[GS_HEIGHT], int clock_sprite, int background_speed) {
    for (int i=GS_HEIGHT-2; i >= 0; i--){
        clock_line[i+1] = clock_line[i];
    }
    clock_line[0] = 0 + clock_sprite%background_speed;
}

void increase_clock(int clock_line[GS_HEIGHT], int *clock_sprite){
    *clock_sprite = *clock_sprite + 1;
    for (int i=0; i<GS_HEIGHT; i++){
        clock_line[i]++;
    }
}

void switch_lines(int train_exit_pos_line[GS_HEIGHT], SaveRectList save_exit_rects[GS_HEIGHT]) {
    // Décaler les lignes vers le bas
    for (int i = GS_HEIGHT - 1; i > 0; i--) {
        train_exit_pos_line[i] = train_exit_pos_line[i - 1];
        save_exit_rects[i] = save_exit_rects[i - 1];

        // Mettre à jour la position verticale des voitures dans la nouvelle ligne
        for (int j = 0; j < save_exit_rects[i].count; j++) {
            save_exit_rects[i].save[j].rect.y += TILE_MOD_HEIGHT;
        }
    }
    train_exit_pos_line[0] = 0;

    // Pour la partie voiture
    save_exit_rects[0].count = 0;

    // Réinitialiser les voitures de la première ligne
    for (int j = 0; j < MATRIX_WIDTH; j++) {
        save_exit_rects[0].save[j].active = 0;
        save_exit_rects[0].save[j].id = -1;
        save_exit_rects[0].save[j].x_save = 0;
    }
}

bool check_collision_with_player(struct Game *game, SDL_Rect *rect) {
    // Vérifie si le sprite principal entre en collision avec un autre rectangle
    //SDL_RenderDrawRect(game->renderer, &game->sprite_collision_rect);
    return SDL_HasIntersection(&game->sprite_collision_rect, rect);
    }


float speed_sprite(int global_speed, int i_line, int clock_line[GS_HEIGHT], int background_speed) {
    int speed = SPEED(global_speed);
    return ((float)TILE_MOD_WIDTH / (background_speed * ((float)speed + 1))) * ((clock_line[i_line]) % (background_speed * (speed + 1)));
}

void player_on_trunk_SDL(struct Game *game, int xlength, int ylength, char game_state[MATRIX_HEIGHT_ACCESS][GS_WIDTH], int clock_line[GS_HEIGHT], int background_speed) {    
    if (IS_RIVER(game_state[game->target_x]) && ((clock_line[game->target_x]) % (background_speed * (SPEED(ROAD_SPEED(game_state[game->target_x])) + 1)) == 0)) {
        if (RIVER_DIRECTION(game_state[game->target_x]) == 'g' ) {
            if (game->is_moving) {
                game->target_y--;
            }
            else {
                y--;
            }
        } else if (RIVER_DIRECTION(game_state[game->target_x]) == 'd') {
            if (game->is_moving) {
                game->target_y++;
            }
            else {
                y++;
            }
        }
    }
}
