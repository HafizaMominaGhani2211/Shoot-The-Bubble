#ifndef SOUND_H
#define SOUND_H

#include "s2d.h"

typedef struct {
    S2D_Sound *shoot;
    S2D_Sound *pop;
    S2D_Sound *win;
    S2D_Sound *lose;
    S2D_Music *music;
} SoundBank;

void sound_load(SoundBank *bank);

void sound_play_shoot(SoundBank *bank);
void sound_play_pop(SoundBank *bank);
void sound_play_win(SoundBank *bank);
void sound_play_lose(SoundBank *bank);

/* Starts the background music looping. Safe no-op if music failed to load. */
void sound_start_music(SoundBank *bank);

/* Frees every loaded sound/music resource. Call once, at shutdown. */
void sound_free(SoundBank *bank);

#endif /* SOUND_H */
