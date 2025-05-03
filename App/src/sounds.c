#include "sounds.h"

void play_music(Mix_Music *music) {
    if (Mix_PlayMusic(music, -1)) { // -1 = infini boucles
        fprintf(stderr, "Error playing Music : %s\n", Mix_GetError());
    }
    if (mute) {  // couper le son directement si mode mute
      Mix_PauseMusic();
    }
}
