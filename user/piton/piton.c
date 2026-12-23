/* Native display and timer adapters for Piton 0.3.1. */
#include "glyphs.h"

enum { scrw=256, scrh=272 };
extern unsigned frame[scrw*scrh] __attribute__((visibility("hidden")));
static unsigned seed;
static int mode, len;
typedef struct { signed char x,y; } p_point;
static p_point z[1024], v, r;
static unsigned char M[32][32];
static const unsigned color[] = {0xcccccc, 0xaa2222, 0x44bb, 0x7788aa};

static unsigned piton_rand(void)
{
    seed = seed*0x15a4e35u+1;
    return seed>>16;
}

static void bar(int x, int y, int w, int h, unsigned c)
{
    for (int j=0; j<h; j++)
        for (int i=0; i<w; i++)
            frame[(y+j)*scrw+x+i]=c;
}

static void az_putc(unsigned char c, int x, int y)
{
    for (int j=0; j<14; j++)
        for (int i=0; i<8; i++)
            if (glyphs[c][j] & (1<<i))
                frame[(y+j)*scrw+x+i]=0xffffff;
}

#include "game.h"

void piton_init(unsigned time)
{
    seed=time<<8;
    mode=0;
    screen_draw();
}

/* Called once per tick with the last key press, or zero for a timeout.
 * The return value specifies the next wait in hundredths of a second. */
int piton_tick(int key)
{
    if (mode==3) mode=0;
    else if (mode==1 && piton_move()<0) mode=3;
    int before=mode;
    if (key) key_event(key);
    screen_draw();
    if (mode==3) return 170;
    if (!before && mode==1) return 37;
    return mode==1 ? 7 : -1;
}
