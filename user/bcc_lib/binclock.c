// Shared clock from programs/develop/libraries/{newlib_example,menuetlibc_example}/main.c.
// The MenuetLibC sample labels the client and polls after a delay. The newlib
// version uses the title bar and a timed event wait.
extern long native_call(long,long,long,long,long);
extern long key_event(void);
extern void present(int,int);
extern const unsigned char *glyphs(void);
extern unsigned frame[] __attribute__((visibility("hidden")));
#define OS(n,a,b,c,d) native_call(n,(long)(a),(long)(b),(long)(c),(long)(d))
enum { B_SZ=10, WIDTH=128, HEIGHT=30+(B_SZ+2)*4+16 };

static void bar(int x,int y,int w,int h,unsigned color) {
    for (int j=y;j<y+h;j++)
        for (int i=x;i<x+w;i++) frame[j*WIDTH+i]=color;
}

static void write_text(int x,int y,const char *s) {
    const unsigned char *font=glyphs();
    while (*s) {
        const unsigned char *g=font+9*(unsigned char)*s++;
        for (int j=0;j<9;j++)
            for (int i=0;i<6;i++)
                if (g[j]&(1<<i)) frame[(y+j)*WIDTH+x+i]=0xffffff;
        x+=6;
    }
}

static void draw_small_box(int x,int y,int is_on) {
    bar(x,y,B_SZ,B_SZ,is_on?0xff0000:0x103000);
}

static void draw_box_group(int x,int y,int num) {
    char buf[2]={(char)('0'+num),0};
    for (int i=0;i<4;i++) draw_small_box(x,y+(B_SZ+2)*i,num&(1<<(3-i)));
    bar(x,y+(B_SZ+2)*4,B_SZ,B_SZ,0x800000);
    write_text(x+2,y+(B_SZ+2)*4+3,buf);
}

static void draw_bcd_num(int x,int y,unsigned num) {
    draw_box_group(x,y,(num>>4)&15);
    draw_box_group(x+B_SZ+2,y,num&15);
}

static unsigned bcd(unsigned binary) {
    return (binary/10)*16+binary%10;
}

static void draw_hms(int x,int y) {
    // SYSTEM_TIME returns binary HH:MM:SS, replacing int 0x40's packed BCD.
    long t=OS(13,3,0,0,0);
    if (t<0) return;
    draw_bcd_num(x,y,bcd((t>>16)&255));
    x+=((B_SZ+2)<<1)+2;
    draw_bcd_num(x,y,bcd((t>>8)&255));
    x+=((B_SZ+2)<<1)+2;
    draw_bcd_num(x,y,bcd(t&255));
}

static void paint(void) {
    bar(0,0,WIDTH,HEIGHT,0x80);
#ifdef MENUETLIBC
    write_text(3,3,"BinClock");
#endif
    bar(20,26,(B_SZ+2)*6+4+2,4+(B_SZ+1)*4+2,0);
}

int example_main(void) {
    if (OS(13,31,WIDTH|(HEIGHT<<16),100|(100<<16),0)<0) return 1;
    OS(13,35,"BinClock",8,0);
    OS(13,72,1,0,0);
    paint();
    for (;;) {
        draw_hms(22,28);
        present(WIDTH,HEIGHT);
#ifdef MENUETLIBC
        OS(10,4,20,0,0);
        long event=OS(15,1|16|2048,0,0,0);
#else
        long event=OS(15,1|16|2048,20,0,0);
#endif
        if (event<0 || (event&16)) return 0;
        if (event&1) key_event();
        if (event&2048) paint();
    }
}
