// The two original sources are kept separately. The older file has no
// includes of its own and relies on SDL.h being visible here.
#include "SDL.h"
#define main test_window
#include "SDLTest.c"
#undef main
#define main test_gradient
#include "SDLTest_old.c"
#undef main

// Show all 256 indices, then rotate their physical palette in place.
// Left click changes the clicked swatch only. Space cycles the palette.
static int test_palette(void) {
    if (SDL_Init(SDL_INIT_VIDEO)<0) return 1;
    SDL_WM_SetCaption("SDL 1.2 - 256 colors",0);
    SDL_Surface *s=SDL_SetVideoMode(320,200,8,SDL_SWSURFACE);
    if (!s) return 1;
    SDL_Color colors[256];
    for (int i=0;i<256;i++) colors[i]=(SDL_Color){(i&15)*17,(i>>4)*17,255-i,0};
    if (!SDL_SetColors(s,colors,0,256)) return 1;
    for (int i=0;i<256;i++) {
        SDL_Rect box={(i&15)*20,((i>>4)*200)/16,20,12+((i>>4)&1)};
        SDL_Color c=colors[i];
        SDL_FillRect(s,&box,SDL_MapRGB(s->format,c.r,c.g,c.b));
    }
    SDL_Flip(s);
    SDL_Event e;
    int phase=0;
    while (SDL_WaitEvent(&e)) {
        if (e.type==SDL_QUIT) break;
        if (e.type==SDL_KEYDOWN) {
            if (e.key.keysym.sym!=SDLK_SPACE) break;
            phase=(phase+1)&255;
            SDL_SetPalette(s,SDL_PHYSPAL,colors+phase,0,256-phase);
            SDL_SetPalette(s,SDL_PHYSPAL,colors,256-phase,phase);
        }
        if (e.type==SDL_MOUSEBUTTONDOWN && e.button.button==SDL_BUTTON_LEFT) {
            int index=((Uint8 *)s->pixels)[e.button.y*s->pitch+e.button.x];
            SDL_Color white={255,255,255,0};
            SDL_SetPalette(s,SDL_PHYSPAL,&white,index,1);
        }
    }
    return 0;
}
#include "sound.c"

static int equal(const char *s,const char *v) {
    while (*s && *s==*v) { ++s; ++v; }
    return *s==*v;
}
int demo_main(char *args) {
    SDL_WM_SetCaption("SDLTest",0);
    int wave=args[0]=='w' && args[1]=='a' && args[2]=='v' && args[3]==' ';
    int result=wave ? sound_demo(args+4) :
               equal(args,"audio") ? sound_demo("") :
               equal(args,"old") ? test_gradient(0,0) :
               equal(args,"palette") ? test_palette() : test_window();
    SDL_Quit();
    return result;
}
