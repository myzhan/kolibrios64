#include "SDL.h"
// K64 demo_main releases SDL on return (no hosted exit/atexit).

SDL_Surface* screen;
static int done = 0;

int main()
{
	SDL_Event event;
	if(SDL_Init(SDL_INIT_VIDEO) < 0) return 1;
	screen = SDL_SetVideoMode(320, 200, 8, SDL_SWSURFACE);
	if (!screen) return 1;
	while (!done)
	{
		while (SDL_PollEvent(&event))
		{
			switch (event.type)
			{
				case SDL_KEYDOWN:
				case SDL_QUIT:
					done = 1;
					break;
				default:
					break;
			}
		}
		if (!done) SDL_Delay(10);
	}
	return 0;
}
