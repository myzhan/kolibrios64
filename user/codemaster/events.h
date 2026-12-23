extern long native_call(long,long,long,long,long),clock_ticks(void);
extern int key_event(void);
extern unsigned long pointer_state(void);
extern void present(int,int);

void run_game(const Byte *data) {
    assets=data;
    seed=(unsigned)clock_ticks()^(unsigned)native_call(13,3,0,0,0);
    init();
    long deadline=clock_ticks()+INTERVAL;
    int x=0,y=0,down=0,repaint=1;
    for(;;) {
        if(repaint) {
            draw();
            present(W,H);
            repaint=0;
        }
        long delay=INTERVAL ? deadline-clock_ticks() : -1;
        if(INTERVAL && delay<=0) {
            deadline=clock_ticks()+INTERVAL;
            repaint=input(0,0,x,y,0,down,1);
            continue;
        }
        // Mouse-up has no queued press. Poll while held to deliver the release.
        long ev=native_call(15,3,down?2:delay,0,0);
        if(ev<0) return;
        if(ev&1) {
            int key=key_event(),scan=key>>8;
            if(scan==1) return;
            if(!(scan&128)) repaint=input(key&255,scan,x,y,0,down,0);
        }
        if((ev&2) || down) {
            unsigned long state=pointer_state();
            x=(short)state;
            y=(short)(state>>16);
            down=(state>>32)&1;
            repaint|=input(0,0,x,y,(state>>40)&1,down,0);
        }
        if(repaint<0) return;
    }
}
