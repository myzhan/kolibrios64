/* Verify the SysV bridge with a windowed palette, copied rectangles,
 * a 16-bit source, clipped blitting and queued modifier snapshots. */
#include <SDL.h>

int main(void)
{
    if (SDL_Init(SDL_INIT_VIDEO)) return 1;
    SDL_WM_SetCaption("KTCC SDL", 0);
    SDL_Surface *s = SDL_SetVideoMode(320, 200, 8, SDL_SWSURFACE);
    if (!s || s != SDL_GetVideoSurface() || s->pitch != 320) return 2;
    SDL_Color colors[] = {{0,0,0,0}, {255,0,0,0}, {0,255,0,0}, {0,0,255,0}};
    if (!SDL_SetColors(s, colors, 0, 4) || SDL_FillRect(s, 0, 1)) return 3;
    SDL_Surface *src = SDL_CreateRGBSurface(0, 80, 64, 16, 0, 0, 0, 0);
    if (!src || SDL_FillRect(src, 0, SDL_MapRGB(src->format, 0, 255, 0))) return 4;
    SDL_Rect to = {16, 16, 0, 0}, clip = {32, 32, 144, 144};
    if (!SDL_SetClipRect(s, &clip) || SDL_BlitSurface(src, 0, s, &to) ||
        to.x != 32 || to.y != 32 || to.w != 64 || to.h != 48) return 5;
    SDL_FreeSurface(src);
    SDL_SetClipRect(s, 0);
    if (SDL_Flip(s)) return 6;
    SDL_Event event;
    int pressed = 0;
    while (SDL_WaitEvent(&event)) {
        if (event.type == SDL_QUIT) break;
        if (event.type == SDL_KEYDOWN && event.key.keysym.sym == 'a' &&
            (event.key.keysym.mod & KMOD_LSHIFT) && event.key.keysym.unicode == 'A' &&
            SDL_GetKeyState(0)['a']) {
            /* Change all backing pixels, then publish only the clipped area. */
            SDL_FillRect(s, 0, 3);
            SDL_UpdateRect(s, to.x, to.y, to.w, to.h);
            pressed = 1;
        }
        if (event.type == SDL_MOUSEBUTTONDOWN && pressed &&
            event.button.button == SDL_BUTTON_LEFT && event.button.x == 128 &&
            event.button.y == 96 && !SDL_GetKeyState(0)['a']) {
            SDL_Color white = {255,255,255,0};
            if (!SDL_SetPalette(s, SDL_PHYSPAL, &white, 3, 1)) return 7;
        }
    }
    SDL_Quit();
    return 0;
}
