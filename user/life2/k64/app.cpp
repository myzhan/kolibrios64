// Black and white Life. The C++ model and interleaved bitmap layout
// come from life2.cpp and lifegen.h. K64 owns the heap, window and I/O.
#include "lifegen.h"

using Byte = unsigned char;
using TThreadData = int;

extern "C" {
extern long native_call(long, long, long, long, long);
extern unsigned long clock_ticks(void);
extern unsigned long pointer_sample(void);
extern int key_event(void), pick_pending(void);
extern long open_file_dialog(void);
extern const char *pick_result(void);
extern const Byte *glyphs(void);
extern const unsigned *toolbar_icons(void);
extern const Byte *about_data(unsigned long *);
extern void present(int, int);
extern void *memset(void *, int, unsigned long);

void evolve_blocks(const Byte *src, Byte *dst, long blocks, long period);
}

#define CALL(n,a,b,c,d) native_call(n,(long)(a),(long)(b),(long)(c),(long)(d))
enum {
    W=500, H=400, MAX_SIDE=1024, MAX_FILE=16*1024*1024,
    SYS_OPEN=4, SYS_READ=5, SYS_CLOSE=6, SYS_STAT=8, SYS_SYSTEM=13, SYS_WAIT_EVENT=15,
    SYSTEM_HEAP_RESIZE=57, EVENT_KEY=1, EVENT_POINTER=2, EVENT_AUX_POINTER=4
};
static unsigned *const frame = (unsigned *)0x100600000UL;
static Byte *heap, *next_board;
static int pan_x, pan_y;
static bool replace_number, exit_requested;
static unsigned rng;
static const char *notice;

static int min(int a, int b) { return a < b ? a : b; }
static int max(int a, int b) { return a > b ? a : b; }
static int abs(int a) { return a < 0 ? -a : a; }
static unsigned Clock() { return clock_ticks(); }
static void MemSet(void *p, int c, int n) { memset(p, c, n); }
static int board_bytes() { return 2 * GetDataSize(MAX_SIDE, MAX_SIDE); }
static unsigned random(unsigned limit)
{
    rng ^= rng << 13; rng ^= rng >> 17; rng ^= rng << 5;
    return rng % limit;
}
static void CloseWindow(TThreadData) { exit_requested = true; }
static void choose_pattern()
{
    if (open_file_dialog() < 0) notice = "Could not open Files";
}
static int import_pattern(const Byte *, unsigned long);
static int GetKey();

#include "life2.cpp"
#include "pattern.h"

// Coalesce all paint requests during a single event or simulation batch.
void Paint(int what, TThreadData) { generate.paint |= what; }
static int GetKey()
{
    int key;
    while ((key = key_event()) & 0xff00) {
        if (key & 0x8000) continue;
        notice = nullptr;
        Paint(PaintWAll, 0);
        return (key >> 8) == 1 ? 27 : key & 255;
    }
    return -1;
}
static int left() { return (W-xpar.p)/2 + pan_x; }
static int top() { return (H+GetMenuHeight()-ypar.p)/2 + pan_y; }

// Populate vertical edges first, then the horizontal ones including the
// four corners. Padding beyond the halo cannot reach any visible cell.
static void generation()
{
    const int w = xpar.p, h = ypar.p;
    const int stride = GetDataWidth(w), rows = GetDataHeight(h);
    bool wrap_x = menu.button[MenuIHCircle].check, wrap_y = menu.button[MenuIVCircle].check;
    for (int x = 1; x <= w; ++x) {
        SetDataBit(stride, rows, life_data, x, 0, wrap_y && GetDataBit(stride, rows, life_data, x, h));
        SetDataBit(stride, rows, life_data, x, h+1, wrap_y && GetDataBit(stride, rows, life_data, x, 1));
    }
    for (int y = 0; y <= h+1; ++y) {
        SetDataBit(stride, rows, life_data, 0, y, wrap_x && GetDataBit(stride, rows, life_data, w, y));
        SetDataBit(stride, rows, life_data, w+1, y, wrap_x && GetDataBit(stride, rows, life_data, 1, y));
    }
    evolve_blocks(life_data, next_board, GetDataNBlock(w), GetDataPeriod(h));
    Byte *old = life_data;
    life_data = next_board;
    next_board = old;
    if (menu.button[MenuIRandom].check) RandomDraw();
}

