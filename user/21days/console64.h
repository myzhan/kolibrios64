// Native replacement for the console.obj calls in Maxim Grishin's 21 days.
// The UI positions text with 1-based coordinates and reserves the last row.
namespace days_console {
constexpr int cols=100, rows=30, width=cols*8, height=rows*16;
static int row,col,pending;
static bool dirty;
static long poll_ticks;
static Byte cells[rows][cols];

static void put(Byte ch) {
    if(ch=='\r') { col=0; return; }
    if(ch=='\n') { col=0; ++row; return; }
    if(ch=='\t') {
        int spaces=8-col%8;
        while(spaces--) put(' ');
        return;
    }
    // Defer wrapping: the right border at column 100 is followed by LF.
    if(col==cols) { col=0; ++row; }
    if(row>=rows) {
        memmove(cells[0],cells[1],(rows-1)*cols);
        memset(cells[rows-1],' ',cols);
        row=rows-1;
    }
    cells[row][col++]=ch;
    dirty=true;
}

static void flush() {
    if(!dirty) return;
    const Byte *font=glyphs();
    for(int y=0;y<rows;y++) for(int x=0;x<cols;x++) {
        const Byte *glyph=font+cells[y][x]*16;
        unsigned *p=pixels+y*16*width+x*8;
        for(int j=0;j<16;j++,p+=width)
            for(int i=0;i<8;i++)
                p[i]=glyph[j]&(128>>i) ? 0xc0c0c0 : 0;
    }
    present(width,height);
    dirty=false;
}

static void read_key(long timeout) {
    flush();
    while(!pending) {
        long ev=native_call(15,1,timeout,0,0);
        if(ev<0) { native_call(0,1,0,0,0); __builtin_unreachable(); }
        if(!ev) return;
        int key=key_event();
        if(!(key&0x8000)) {
            int scan=(key>>8)&127;
            pending=scan==1 ? ESCAPE_KEY : scan==28 ? ENTER_KEY : key&255;
        }
        if(timeout>=0) timeout=0;
    }
}
}

static void cls() {
    using namespace days_console;
    row=col=0;
    memset(cells,' ',sizeof cells);
    dirty=true;
}

static void initConsole() {
    long base=native_call(13,57,days_console::width*days_console::height*4,0,0);
    if(base<0) { native_call(0,1,0,0,0); __builtin_unreachable(); }
    pixels=(unsigned *)base;
    cls();
}
static void hideCursor() {}
static void showCursor() {}

static void getWinWH(int &w,int &h) {
    w=days_console::cols;
    h=days_console::rows-1;
}
static void consoleGoto(int line,int column) {
    using namespace days_console;
    row=line<1 ? 0 : line>rows ? rows-1 : line-1;
    col=column<1 ? 0 : column>cols ? cols-1 : column-1;
}

// Only %s and %c are used by interface.cpp. Strings are already CP866.
static void printf2(const char *fmt,...) {
    __builtin_va_list args;
    __builtin_va_start(args,fmt);
    for(;*fmt;++fmt) {
        if(*fmt=='%' && fmt[1]=='s') {
            ++fmt;
            const char *s=__builtin_va_arg(args,const char *);
            while(*s) days_console::put(*s++);
        } else if(*fmt=='%' && fmt[1]=='c') {
            ++fmt;
            days_console::put(__builtin_va_arg(args,int));
        } else days_console::put(*fmt);
    }
    __builtin_va_end(args);
}

static int kbhit() {
    using namespace days_console;
    // Modal prompts call kbhit in a loop. Sleep a tick when idle and count
    // it towards the game's normal 10-tick frame delay.
    long start=clock_ticks();
    read_key(1);
    poll_ticks=clock_ticks()-start;
    return pending!=0;
}
static int getch() {
    using namespace days_console;
    read_key(-1);
    int key=pending;
    pending=0;
    poll_ticks=0;
    return key;
}
static void delay100(int ticks) {
    using namespace days_console;
    flush();
    if(ticks>poll_ticks) native_call(15,0,ticks-poll_ticks,0,0);
    poll_ticks=0;
}
