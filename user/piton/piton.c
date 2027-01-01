/* Native display and clock adapters for Piton 0.3.1. */
#include "glyphs.h"

enum { scrw=256, scrh=272 };
extern unsigned frame[scrw*scrh] __attribute__((visibility("hidden")));
static unsigned seed;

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

#ifdef PITON_NATIVE
extern unsigned kol_system_time_get(void);
extern void kol_set_title(const char *title, unsigned length);
extern void present_canvas(void);
extern long wait_events(unsigned mask, long ticks);
extern unsigned read_scan(void);
extern _Noreturn void kol_exit(void);

enum { KEY=1, CLOSE=16, REDRAW=2048 };
static unsigned key_code;
static int closing;

static void wnd_draw(void) { present_canvas(); }

// Key presses must not wake the movement timer early. A close request
// can still end a round during the opening delay or the loss screen.
static void kol_sleep(int ticks)
{
    closing = wait_events(CLOSE, ticks) != 0;
}

static unsigned kol_event_check(int idle)
{
    static const unsigned char keys[128] = {
        [1]=27, [0x39]=32, [0x48]=178, [0x4b]=176, [0x4d]=179, [0x50]=177
    };
    if (closing) return 3;
    for (;;) {
        long event = wait_events(KEY | REDRAW | CLOSE, idle ? -1 : 0);
        if (event < 0 || (event & CLOSE)) return 3;
        if (event & KEY) {
            unsigned scan = read_scan();
            if (scan & 0x80) continue;
            key_code = keys[scan & 0x7f];
            return 2;
        }
        return event & REDRAW ? 1 : 0;
    }
}

static unsigned kol_key_get(void) { return key_code << 8; }
static unsigned kol_btn_get(void) { return 1 << 8; }
#endif

#include "game.h"
