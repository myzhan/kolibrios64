// Native TKlbrGraphDraw backend for programs/games/checkers/gr-draw.h.
#ifndef printf
#define printf(...) ((void)0)
#endif

enum {
    XK_Left=256, XK_Right, XK_Up, XK_Down, XK_Delete, XK_F8, XK_F2,
    XK_Return=13, XK_space=' ', XK_Escape=27,
    XK_less='<', XK_comma=',', XK_period='.', XK_greater='>',
    XK_minus='-', XK_equal='=', XK_underscore='_', XK_plus='+',
    XK_l='l', XK_L='L', XK_s='s', XK_S='S', XK_slash='/', XK_question='?',
    XK_n='n', XK_N='N', XK_t='t', XK_T='T', XK_r='r', XK_R='R',
    XK_b='b', XK_B='B', XK_f='f', XK_F='F'
};

class TKlbrGraphDraw : public TBaseGraphDraw<TKlbrGraphDraw> {
    using Base=TBaseGraphDraw<TKlbrGraphDraw>;
    unsigned color=0;
    int width=450, height=528, quit=0;
    bool dirty=false;

    static int Translate(int key) {
        if(key&0x8000) return 0;
        switch((key>>8)&127) {
        case 0x4b: return XK_Left;
        case 0x4d: return XK_Right;
        case 0x48: return XK_Up;
        case 0x50: return XK_Down;
        case 0x53: return XK_Delete;
        case 0x42: return XK_F8;
        case 0x3c: return XK_F2;
        case 0x1c: return XK_Return;
        case 0x01: return XK_Escape;
        default: return key&255;
        }
    }
    void Point(int x,int y,unsigned c) {
        if((unsigned)x<(unsigned)width && (unsigned)y<(unsigned)height)
            pixels[y*width+x]=c;
    }
    void Mouse(event::evtype kind,int x,int y) {
        event ev{};
        ev.button.type=kind;
        ev.button.drw=this;
        ev.button.n=1;
        ev.button.x=x;
        ev.button.y=y;
        evfunc(ev);
    }
public:
    TKlbrGraphDraw(const char *s=0):Base(s) {}
    int GetStatus() {return 1;}
    int OpenDraw() {return 1;}
    int IsDraw() {return 1;}
    void GetSize(int &w,int &h) {w=width; h=height;}
    // The generic backend stores red in the low byte. KolibriOS uses BGRX.
    unsigned long CreateColor(unsigned short r,unsigned short g,unsigned short b) {
        return ((r>>8)<<16)|((g>>8)<<8)|(b>>8);
    }
    int SetColor(unsigned long c) {color=(unsigned)c; return 1;}
    int GetTextH(const char *) {return 10;}
    int GetTextW(const char *s) {return 6*strlen(s);}
    void Quit(int q=1) {quit=q;}
    void CloseDraw() {
        if(dirty) {
            present(width,height);
            dirty=false;
        }
    }
    int DrawClear() {
        for(int i=0;i<width*height;i++) pixels[i]=0xffffff;
        dirty=true;
        return 1;
    }
    int DrawLine(int x0,int y0,int x1,int y1) {
        int sx=x0<x1 ? 1 : -1, sy=y0<y1 ? 1 : -1;
        int dx=(x1-x0)*sx, dy=(y0-y1)*sy;
        int err=dx+dy;
        for(;;) {
            Point(x0,y0,color);
            if(x0==x1 && y0==y1) break;
            int twice=2*err;
            if(twice>=dy) {err+=dy; x0+=sx;}
            if(twice<=dx) {err+=dx; y0+=sy;}
        }
        dirty=true;
        return 1;
    }
    int DrawText(int x,int y,const char *s) {
        const unsigned char *font=glyphs();
        for(;*s && x<width;s++,x+=6) {
            const unsigned char *tile=font+9*(unsigned char)*s;
            for(int j=0;j<9;j++) for(int i=0;i<6;i++)
                Point(x+i,y+j,tile[j]&(1<<i) ? color : 0xffffff);
        }
        dirty=true;
        return 1;
    }
    int Run(int evmask=0,int w=INT_MIN,int h=INT_MIN) {
        if(w!=INT_MIN) width=w;
        if(h!=INT_MIN) height=h;
        if(width<=0 || width>912 || height<=0 || height>668) return -1;
        if(native_call(13,31,width|(height<<16),112|(76<<16),0)<0) return -1;
        long address=native_call(13,57,width*height*4,0,0);
        if(address<0) return -1;
        pixels=(unsigned *)address;
        DrawClear();
        event first{};
        first.any.type=event::draw;
        first.any.drw=this;
        evfunc(first);
        CloseDraw();

        int oldX=0,oldY=0;
        bool held=false;
        while(!quit) {
            // Only presses are queued. Poll for drag and release while held.
            long ready=native_call(15,3,held?2:-1,0,0);
            if(ready<0) return -1;
            if(ready&1) {
                int k=Translate(key_event());
                if(k) {
                    event ev{};
                    ev.key.type=event::key_down;
                    ev.key.drw=this;
                    ev.key.k=k;
                    evfunc(ev);
                }
            }
            if(!quit && ((ready&2) || held)) {
                unsigned long state=pointer_state();
                int x=(short)state,y=(short)(state>>16);
                bool down=(state>>32)&1;
                if(state&(1ul<<40)) {
                    if(held) Mouse(event::button_up,oldX,oldY);
                    if(!quit) Mouse(event::button_down,x,y);
                    held=true;
                } else if(held && down && (evmask&mouse_drag_mask) && (oldX!=x || oldY!=y)) {
                    Mouse(event::mouse_move,x,y);
                }
                if(!quit && held && !down) {
                    Mouse(event::button_up,x,y);
                    held=false;
                }
                oldX=x; oldY=y;
            }
        }
        return quit;
    }
};
