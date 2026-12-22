// lib/obj/console.h: attached clients share the kernel channel with TERM.
// Desktop launches own a CP866 text buffer and a scrolling viewport.
enum {
    CON_COLOR_BLUE=1, CON_COLOR_GREEN=2, CON_COLOR_RED=4, CON_COLOR_BRIGHT=8,
    CON_BGR_BLUE=16, CON_BGR_GREEN=32, CON_BGR_RED=64, CON_BGR_BRIGHT=128,
    CON_IGNORE_SPECIALS=256, CON_WINDOW_CLOSED=512
};
extern "C" qword cmm_box_event();
static const word con_unicode[]={CMM_CONSOLE_MAP};
static const dword con_palette[]={
    0,0x80,0x8000,0x8080,0x800000,0x800080,0x808000,0xc0c0c0,
    0x808080,0xff,0xff00,0xffff,0xff0000,0xff00ff,0xffff00,0xffffff
};
static struct {
    word *cells;
    int cols,rows,width,height,x,y,left,top,last,head,cursor,pending;
    dword flags,scalar;
    int remaining,lead;
    bool attached,dirty;
} con_state;
// libConsole is linked into the app, so there is no DLL handle to unload.
static void cmm_load_console(int) { con_state.attached=cmm_call(14,2,0,0,0)==1; }
static void con_send(const byte *p,unsigned n) {
    while (n) {
        long used=cmm_call(14,1,(addr)p,n,0);
        if (used<=0) { con_state.flags|=CON_WINDOW_CLOSED; return; }
        n-=(unsigned)used;
        p+=used;
    }
}
static dword con_get_flags() { return con_state.flags; }
static dword con_set_flags(dword flags) {
    dword old=con_state.flags;
    con_state.flags=(flags&~CON_WINDOW_CLOSED)|(old&CON_WINDOW_CLOSED);
    if (con_state.attached) {
        byte seq[]="\033[38;2;000;000;000;48;2;000;000;000m";
        for (int i=0;i<2;i++) {
            dword color=con_palette[(flags>>(4*i))&15];
            for (int j=0;j<3;j++) {
                byte *out=seq+7+17*i+4*j;
                unsigned v=(color>>(16-8*j))&255;
                out[0]='0'+v/100; out[1]='0'+v/10%10; out[2]='0'+v%10;
            }
        }
        con_send(seq,sizeof(seq)-1);
    }
    return old;
}
static void con_set_title(const char *s) {
    if (!con_state.attached && s) cmm_call(13,35,(addr)s,cmm_length(s),0);
}
static word *con_line(int y) {
    auto &c=con_state;
    return c.cells+((y+c.head)%c.rows)*c.cols;
}
static void con_clear_row(int y) {
    auto &c=con_state;
    word *row=con_line(y);
    for (int i=0;i<c.cols;i++) row[i]=(word)((c.flags<<8)|32);
}
static void con_cls() {
    auto &c=con_state;
    c.x=c.y=c.last=c.top=c.left=c.head=0;
    if (c.attached) { con_send((const byte *)"\f",1); return; }
    if (!c.cells) return;
    for (int y=0;y<c.rows;y++) con_clear_row(y);
    c.dirty=true;
}
static void con_init(int width,int height,int cols,int rows,const char *title) {
    auto &c=con_state;
    if (c.cells) cmm_release(c.cells);
    c={};
    c.pending=-1;
    c.flags=7;
    c.cursor=2;
    c.attached=cmm_call(14,2,0,0,0)==1;
    if (c.attached) return;
    c.width=width<=0 ? 80 : width>100 ? 100 : width;
    c.height=height<=0 ? 25 : height>37 ? 37 : height;
    c.cols=cols<1 ? 80 : cols>512 ? 512 : cols;
    c.rows=rows<1 ? 300 : rows>4096 ? 4096 : rows;
    if (c.cols<c.width) c.cols=c.width;
    if (c.rows<c.height) c.rows=c.height;
    c.cells=(word *)cmm_allocate(c.rows*c.cols*sizeof(word));
    DefineAndDrawWindow(200,50,c.width*8,c.height*16,WINDOW_NORMAL,0,title ? title : "Console",0);
    con_cls();
}
static int con_get_font_height() { return 16; }
static int con_get_cursor_height() { return con_state.cursor; }
static void con_set_cursor_height(int h) {
    con_state.cursor=h<0 ? 0 : h>16 ? 16 : h;
    con_state.dirty=true;
}
static void con_get_cursor_pos(addr x,addr y) {
    if (x) *(cmm_packed_dword *)x=con_state.x;
    if (y) *(cmm_packed_dword *)y=con_state.y;
}
static void con_follow() {
    auto &c=con_state;
    if (c.y>=c.rows) {
        c.head=(c.head+1)%c.rows;
        c.y=c.rows-1;
        con_clear_row(c.y);
    }
    if (c.y>c.last) c.last=c.y;
    if (c.y<c.top) c.top=c.y;
    if (c.y>=c.top+c.height) c.top=c.y+1-c.height;
    if (c.x<c.left) c.left=c.x;
    if (c.x>=c.left+c.width) c.left=c.x+1-c.width;
    c.dirty=true;
}
static void con_set_cursor_pos(int x,int y) {
    auto &c=con_state;
    if (!c.cells) return;
    if ((unsigned)x<(unsigned)c.cols) c.x=x;
    if ((unsigned)y<(unsigned)c.rows) c.y=y;
    con_follow();
}
static void con_paint() {
    auto &c=con_state;
    if (!c.cells || !c.dirty) return;
    for (int y=0;y<c.height;y++) {
        word *row=con_line(y+c.top)+c.left;
        for (int x=0;x<c.width;x++) {
            word cell=row[x];
            const byte *glyph=cmm_font8+(byte)cell*16;
            dword ink=con_palette[(cell>>8)&15], bg=con_palette[cell>>12];
            for (int j=0;j<16;j++) {
                dword *out=frame+(16*y+j)*frame_w+8*x;
                bool cursor=x+c.left==c.x && y+c.top==c.y && j>=16-c.cursor;
                for (int i=0;i<8;i++) out[i]=cursor || (glyph[j]&(1<<i)) ? ink : bg;
            }
        }
    }
    cmm_present();
    c.dirty=false;
}
static void con_write_string(const char *text,dword size) {
    auto &c=con_state;
    if (!text) return;
    if (c.attached) {
        byte out[256];
        unsigned used=0;
        for (dword i=0;i<size;i++) {
            byte ch=text[i];
            if (ch<128) out[used++]=ch;
            else {
                unsigned cp=con_unicode[ch-128];
                if (cp>=2048) out[used++]=224|(cp>>12);
                out[used++]=(cp>=2048 ? 128 : 192)|((cp>>6)&63);
                out[used++]=128|(cp&63);
            }
            if (used>sizeof(out)-3) { con_send(out,used); used=0; }
        }
        con_send(out,used);
        return;
    }
    if (!c.cells) return;
    for (dword i=0;i<size;i++) {
        byte ch=text[i];
        if (!(c.flags&CON_IGNORE_SPECIALS)) {
            if (ch==13) { c.x=0; con_follow(); continue; }
            if (ch==10) { c.x=0; ++c.y; con_follow(); continue; }
            if (ch==8) {
                if (c.x) c.x--;
                else if (c.y) { c.x=c.cols-1; c.y--; }
                con_line(c.y)[c.x]=(word)((c.flags<<8)|32);
                con_follow();
                continue;
            }
            if (ch==9) {
                int n=8-(c.x&7);
                while (n--) con_write_string(" ",1);
                continue;
            }
        }
        con_line(c.y)[c.x]=(word)((c.flags<<8)|ch);
        if (++c.x==c.cols) { c.x=0; ++c.y; }
        con_follow();
    }
}
static void con_write_string(addr text,dword n) { con_write_string((const char *)text,n); }
static void con_write_asciiz(const char *s) { if (s) con_write_string(s,cmm_length(s)); }
static void con_write_asciiz(addr p) { con_write_asciiz((const char *)p); }
static int con_read(bool block) {
    auto &c=con_state;
    if (c.pending>=0) return c.pending;
    if (c.flags&CON_WINDOW_CLOSED) return -1;
    if (c.attached) {
        // TERM delivers UTF-8. Keep an incomplete scalar over nonblocking polls.
        for (;;) {
            byte ch;
            long n=cmm_call(14,0,(addr)&ch,1,!block);
            if (n==-12) return -1;
            if (n!=1) { c.flags|=CON_WINDOW_CLOSED; return -1; }
            if (c.remaining && (ch&192)==128) {
                c.scalar=(c.scalar<<6)|(ch&63);
                if (--c.remaining) continue;
                if ((c.lead==3 && c.scalar<2048) || c.lead==4) return c.pending='?';
                for (int i=0;i<128;i++) if (con_unicode[i]==c.scalar) return c.pending=128+i;
                return c.pending='?';
            }
            c.remaining=0;
            if (ch<128) return c.pending=ch==10 ? 13 : ch;
            if (ch<194 || ch>244) return c.pending='?';
            c.lead=ch<224 ? 2 : ch<240 ? 3 : 4;
            c.remaining=c.lead-1;
            c.scalar=ch&(63>>c.remaining);
        }
    }
    for (;;) {
        con_paint();
        long events=cmm_call(15,1|8|16|2048,block ? -1 : 0,0,0);
        if (events<0 || (events&16)) { c.flags|=CON_WINDOW_CLOSED; return -1; }
        if (!events) return -1;
        if (events&2048) c.dirty=true;
        if (events&8) {
            c.top+=3*(int)cmm_call(13,50,0,0,0);
            if (c.top>c.last-c.height+1) c.top=c.last-c.height+1;
            if (c.top<0) c.top=0;
            c.dirty=true;
        }
        if (events&1) {
            qword key=cmm_box_event();
            int scan=(byte)(key>>32),ch=(byte)key;
            if (!scan || scan>=128) continue;
            if (scan==1) ch=27;
            if (scan==28) ch=13;
            if (scan==14) ch=8;
            return c.pending=(scan<<8)|ch;
        }
    }
}
static int con_kbhit() { return con_read(false)>=0; }
static int con_getch2() {
    int key=con_read(true);
    con_state.pending=-1;
    return key<0 ? 0 : key;
}
static int con_getch() {
    int key=con_getch2();
    if (key && !(key&255)) con_state.pending=key>>8;
    return key&255;
}
static addr con_gets(addr dst,dword capacity) {
    if (!dst || capacity<2) return 0;
    char *buf=(char *)dst;
    dword used=0;
    buf[0]=0;
    for (;;) {
        int key=con_getch2();
        if (!key) return 0;
        char ch=(char)key;
        if (ch==13) {
            if (used+1<capacity) buf[used++]=10;
            buf[used]=0;
            con_write_asciiz("\r\n");
            return dst;
        }
        if (ch==8 || ch==27) {
            while (used) {
                buf[--used]=0;
                con_write_asciiz("\b");
                if (ch==8) break;
            }
        } else if (((byte)ch>=32 || ch==9) && used+1<capacity) {
            buf[used++]=ch;
            buf[used]=0;
            con_write_string(&ch,1);
        }
    }
}
static void con_exit(int close) {
    auto &c=con_state;
    if (c.attached) { con_send((const byte *)"\033[0m",4); return; }
    if (!close && c.cells) {
        con_set_cursor_height(0);
        while (!(c.flags&CON_WINDOW_CLOSED)) {
            int ch=con_getch2()&255;
            if (ch==27 || ch==13) break;
        }
    }
    cmm_release(c.cells);
    c.cells=nullptr;
}

