#pragma once

#include <SDL2/SDL_mixer.h>

typedef struct {
    Mix_Music* music_p;
} Sound;

extern Mix_Chunk* sfxScoreInc_p;
extern Mix_Chunk* sfxScoreDec_p;

void initSound(Sound* sound_p);

void quitSound(Sound* sound_p);
