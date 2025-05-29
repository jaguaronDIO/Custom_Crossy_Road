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
  static int last_timer[GS_HEIGHT] = {-1};
  if (mute) {
    return;  // ne pas jouer le son si mode mute
  }

  for (int i = 0; i < GS_HEIGHT; i++) {
    if (IS_TRAIN(game_state[i])) {
      int canal = i;
      int timer = TRAIN_TIMER(game_state[i]);

      // Détection si son déjà en cours pour PRE_DRAW_TRAIN
      if (timer == PRE_DRAW_TRAIN && last_timer[i] != PRE_DRAW_TRAIN) {
        if (!(Mix_Playing(i) && Mix_GetChunk(i) == game->train_sound)) {
          if (Mix_PlayChannel(i, game->train_sound, 0) == -1) {
            fprintf(stderr, "Error playing Sound : %s\n", Mix_GetError());
          }
        }
      }
      // Détection si son déjà en cours pour WARNING_TRAIN
      else if (timer == WARNING_TRAIN && last_timer[i] != WARNING_TRAIN) {
        if (!Mix_Playing(canal)) {
          Mix_PlayChannel(canal, game->bell_sound, 0);
        }
      }

      last_timer[i] = timer; // met à jour le timer précédent
    } else {
      last_timer[i] = -1; // reset si ce n'est plus une ligne de train
    }
  }
}

void play_sound_once(Mix_Chunk *sound) {
  if (mute) {  // ne pas jouer le son si mode mute
    return;
  }
  if (!already_playing(sound)) {
    if (Mix_PlayChannel(-1, sound, 0) == -1) {
      fprintf(stderr, "Error playing Sound : %s\n", Mix_GetError());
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

void play_sound_dead(struct Game *game) {
  if (mute) {  // ne pas jouer le son si mode mute
    return;
  }
  if (game->current_skin == SKIN_CKICKEN) {
    play_sound_once(game->dead_sound);
  } else if (game->current_skin == SKIN_AXOLOTL) {
    play_sound_once(game->axolotl_dead_sound);
  } else if (game->current_skin == SKIN_FOX) {
    play_sound_once(game->fox_dead_sound);
  }
  else if (game->current_skin == SKIN_PARROT) {
    play_sound_once(game->parrot_dead_sound);
  } else if (game->current_skin == SKIN_BEE) {
    play_sound_once(game->bee_dead_sound);
  } else if (game->current_skin == SKIN_FROG) {
    play_sound_once(game->frog_dead_sound);
  } else if (game->current_skin == SKIN_DOOM_GUY) {
    play_sound_once(game->doom_guy_dead_sound);
  }
}

// son lorsque appuie sur espace
void play_sound_transition(struct Game *game) {
  if (mute) {
    return;
  }
  if (game->current_skin == SKIN_CKICKEN) {
    play_sound_once(game->cotcot_sound);
  } else if (game->current_skin == SKIN_AXOLOTL) {
    play_sound_once(game->axolotl_sound);
  } else if (game->current_skin == SKIN_FOX) {
    play_sound_once(game->fox_sound);
  }
  else if (game->current_skin == SKIN_PARROT) {
    play_sound_once(game->parrot_sound);
  } else if (game->current_skin == SKIN_BEE) {
    play_sound_once(game->bee_sound);
  } else if (game->current_skin == SKIN_FROG) {
    play_sound_once(game->frog_sound);
  } else if (game->current_skin == SKIN_DOOM_GUY) {
    play_sound_once(game->doom_guy_sound);
  }
}
