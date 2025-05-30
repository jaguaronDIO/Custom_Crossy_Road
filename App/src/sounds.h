#ifndef MAIN_SDL_H

#include "main_sdl.h"

#endif

#ifndef SOUNDS_H
#define SOUNDS_H

void play_music(Mix_Music *music);
void play_sound(Mix_Chunk *sound);
void train_sounds(struct Game *game, char game_state[GS_HEIGHT][GS_WIDTH]);
bool already_playing(Mix_Chunk *sound);
void play_sound_once(Mix_Chunk *sound);
void play_sound_transition(struct Game *game);
void play_sound_dead(struct Game *game);

#endif
