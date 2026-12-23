// SPDX-License-Identifier: GPL-2.0-only
// Native window and event loop for Max's Solitare V1.6.
extern long native_call(long,long,long,long,long),clock_ticks(void);
extern unsigned long pointer_state(void);
extern int key_event(void);
extern void present(int,int);
extern const unsigned char *glyphs(void);
static unsigned *pixels;
extern unsigned *get_frame(void);
static int show_dialog;
#include "rules.h"
#include "draw.h"

static void restart(void) {
    show_dialog=0;
    sol_new((unsigned)clock_ticks()^(unsigned)native_call(13,3,0,0,0));
}

void solitare_main(void) {
    pixels=get_frame();
    restart();
    int repaint=1;
    long last_tick=0;
    for(;;) {
        if(repaint) {
            draw();
            present(760,560);
            repaint=0;
        }
        long ev=native_call(15,3,sol_down || game_won ? 1 : -1,0,0);
        if(ev<0 || ((ev&1) && (key_event()>>8)==1)) return;
        if(game_won) {
            long now=clock_ticks();
            if(now!=last_tick) {
                last_tick=now;
                sol_cascade();
                show_dialog=sol_frame>=120;
                repaint=1;
            }
        }
        if(!(ev&2) && !sol_down) continue;
        unsigned long state=pointer_state();
        int x=(short)state,y=(short)(state>>16),buttons=state>>32;
        if(game_won) {
            if(show_dialog && (buttons&256) && y>=280 && y<310) {
                if(x>=360 && x<460) return;
                if(x>=240 && x<340) {
                    restart();
                    repaint=1;
                }
            }
            continue;
        }
        // The press can be queued after the physical button was released.
        if(buttons&256) repaint|=sol_mouse(x,y,1);
        repaint|=sol_mouse(x,y,buttons&1);
    }
}
