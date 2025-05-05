#include "sounds.h"

void play_music(Mix_Music *music) {
    if (Mix_PlayMusic(music, -1)) { // -1 = infini boucles
        fprintf(stderr, "Error playing Music : %s\n", Mix_GetError());
    }
    if (mute) {  // couper le son directement si mode mute
      Mix_PauseMusic();
    }
}

void play_sound(Mix_Chunk *sound) {
    if (mute) {  // ne pas jouer le son si mode mute
      return;
    }
    if (Mix_PlayChannel(-1, sound, 0) == -1) {
        fprintf(stderr, "Error playing Sound : %s\n", Mix_GetError());
    }
}