// Pass full-width addresses through the formatter. A numeric operand
// must not become a pointer simply because the format asks for %s.
struct CmmConArg {
    addr value;
    bool string;
    CmmConArg(const char *s):value((addr)s),string(true) {}
    CmmConArg(addr p):value(p),string(true) {}
    template<class T> CmmConArg(T v):value((addr)v),string(false) {}
};
template<class... Args> static void con_printf(const char *fmt,Args... args) {
    if (!fmt) return;
    CmmConArg values[]={CmmConArg(args)...,CmmConArg(0)};
    unsigned index=0;
    while (*fmt) {
        const char *start=fmt;
        while (*fmt && *fmt!='%') fmt++;
        if (fmt!=start) con_write_string(start,(dword)(fmt-start));
        if (!*fmt) break;
        fmt++;
        if (*fmt=='%') { con_write_asciiz("%"); ++fmt; continue; }
        if (index==sizeof...(Args)) { con_write_asciiz(fmt-1); break; }
        CmmConArg arg=values[index++];
        char pad=*fmt=='0' ? '0' : ' ';
        unsigned width=0;
        while (*fmt>='0' && *fmt<='9') {
            if (width<256) width=width*10+(*fmt-'0');
            fmt++;
        }
        if (width>256) width=256;
        if (!*fmt) break;
        char spec=*fmt++;
        char buf[34];
        char *end=buf+sizeof(buf), *p=end;
        const char *out;
        unsigned n;
        bool negative=false;
        if (spec=='s') {
            out=arg.string && arg.value ? (const char *)arg.value : "(null)";
            n=cmm_length(out);
            pad=' ';
        } else {
            if (spec=='c') *--p=(char)arg.value;
            else if (spec=='d' || spec=='i' || spec=='u' || spec=='x' || spec=='X') {
                unsigned base=spec=='x'||spec=='X' ? 16 : 10;
                unsigned v=(unsigned)arg.value;
                negative=(spec=='d'||spec=='i') && (int)v<0;
                if (negative) v=0-v;
                do {
                    unsigned digit=v%base;
                    *--p=digit<10 ? '0'+digit : (spec=='X'?'A':'a')+digit-10;
                    v/=base;
                } while (v);
            } else { *--p=spec; *--p='%'; }
            n=(unsigned)(end-p);
            out=p;
        }
        if (negative && pad=='0') con_write_asciiz("-");
        while (width>n+negative) { con_write_string(&pad,1); --width; }
        if (negative && pad!='0') con_write_asciiz("-");
        con_write_string(out,n);
    }
}
template<class... Args> static void con_printf(addr fmt,Args... args) {
    con_printf((const char *)fmt,args...);
}