struct Bounds { int x,y; };
static void measure(int x,int y,void *ctx)
{
    auto *b = static_cast<Bounds *>(ctx);
    b->x = max(b->x, x < 0 ? -2*x : 2*x+1);
    b->y = max(b->y, y < 0 ? -2*y : 2*y+1);
}
static void put(int x,int y,void *ctx)
{
    (void)ctx;
    APosPixel(xpar.p,ypar.p,life_data,x+xpar.p/2,y+ypar.p/2).Set1Pixel();
}

static int import_pattern(const Byte *data,unsigned long bytes)
{
    struct Bounds b = {0,0};
    if (!life_pattern(data,bytes,measure,&b) || b.x > MAX_SIDE || b.y > MAX_SIDE) return 0;
    ResetGenerate();
    SetPoleSize(max(xpar.p,b.x+10),max(ypar.p,b.y+10));
    life_pattern(data,bytes,put,0);
    menu.button[MenuIRandom].check = false;
    return 1;
}

static void load_pattern_file(const char *path)
{
    long fd = CALL(SYS_OPEN,path,0,0,0);
    notice = "Could not open pattern";
    if (fd < 0) return;
    unsigned long info[8];
    long size = CALL(SYS_STAT,path,info,0,0) >= 0 ? (long)info[0] : -1;
    if (size > 0 && size < MAX_FILE &&
        CALL(SYS_SYSTEM,SYSTEM_HEAP_RESIZE,board_bytes()+size,0,0) >= 0) {
        long pos = 0;
        while (pos < size) {
            long got = CALL(SYS_READ,fd,heap+board_bytes()+pos,min(size-pos,32768),0);
            if (got <= 0) break;
            pos += got;
        }
        if (pos == size) {
            notice = "Invalid or oversized pattern";
            if (import_pattern(heap+board_bytes(),size)) notice = 0;
        }
        CALL(SYS_SYSTEM,SYSTEM_HEAP_RESIZE,board_bytes(),0,0);
    }
    CALL(SYS_CLOSE,fd,0,0,0);
}

static void draw_label(int x,int y,const char *text,unsigned ink)
{
    const Byte *font = glyphs();
    for (; *text; ++text,x+=6)
        for (int j=0;j<9;++j)
            for (int i=0;i<6;++i)
                if (font[(Byte)*text*9+j] & (1u<<i)) frame[(y+j)*W+x+i] = ink;
}

static void number(int x,int n,unsigned color)
{
    char str[5];
    int p = 4;
    str[p] = 0;
    do { str[--p] = '0'+n%10; n/=10; } while (n && p);
    draw_label(x,6,str+p,color);
}

static void render()
{
    int ox = left(), oy = top(), first = GetMenuHeight();
    int x0 = max(0,ox), x1 = min(W,ox+xpar.p);
    APosPixel cursor(xpar.p,ypar.p,life_data);
    for (int y = first; y < H; ++y) {
        unsigned *row = frame + y*W;
        if (y < oy || y >= oy+ypar.p || x0 >= x1) {
            for (int x = 0; x < W; ++x) row[x] = 0x008080;
            continue;
        }
        for (int x = 0; x < x0; ++x) row[x] = 0x008080;
        cursor.SetTo(x0-ox,y-oy);
        for (int x = x0; x < x1; ++x) {
            row[x] = cursor.GetPixel() ? 0xffffff : 0;
            cursor.AddX1();
        }
        for (int x = x1; x < W; ++x) row[x] = 0x008080;
    }
    if (first) {
        for (int y=0;y<first;++y) for (int x=0;x<W;++x) frame[y*W+x]=0xd0d0d0;
        for (int i=0; i<MenuParam::NButton; ++i) {
            const MenuButtonParam &b = menu.button[i];
            const auto *icon = reinterpret_cast<const unsigned *>(b.bitmap);
            for (int y=1;y<first-1;++y)
                for (int x=b.Left(); x<b.Right()-2; ++x)
                    frame[y*W+x] = y==1 || x==b.Left() ? 0xffffff : b.check ? 0x989898 : 0xe7e7e7;
            for (int y=0; y<14; ++y)
                for (int x=0; x<14 && x+2<b.size; ++x) {
                    unsigned rgb = icon[y*14+x];
                    if (rgb != 0xffffffff) frame[(y+3)*W+b.Left()+2+x] = rgb;
                }
        }
        int x = menu.button[MenuISize].Left()+19;
        for (int axis=0; axis<2; ++axis) {
            int n = menu.edit == MenuISize ? menu.edit_num[axis] : axis ? ypar.p : xpar.p;
            number(x, n, menu.edit == MenuISize && menu.edit_index == axis ? 0xffffff : 0);
            x += menu.button[MenuISize].size/2;
        }
        number(menu.button[MenuISpeed].Left()+19,
               menu.edit == MenuISpeed ? menu.edit_num[0] : generate.gps, 0);
    }
    if (notice) {
        for (int y=H-13; y<H; ++y) for (int x=0;x<W;++x) frame[y*W+x]=0xd0d0d0;
        draw_label(4,H-11,notice,0);
    }
    present(W,H);
    generate.paint = PaintWNull;
}

