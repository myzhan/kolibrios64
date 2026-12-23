// Native AMD64 adapter for Laser Tank. The game allocates only during startup.
extern "C" {
long native_call(long,long,long,long,long);
long load_bounded(const char *,void *,unsigned long);
int key_event(), click_event(), wait_event();
void present(int,int);
void *memcpy(void *,const void *,unsigned long);
double sin(double),cos(double);
int di(double);
void message(const char *);
}
#define NULL nullptr
#define min(a,b) ((a)<(b)?(a):(b))
int roundInt(double x) { return di(x*2+0.5)>>1; }
[[noreturn]] void kos_ExitApp() {
    native_call(0,0,0,0,0);
    __builtin_unreachable();
}

static Byte *heap, *scratch;
static unsigned long available;
extern "C" unsigned *frame;
unsigned *frame;
void *operator new(unsigned long size) {
    size = (size+15)&~15ul;
    if(size>available) kos_ExitApp();
    Byte *p=heap;
    heap+=size;
    available-=size;
    return p;
}
void *operator new[](unsigned long n) { return ::operator new(n); }
void operator delete(void *) noexcept {}
void operator delete[](void *) noexcept {}
constexpr unsigned capacity=640*1024;
static void init_heap() {
    available=3*1024*1024;
    long base=native_call(13,57,available,0,0);
    if(base<=0) kos_ExitApp();
    heap=(Byte*)base;
    scratch=new Byte[capacity];
    frame=new unsigned[384*384];
}
static unsigned read_asset(const char *name) {
    char path[64]="/KOLIBRIOS/GAMES/LASERTANK/";
    int i=0;
    while(path[i]) i++;
    while(*name) path[i++]=*name++;
    long n=load_bounded(path,scratch,capacity);
    if(n<=0) kos_ExitApp();
    return n;
}
struct Pack {
    unsigned size,pos;
    void open(const char *name) { size=read_asset(name); pos=0; }
    void LoadTex(Byte *dest,Byte depth,int width,int height) {
        unsigned n=depth*width*height;
        if(n>size-pos) kos_ExitApp();
        memcpy(dest,scratch+pos,n);
        pos+=n;
    }
};

static bool dirty;
static const char *overlay;
void kos_WriteTextToWindow(int,int,int,int,const char *s,int) { overlay=s; }
void kos_PutImage(RGB *pixels,int w,int h,int x,int y) {
    if(!pixels) return;
    for(int row=0;row<h;row++) for(int col=0;col<w;col++) {
        RGB p=*pixels++;
        if((unsigned)(y+row)<384 && (unsigned)(x+col)<384)
            frame[(y+row)*384+x+col]=p.b|(p.g<<8)|(p.r<<16);
    }
    dirty=true;
}
void flush() {
    if(dirty) present(384,384);
    if(overlay) message(overlay);
    dirty=false;
    overlay=nullptr;
}
void kos_Pause(int ticks) {
    flush();
    native_call(15,0,ticks,0,0);
}
void pause(int ticks) { kos_Pause(ticks); }
int read_key() {
    int event=key_event(),scan=(event>>8)&255;
    if(scan&128) return 0;
    switch(scan) {
    case 1:return 27;
    case 75:return 176;
    case 80:return 177;
    case 72:return 178;
    case 77:return 179;
    case 73:return 183;
    case 81:return 184;
    default:return event&255;
    }
}
