#include "sounds.h"
#include "generate.h"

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

void train_sounds(struct Game *game, char game_state[GS_HEIGHT][GS_WIDTH]) {
  for (int i = 0; i < GS_HEIGHT; i++) {
    if (IS_TRAIN(game_state[i])) {  // si ligne de train
      int canal = i; // Un canal par ligne de train

      if (TRAIN_TIMER(game_state[i]) == PRE_DRAW_TRAIN) {  // si le train vient de sortir
        // Vérifie si le son du train n'est pas déjà joué sur ce canal
        if (!Mix_Playing(canal)) {
          Mix_PlayChannel(canal, game->train_sound, 0);
        }
      }
      else if (TRAIN_TIMER(game_state[i]) == WARNING_TRAIN) {  // si le train va sortir
        // Vérifie si le son de la cloche n'est pas déjà joué sur ce canal
        if (!Mix_Playing(canal)) {
          Mix_PlayChannel(canal, game->bell_sound, 0);
        }
      }
    }
  }
}

bool already_playing(Mix_Chunk *sound) {
  // Vérifier si le son est déjà en cours
  int is_playing = 0;
  int num_channels = Mix_AllocateChannels(-1); // obtenir le nombre de canaux
  for (int ch = 0; ch < num_channels; ch++) {
    if (Mix_Playing(ch) && Mix_GetChunk(ch) == sound) {
      is_playing = 1;
      break;
    }
  }
  return is_playing;
}
