#ifndef K64_SDL_H
#define K64_SDL_H

/* Source-compatible SDL 1.2 video and input subset for freestanding K64 C.
 * Define K64_SDL_AUDIO and include audio-entry.inc for PCM callbacks.
 * Link SDL.c and include k64.inc once in the application image.
 * KTCC supplies both the startup trampoline and the audio implementation. */
#if defined(__TINYC__) && defined(__KOLIBRIOS64__) && !defined(K64_SDL_AUDIO)
#define K64_SDL_AUDIO 1
#endif
typedef unsigned char Uint8;
typedef unsigned short Uint16;
typedef short Sint16;
typedef unsigned Uint32;
typedef int Sint32;

#define SDL_INIT_VIDEO 0x20
#define SDL_SWSURFACE 0
#define SDL_SRCCOLORKEY 0x1000
#define SDL_SRCALPHA 0x10000
#define SDL_ALPHA_OPAQUE 255
#define SDL_ALPHA_TRANSPARENT 0
#define SDL_HWSURFACE 1
#define SDL_HWPALETTE 0x20000000u
#define SDL_DOUBLEBUF 0x40000000u
#define SDL_FULLSCREEN 0x80000000u
#define SDL_LOGPAL 1
#define SDL_PHYSPAL 2
#define SDL_MUSTLOCK(surface) 0
#define SDL_BUTTON(n) (1u<<((n)-1))
enum { SDL_BUTTON_LEFT=1, SDL_BUTTON_MIDDLE, SDL_BUTTON_RIGHT, SDL_BUTTON_WHEELUP,
       SDL_BUTTON_WHEELDOWN };
enum { SDL_RELEASED, SDL_PRESSED };
enum { SDL_KEYDOWN=2, SDL_KEYUP, SDL_MOUSEMOTION, SDL_MOUSEBUTTONDOWN,
       SDL_MOUSEBUTTONUP, SDL_QUIT=12, SDL_VIDEOEXPOSE=17 };
enum { SDLK_UNKNOWN=0, SDLK_BACKSPACE=8, SDLK_TAB=9, SDLK_RETURN=13,
       SDLK_ESCAPE=27, SDLK_SPACE=32, SDLK_DELETE=127,
       SDLK_UP=273, SDLK_DOWN, SDLK_RIGHT, SDLK_LEFT, SDLK_INSERT, SDLK_HOME,
       SDLK_END, SDLK_PAGEUP, SDLK_PAGEDOWN, SDLK_F1, SDLK_F2, SDLK_F3, SDLK_F4,
       SDLK_F5, SDLK_F6, SDLK_F7, SDLK_F8, SDLK_F9, SDLK_F10, SDLK_F11, SDLK_F12,
       SDLK_RSHIFT=303, SDLK_LSHIFT, SDLK_RCTRL, SDLK_LCTRL, SDLK_RALT, SDLK_LALT,
       SDLK_LAST=323 };
enum { KMOD_NONE=0, KMOD_LSHIFT=1, KMOD_RSHIFT=2, KMOD_LCTRL=64, KMOD_RCTRL=128,
       KMOD_LALT=256, KMOD_RALT=512, KMOD_SHIFT=3, KMOD_CTRL=192, KMOD_ALT=768 };
