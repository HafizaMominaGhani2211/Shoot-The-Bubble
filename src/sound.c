#include <stddef.h>
#include "sound.h"

void sound_load(SoundBank *bank) {
    bank->shoot = S2D_CreateSound("assets/sounds/shoot.wav");
    bank->pop   = S2D_CreateSound("assets/sounds/pop.wav");
    bank->win   = S2D_CreateSound("assets/sounds/win.wav");
    bank->lose  = S2D_CreateSound("assets/sounds/lose.wav");
    bank->music = S2D_CreateMusic("assets/sounds/bg_music.wav");
}

void sound_play_shoot(SoundBank *bank) {
    if (bank->shoot != NULL) S2D_PlaySound(bank->shoot);
}

void sound_play_pop(SoundBank *bank) {
    if (bank->pop != NULL) S2D_PlaySound(bank->pop);
}

void sound_play_win(SoundBank *bank) {
    if (bank->win != NULL) S2D_PlaySound(bank->win);
}

void sound_play_lose(SoundBank *bank) {
    if (bank->lose != NULL) S2D_PlaySound(bank->lose);
}

void sound_start_music(SoundBank *bank) {
    if (bank->music != NULL) S2D_PlayMusic(bank->music, true); /* true = loop forever */
}

void sound_free(SoundBank *bank) {
    if (bank->shoot != NULL) S2D_FreeSound(bank->shoot);
    if (bank->pop   != NULL) S2D_FreeSound(bank->pop);
    if (bank->win   != NULL) S2D_FreeSound(bank->win);
    if (bank->lose  != NULL) S2D_FreeSound(bank->lose);
    if (bank->music != NULL) S2D_FreeMusic(bank->music);
}
