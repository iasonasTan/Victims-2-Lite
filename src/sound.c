#include "sound.h"

#include <SDL2/SDL.h>
#include <SDL2/SDL_mixer.h>

Mix_Chunk* sfxScoreInc_p;
Mix_Chunk* sfxScoreDec_p;

void initSound(Sound* sound_p) {
    Mix_Init(SDL_INIT_AUDIO);
    Mix_OpenAudio(44100, MIX_DEFAULT_FORMAT, 2, 2048);
    sound_p->music_p = Mix_LoadMUS("music2.wav");
    sfxScoreInc_p = Mix_LoadWAV("score_increased.wav");
    sfxScoreDec_p = Mix_LoadWAV("score_decreased.wav");
}

void quitSound(Sound* sound_p) {
    Mix_FreeChunk(sfxScoreInc_p);
    Mix_FreeChunk(sfxScoreDec_p);
    Mix_FreeMusic(sound_p->music_p);
    Mix_CloseAudio();
    Mix_Quit();
}
