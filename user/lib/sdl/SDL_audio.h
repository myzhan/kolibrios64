#ifndef K64_SDL_AUDIO_H
#define K64_SDL_AUDIO_H
#include "SDL.h"

// SDL 1.2 sample and callback layout, using native-width pointers.
#define SDL_INIT_AUDIO 0x10
#define AUDIO_U8 0x0008
#define AUDIO_S8 0x8008
#define AUDIO_U16LSB 0x0010
#define AUDIO_S16LSB 0x8010
#define AUDIO_U16MSB 0x1010
#define AUDIO_S16MSB 0x9010
#define AUDIO_U16 AUDIO_U16LSB
#define AUDIO_S16 AUDIO_S16LSB
#define AUDIO_U16SYS AUDIO_U16LSB
#define AUDIO_S16SYS AUDIO_S16LSB
#define SDL_MIX_MAXVOLUME 128
typedef struct SDL_AudioSpec {
    int freq;
    Uint16 format;
    Uint8 channels,silence;
    Uint16 samples,padding;
    Uint32 size;
    void (*callback)(void *,Uint8 *,int);
    void *userdata;
} SDL_AudioSpec;
typedef enum { SDL_AUDIO_STOPPED,SDL_AUDIO_PLAYING,SDL_AUDIO_PAUSED } SDL_audiostatus;

int SDL_AudioInit(const char *driver);
void SDL_AudioQuit(void);
char *SDL_AudioDriverName(char *dst,int capacity);
int SDL_OpenAudio(SDL_AudioSpec *desired,SDL_AudioSpec *obtained);
void SDL_CloseAudio(void);
void SDL_PauseAudio(int paused);
void SDL_LockAudio(void);
void SDL_UnlockAudio(void);
SDL_audiostatus SDL_GetAudioStatus(void);
void SDL_MixAudio(Uint8 *dst,const Uint8 *src,Uint32 len,int volume);
SDL_AudioSpec *SDL_LoadWAV(const char *path,SDL_AudioSpec *spec,Uint8 **data,Uint32 *bytes);
void SDL_FreeWAV(Uint8 *data);
#endif
