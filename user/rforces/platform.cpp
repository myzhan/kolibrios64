// Native services for Rocket Forces 0.2 (Serial 2007, Leency 2018).
using Dword = unsigned;
using Byte = unsigned char;
constexpr double M_PI = 3.14159265358979323846;
constexpr int nbDecimal = 0;

extern "C" {
double sin(double), cos(double), sqrt(double), atan(double), acos(double);
int round_int(double);
void present(int,int);
const Byte *glyphs();
unsigned clock_ticks();
int key_event();
unsigned long sample_pointer();
long native_call(long,long,long,long,long);
extern unsigned frame[];
}
unsigned frame[WINDOW_WIDTH*WINDOW_HEIGHT];

static Dword RandomSeed;
static void rtlSrand(Dword seed) { RandomSeed = seed ? seed : 1; }
static Dword rtlRand() {
    // Same 32 feedback steps as kosSyst.cpp's bswap/xor/setpo loop.
    for(int i=0;i<32;i++)
        RandomSeed = (RandomSeed << 1) | __builtin_parity(RandomSeed & 0x80000776u);
    return RandomSeed;
}
static Dword kos_GetTime() { return clock_ticks(); }

static void clear_window() {
    for(auto &p: frame) p=BG_COLOR;
}

static void kos_PutPixel(int x,int y,int color) {
    if((unsigned)x<WINDOW_WIDTH && (unsigned)y<WINDOW_HEIGHT)
        frame[y*WINDOW_WIDTH+x]=color;
}
static void kos_DrawLine(int x,int y,int x2,int y2,int color) {
    int sx=(x<x2)?1:-1, sy=(y<y2)?1:-1;
    int dx=(x2-x)*sx, dy=(y-y2)*sy, error=dx+dy;
    for(;;) {
        kos_PutPixel(x,y,color);
        if(x==x2 && y==y2) break;
        int e=error*2;
        if(e>=dy) { error+=dy; x+=sx; }
        if(e<=dx) { error+=dx; y+=sy; }
    }
}

static void text(int x,int y,int scale,unsigned ink,int background,const char *s) {
    const Byte *font=glyphs();
    for(;*s;s++,x+=6*scale) {
        const Byte *glyph=font+9*(Byte)*s;
        for(int row=0;row<9*scale;row++) for(int col=0;col<6*scale;col++) {
            bool set=glyph[row/scale]&(1<<(col/scale));
            if(set || background>=0)
                kos_PutPixel(x+col,y+row,set?ink:background);
        }
    }
}
static void kos_WriteTextWithBg(int x,int y,int,unsigned ink,int bg,const char *s,int) {
    text(x,y,1,ink,bg,s);
}
static void kos_WriteTextToWindow(int x,int y,int style,unsigned ink,const char *s,int) {
    text(x,y,1+(style&7),ink,-1,s);
}
static void kos_DisplayNumberToWindowBg(unsigned value,int count,int x,int y,
                                        unsigned ink,int bg,int,bool) {
    char buf[5]={};
    while(count) {
        buf[--count]='0'+value%10;
        value/=10;
    }
    text(x,y,1,ink,bg,buf);
}

// BEGIN EVENT ADAPTER

void SetGameCursor() {
    // Reuse the exact software crosshair, uploaded once per round so a
    // pointer move can't erase a projectile, building or score glyph.
    clear_window();
    cCursor cursor;
    cursor.Draw(5,5,CUR_COLOR);
    unsigned image[11*11];
    for(int y=0;y<11;y++) for(int x=0;x<11;x++)
        image[11*y+x]=frame[WINDOW_WIDTH*y+x]==CUR_COLOR ? 0xff000000|CUR_COLOR : 0;
    native_call(13,87,(long)image,11|(11L<<16)|(5L<<32)|(5L<<48),0);
}
void RestoreSystemCursor() { native_call(13,87,0,0,0); }

static void pointer_event() {
    unsigned long p=sample_pointer();
    ms.x=p&65535;
    ms.y=(p>>16)&65535;
    if(ms.x>=WINDOW_WIDTH || ms.y>=WINDOW_HEIGHT) return;
    gun->DrawAngle(ms.x,ms.y,G_COLOR);
    if((p>>32)&256) OnLMBClick();
}

extern "C" void rforces_main() {
    OnStart();
    Menu();
    present(WINDOW_WIDTH,WINDOW_HEIGHT);
    unsigned deadline=clock_ticks()+FRAME_TIME;
    for(;;) {
        int left=deadline-clock_ticks();
        long event=native_call(15,game_over?1:3|(1<<26),game_over?-1:(left>0?left:0),0,0);
        if(event<0) return;
        if(event&1) {
            int scan=(key_event()>>8)&255;
            if(scan==1) return;
            if(scan==60) {
                OnStart();
                Menu();
                present(WINDOW_WIDTH,WINDOW_HEIGHT);
                deadline=clock_ticks()+FRAME_TIME;
            }
        }
        if(game_over) continue;
        if(event&(2|(1<<26))) pointer_event();
        unsigned now=clock_ticks();
        if((int)(now-deadline)<0) continue;
        DrawBombs();
        DrawRocketsAndCrosses();
        DrawExplodes();
        DrawStats();
        if(health<=0) GameOver();
        present(WINDOW_WIDTH,WINDOW_HEIGHT);
        deadline=now+FRAME_TIME;
    }
}