typedef int SDLKey, SDLMod;
typedef enum { SDL_FALSE, SDL_TRUE } SDL_bool;
typedef struct { Uint8 r,g,b,unused; } SDL_Color;
typedef struct { int ncolors; SDL_Color *colors; } SDL_Palette;
typedef struct { Sint16 x,y; Uint16 w,h; } SDL_Rect;
typedef struct {
    SDL_Palette *palette;
    Uint8 BitsPerPixel,BytesPerPixel;
    Uint8 Rloss,Gloss,Bloss,Aloss,Rshift,Gshift,Bshift,Ashift;
    Uint32 Rmask,Gmask,Bmask,Amask;
    Uint32 colorkey;
    Uint8 alpha;
} SDL_PixelFormat;
typedef struct {
    Uint32 flags;
    SDL_PixelFormat *format;
    int w,h;
    Uint16 pitch;
    void *pixels;
    SDL_Rect clip_rect;
    unsigned locked;
} SDL_Surface;
typedef struct { Uint8 scancode; SDLKey sym; SDLMod mod; Uint16 unicode; } SDL_keysym;
typedef struct { Uint8 type,which,state; SDL_keysym keysym; } SDL_KeyboardEvent;
typedef struct { Uint8 type,which,state; Uint16 x,y; Sint16 xrel,yrel; } SDL_MouseMotionEvent;
typedef struct { Uint8 type,which,button,state; Uint16 x,y; } SDL_MouseButtonEvent;
typedef struct { Uint8 type; } SDL_QuitEvent;
typedef union {
    Uint8 type;
    SDL_KeyboardEvent key;
    SDL_MouseMotionEvent motion;
    SDL_MouseButtonEvent button;
    SDL_QuitEvent quit;
} SDL_Event;

int SDL_Init(Uint32 flags);
void SDL_Quit(void);
const char *SDL_GetError(void);
void SDL_WM_SetCaption(const char *title,const char *icon);
SDL_Surface *SDL_SetVideoMode(int width,int height,int bpp,Uint32 flags);
SDL_Surface *SDL_GetVideoSurface(void);
SDL_Surface *SDL_CreateRGBSurface(Uint32,int,int,int,Uint32,Uint32,Uint32,Uint32);
SDL_Surface *SDL_CreateRGBSurfaceFrom(void *,int,int,int,int,Uint32,Uint32,Uint32,Uint32);
void SDL_FreeSurface(SDL_Surface *);
SDL_bool SDL_SetClipRect(SDL_Surface *,const SDL_Rect *);
void SDL_GetClipRect(SDL_Surface *,SDL_Rect *);
int SDL_SetColorKey(SDL_Surface *,Uint32 flags,Uint32 color);
int SDL_SetAlpha(SDL_Surface *,Uint32 flags,Uint8 alpha);
int SDL_BlitSurface(SDL_Surface *,SDL_Rect *,SDL_Surface *,SDL_Rect *);
#define SDL_UpperBlit SDL_BlitSurface
Uint32 SDL_MapRGB(const SDL_PixelFormat *,Uint8 r,Uint8 g,Uint8 b);
Uint32 SDL_MapRGBA(const SDL_PixelFormat *,Uint8,Uint8,Uint8,Uint8);
void SDL_GetRGB(Uint32,const SDL_PixelFormat *,Uint8 *,Uint8 *,Uint8 *);
void SDL_GetRGBA(Uint32,const SDL_PixelFormat *,Uint8 *,Uint8 *,Uint8 *,Uint8 *);
int SDL_SetPalette(SDL_Surface *,int flags,SDL_Color *,int first,int count);
int SDL_SetColors(SDL_Surface *,SDL_Color *,int first,int count);
int SDL_LockSurface(SDL_Surface *);
void SDL_UnlockSurface(SDL_Surface *);
int SDL_FillRect(SDL_Surface *,SDL_Rect *,Uint32 color);
int SDL_Flip(SDL_Surface *);
void SDL_UpdateRect(SDL_Surface *,Sint32 x,Sint32 y,Uint32 w,Uint32 h);
void SDL_UpdateRects(SDL_Surface *,int count,SDL_Rect *);
int SDL_PollEvent(SDL_Event *);
int SDL_WaitEvent(SDL_Event *);
Uint8 *SDL_GetKeyState(int *count);
SDLMod SDL_GetModState(void);
Uint8 SDL_GetMouseState(int *x,int *y);
Uint32 SDL_GetTicks(void);
void SDL_Delay(Uint32 ms);
#ifdef K64_SDL_AUDIO
#include "SDL_audio.h"
#endif
#endif
