// Values from user/common/events.inc.
enum { Key=1, Pointer=2, AuxPointer=4, Close=16, Redraw=2048,
       Resize=4096, FocusLost=1<<25, PointerMove=1<<26 };
static void DrawWindow() {
    count=0;
    DrawRect(0,0,screen->w,screen->h,start.WinData.WindowColor);
    KolibriOnPaint();
    blit(screen->pixels,screen->w,screen->h);
}

// Included after the original callback definitions.
extern "C" int bcc_main() {
    if (!KolibriOnStart(start,nullptr)) return 1;
    SetWindowCaption(start.WinData.Title);
    unsigned initial=start.Width|(unsigned)start.Height<<16;
    if (OS(13,31,initial,start.Left|(unsigned)start.Top<<16,0)<0) return 1;
    screen=surface(start.Width,start.Height);
    if (!screen) return 1;
    OS(13,72,1,0,0);
    if (start.WinData.WindowType==0x33) OS(13,99,7,0,240|(145<<16));
    for (;;) {
        DrawWindow();
        long ev=OS(15,Key|Pointer|AuxPointer|Close|Redraw|Resize|FocusLost|
                   ((mb&1)?PointerMove:0),-1,0,0);
        if (ev<0 || ev&Close) break;
        if (ev&FocusLost) mb=0;
        if (ev&Resize) {
            long size=OS(13,99,8,0,0);
            if (size>0) {
                Surface *next=surface(size&65535,size>>16);
                if (!next) break;
                if (OS(13,99,8,0,size)==size) {
                    Free(screen);
                    screen=next;
                } else Free(next);
            }
        }
        if (ev&Key) {
            Size k=keyboard_event();
            key=k&65535; scan=(k>>16)&255; mods=k>>32;
            if (scan==1) break;
#ifdef HAS_KEY
            if (!(scan&128)) KolibriOnKeyPress(nullptr);
#endif
        }
        if (ev&(Pointer|AuxPointer|PointerMove)) {
            Size p=pointer_event();
            mx=(short)p; my=(short)(p>>16); mb=p>>32;
#ifdef HAS_MOUSE
            KolibriOnMouse(nullptr);
#endif
#ifdef HAS_BUTTON
            if (mb&256) for (unsigned i=0;i<count;i++) {
                const Button &b=buttons[i];
                if ((unsigned)(mx-b.x)<(unsigned)b.w && (unsigned)(my-b.y)<(unsigned)b.h) {
                    KolibriOnButton(b.id,nullptr);
                    break;
                }
            }
#endif
        }
    }
#ifdef HAS_CLOSE
    KolibriOnClose(nullptr);
#endif
    Free(screen);
    return 0;
}