static void pointer()
{
    unsigned long sample = pointer_sample();
    unsigned pos = sample, flags = sample >> 32;
    if (pos == ~0u) {
        mpar.hit_type = MouseParam::HitNull;
        SetMenuPressed(-1,0);
        return;
    }
    int x = pos & 65535, y = pos >> 16;
    if (menu.pressed >= 0) {
        MenuMouseClick(x,y,-1,0);
        if (!(flags & 3)) {
            MenuMouseClick(x,y,0,0);
            SetMenuPressed(-1,0);
        }
        return;
    }
    if (flags & 0x300) {
        notice = nullptr;
        mpar.button = flags & 0x200 ? 2 : 1;
        if (y < GetMenuHeight() || menu.edit >= 0) {
            MenuMouseClick(x,y,mpar.button,0);
            return;
        }
        PoleMouseClick(mpar.button,0);
        mpar.hit_x = mpar.last_x = x;
        mpar.hit_y = mpar.last_y = y;
        if (mpar.hit_type == MouseParam::HitLine || mpar.hit_type == MouseParam::HitCircle)
            DrawLine(x-left(),y-top(),x-left(),y-top(),mpar.button==1);
        return;
    }
    if (!mpar.hit_type) return;
    if (!(flags & mpar.button)) {
        if (mpar.hit_type == MouseParam::HitCircle)
            FillCircle(mpar.hit_x-left(),mpar.hit_y-top(),GetRadius(mpar.hit_x,mpar.hit_y,x,y),false);
        mpar.hit_type = MouseParam::HitNull;
        Paint(PaintWPole,0);
        return;
    }
    if (mpar.last_x == x && mpar.last_y == y) return;
    if (mpar.hit_type == MouseParam::HitScroll) {
        pan_x = max(-xpar.p,min(xpar.p,pan_x+x-mpar.last_x));
        pan_y = max(-ypar.p,min(ypar.p,pan_y+y-mpar.last_y));
    } else if (mpar.hit_type == MouseParam::HitLine && y >= GetMenuHeight()) {
        LineInScreen(mpar.last_x-left(),mpar.last_y-top(),x-left(),y-top(),true);
    }
    mpar.last_x=x; mpar.last_y=y;
    Paint(PaintWPole,0);
}

extern "C" void life_main(const char *path)
{
    long memory = CALL(SYS_SYSTEM,SYSTEM_HEAP_RESIZE,board_bytes(),0,0);
    if (memory <= 0 || (memory & 15)) return;
    heap = reinterpret_cast<Byte *>(memory);
    xpar.win=W; ypar.win=H;
    SetPoleSize(W,H);
    InitMenuButton();
    rng = Clock() | 1;
    generate.gps = 50;
    if (*path) load_pattern_file(path);
    ResetGenerate();
    render();
    for (;;) {
        bool pending = pick_pending();
        bool poll = menu.button[MenuIGenerate].check || mpar.hit_type || menu.pressed >= 0 || pending;
        CALL(SYS_WAIT_EVENT,EVENT_KEY|EVENT_POINTER|EVENT_AUX_POINTER,poll ? 2 : -1,0,0);
        KolibriOnKeyPress(0);
        if (pending) {
            const char *picked = pick_result();
            if (picked) { load_pattern_file(picked); Paint(PaintWAll,0); }
        } else pointer();
        if (exit_requested) return;
        unsigned now = Clock();
        if (menu.button[MenuIGenerate].check && !mpar.hit_type && !pending) {
            if (!generate.stop) {
                unsigned elapsed = now - generate.time;
                // Bound catch-up after a long stall or dragging the window.
                if (elapsed > 10) generate.time = now - 10;
                MoveGenerateTime(now - generate.time);
            }
            while (generate.count) {
                generation();
                --generate.count;
                Paint(PaintWPole,0);
            }
            if (generate.stop) ResetGenerate();
        } else generate.time = now;
        if (generate.paint) render();
    }
}
