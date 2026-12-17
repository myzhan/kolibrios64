/* Native port of Black and white Life. */
#include "pattern.h"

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

#define CALL(n,a,b,c,d) native_call(n,(long)(a),(long)(b),(long)(c),(long)(d))
enum {
    W=500, H=400, BAR=20, MAX_SIDE=1024, PITCH=MAX_SIDE+2,
    CELLS=PITCH*PITCH, BOARD_BYTES=2*CELLS, MAX_FILE=16*1024*1024,
    SYS_OPEN=4, SYS_READ=5, SYS_CLOSE=6, SYS_STAT=8, SYS_SYSTEM=13, SYS_WAIT_EVENT=15,
    SYSTEM_HEAP_RESIZE=57, EVENT_KEY=1, EVENT_POINTER=2, EVENT_AUX_POINTER=4
};
enum {
    HIDE, CLEAR, OPEN, ABOUT, EXIT, RUN, RANDOM, WRAP_Y, WRAP_X, LINE, PAN, FIT, WIDTH, HEIGHT, SPEED
};
static unsigned *const frame = (unsigned *)0x100600000UL;
static Byte *active, *next, *heap;
static int width, height, pan_x, pan_y, bar, running, noise, wrap_x, wrap_y;
static int tool, drag, last_x, last_y, anchor_x, anchor_y;
static int speed, edit, value, digits, exit_requested;
static unsigned rng;
static unsigned long last_tick, credit;
static const char *notice;

static int min(int a,int b) { return a < b ? a : b; }
static int max(int a,int b) { return a > b ? a : b; }
static int absval(int a) { return a < 0 ? -a : a; }
static int view_top(void) { return bar ? BAR : 0; }
static int left(void) { return (W-width)/2+pan_x; }
static int top(void) { return (H+view_top()-height)/2+pan_y; }
static int bounded(unsigned n,unsigned limit) { return n < limit; }

static void reset(int w, int h)
{
    width = w; height = h;
    pan_x = pan_y = drag = 0;
    memset(active, 0, CELLS);
}

static void cell(int x, int y, int on)
{
    if (bounded(x,width) && bounded(y,height)) active[(y+1)*PITCH+x+1] = on;
}

static void line(int x, int y, int x1, int y1, int on)
{
    int dx = absval(x1-x), dy = -absval(y1-y), err = dx+dy;
    int sx = x < x1 ? 1 : -1, sy = y < y1 ? 1 : -1;
    for (;;) {
        cell(x,y,on);
        if (x == x1 && y == y1) return;
        int e = 2*err;
        if (e >= dy) { err += dy; x += sx; }
        if (e <= dx) { err += dx; y += sy; }
    }
}

static void disk(int x, int y, int radius)
{
    for (int j = max(0,y-radius); j <= min(height-1,y+radius); ++j)
        for (int i = max(0,x-radius); i <= min(width-1,x+radius); ++i) {
            int dx = i-x, dy = j-y;
            if (dx*dx+dy*dy <= radius*radius) cell(i,j,0);
        }
}

static unsigned random_word(void)
{
    rng ^= rng << 13; rng ^= rng >> 17; rng ^= rng << 5;
    return rng;
}

static void generation(void)
{
    for (int x = 1; x <= width; ++x) {
        active[x] = wrap_y ? active[height*PITCH+x] : 0;
        active[(height+1)*PITCH+x] = wrap_y ? active[PITCH+x] : 0;
    }
    for (int y = 0; y <= height+1; ++y) {
        Byte *r = active + y*PITCH;
        r[0] = wrap_x ? r[width] : 0;
        r[width+1] = wrap_x ? r[1] : 0;
    }
    for (int y = 1; y <= height; ++y) {
        const Byte *r = active + y*PITCH;
        Byte *dst = next + y*PITCH;
        for (int x = 1; x <= width; ++x) {
            unsigned n = r[x-1]+r[x+1]+r[x-PITCH-1]+r[x-PITCH]+r[x-PITCH+1]
                         +r[x+PITCH-1]+r[x+PITCH]+r[x+PITCH+1];
            dst[x] = n == 3 || (n == 2 && r[x]);
        }
    }
    Byte *old = active; active = next; next = old;
    if (noise && random_word()%300 == 0) {
        int d = random_word() % max(1,3*min(width,height)/4);
        int x = random_word()%(width-d), y = random_word()%(height-d);
        if (random_word()%10 < 3) disk(x+d/2,y+d/2,d/2);
        else line(x,y,x+d,y+(random_word() & 1 ? d : 0),1);
    }
}

struct Bounds { int x,y; };
static void measure(int x,int y,void *ctx)
{
    struct Bounds *b = ctx;
    b->x = max(b->x, x < 0 ? -2*x : 2*x+1);
    b->y = max(b->y, y < 0 ? -2*y : 2*y+1);
}
static void put(int x,int y,void *ctx)
{
    (void)ctx;
    cell(x+width/2,y+height/2,1);
}

static int import_pattern(const Byte *data,unsigned long bytes)
{
    struct Bounds b = {0,0};
    if (!life_pattern(data,bytes,measure,&b) || b.x > MAX_SIDE || b.y > MAX_SIDE) return 0;
    reset(max(width,min(MAX_SIDE,b.x+10)),max(height,min(MAX_SIDE,b.y+10)));
    life_pattern(data,bytes,put,0);
    noise = 0;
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
        CALL(SYS_SYSTEM,SYSTEM_HEAP_RESIZE,BOARD_BYTES+size,0,0) >= 0) {
        long pos = 0;
        while (pos < size) {
            long got = CALL(SYS_READ,fd,heap+BOARD_BYTES+pos,min(size-pos,32768),0);
            if (got <= 0) break;
            pos += got;
        }
        if (pos == size) {
            notice = "Invalid or oversized pattern";
            if (import_pattern(heap+BOARD_BYTES,size)) notice = 0;
        }
        CALL(SYS_SYSTEM,SYSTEM_HEAP_RESIZE,BOARD_BYTES,0,0);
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

static const short edges[] = {1,10,28,46,64,87,105,123,141,164,182,205,228,277,331,395};

static void paint(void)
{
    int ox = left(), oy = top(), first = view_top();
    for (int y=first; y<H; ++y)
        for (int x=0; x<W; ++x) {
            int bx = x-ox, by = y-oy;
            frame[y*W+x] = bounded(bx,width) && bounded(by,height)
                ? (active[(by+1)*PITCH+bx+1] ? 0xffffff : 0) : 0x008080;
        }
    if (bar) {
        const unsigned *icons = toolbar_icons();
        for (int y=0;y<BAR;++y) for (int x=0;x<W;++x) frame[y*W+x]=0xd0d0d0;
        for (int b=HIDE; b<=SPEED; ++b) {
            unsigned base = (b == RUN && running) || (b == RANDOM && noise) ||
                (b == WRAP_X && wrap_x) || (b == WRAP_Y && wrap_y) || b == tool || edit == b
                ? 0x989898 : 0xe7e7e7;
            for (int y=1;y<BAR-1;++y)
                for (int x=edges[b]; x<edges[b+1]-2; ++x)
                    frame[y*W+x] = y == 1 || x == edges[b] ? 0xffffff : base;
            int icon = b == HEIGHT ? WIDTH : b > HEIGHT ? b-1 : b;
            for (int y=0; y<14; ++y)
                for (int x=0; x<14 && x+2<edges[b+1]-edges[b]; ++x) {
                    unsigned rgb = icons[icon*196+y*14+x];
                    if (rgb != 0xffffffff) frame[(y+3)*W+edges[b]+2+x] = rgb;
                }
        }
        number(edges[WIDTH]+19,edit == WIDTH ? value : width,0);
        number(edges[HEIGHT]+19,edit == HEIGHT ? value : height,0);
        number(edges[SPEED]+19,edit == SPEED ? value : speed,0);
    }
    if (notice) {
        for (int y=H-13; y<H; ++y) for (int x=0;x<W;++x) frame[y*W+x]=0xd0d0d0;
        draw_label(4,H-11,notice,0);
    }
    present(W,H);
}

static void command(int cmd)
{
    notice = 0; drag = 0;
    switch (cmd) {
    case HIDE: bar = !bar; break;
    case CLEAR: reset(width,height); break;
    case OPEN: if (open_file_dialog() < 0) notice = "Could not open Files"; break;
    case ABOUT: {
        unsigned long bytes;
        const Byte *data = about_data(&bytes);
        if (import_pattern(data,bytes)) running = 1;
        break;
    }
    case EXIT: exit_requested = 1; break;
    case RUN: running = !running; credit = 0; break;
    case RANDOM: noise = !noise; break;
    case WRAP_X: wrap_x = !wrap_x; break;
    case WRAP_Y: wrap_y = !wrap_y; break;
    case LINE: case PAN: tool = cmd; break;
    case FIT: reset(W,H-view_top()); break;
    case WIDTH: case HEIGHT: case SPEED:
        bar = 1; edit = cmd;
        value = cmd == WIDTH ? width : cmd == HEIGHT ? height : speed;
        digits = 0;
        break;
    }
}

static int keys(void)
{
    int changed = 0, key;
    while ((key=key_event()) & 0xff00) {
        if (key & 0x8000) continue;
        int ch = key & 255;
        if (ch >= 'A' && ch <= 'Z') ch += 'a'-'A';
        changed = 1;
        if (edit) {
            if (ch >= '0' && ch <= '9') {
                if (digits < 4) value = (digits++ ? value*10 : 0) + ch-'0';
            } else if (ch == 13) {
                if (edit == SPEED) speed = max(1,min(value,999));
                if (edit == WIDTH) reset(max(4,min(value,MAX_SIDE)),height);
                if (edit == HEIGHT) reset(width,max(4,min(value,MAX_SIDE)));
                edit = 0;
            } else if (ch == 8) { value /= 10; if (digits) --digits; }
            else if (ch == 27) edit = 0;
            continue;
        }
        if ((key >> 8) == 1) return command(EXIT), 1;
        switch (ch) {
        case 'm': command(HIDE); break;
        case 'c': command(CLEAR); break;
        case 'o': command(OPEN); break;
        case 'a': command(ABOUT); break;
        case 'q': command(EXIT); break;
        case 'g': command(RUN); break;
        case 'r': command(RANDOM); break;
        case 'h': command(WRAP_X); break;
        case 'v': command(WRAP_Y); break;
        case 'l': command(LINE); break;
        case 's': command(PAN); break;
        case 'w': command(FIT); break;
        case 'x': command(WIDTH); break;
        case 'y': command(HEIGHT); break;
        case 'f': command(SPEED); break;
        case ' ': case '\\': case '|':
            if (running) command(RUN);
            else for (int n=ch==' ' ? 1 : 15; n>0; --n) generation();
            break;
        default: break;
        }
    }
    return changed;
}

static int pointer(void)
{
    unsigned long sample = pointer_sample();
    unsigned pos = sample, flags = sample >> 32;
    if (pos == ~0u) { drag = 0; return 0; }
    int x = pos & 65535, y = pos >> 16;
    if (flags & 0x300) {
        if (bar && y < BAR) {
            for (int b=HIDE; b<=SPEED; ++b)
                if (x >= edges[b] && x < edges[b+1]-2) { command(b); return 1; }
            return 0;
        }
        if (!bar && tool == LINE) return command(HIDE), 1;
        notice = 0;
        drag = flags & 0x200 ? 2 : 1;
        anchor_x = last_x = x; anchor_y = last_y = y;
        if (tool == LINE) {
            noise = 0;
            cell(x-left(),y-top(),drag == 1);
        }
        return 1;
    }
    if (!drag) return 0;
    if (!(flags & drag)) {
        if (drag == 2 && tool == LINE)
            disk(anchor_x-left(),anchor_y-top(),max(absval(x-anchor_x),absval(y-anchor_y)));
        drag = 0;
        return 1;
    }
    if (last_x == x && last_y == y) return 0;
    if (tool == PAN) {
        pan_x = max(-width,min(width,pan_x+x-last_x));
        pan_y = max(-height,min(height,pan_y+y-last_y));
    } else if (drag == 1 && y >= view_top()) {
        line(last_x-left(),last_y-top(),x-left(),y-top(),1);
    }
    last_x=x; last_y=y;
    return 1;
}

void life_main(const char *path)
{
    long memory = CALL(SYS_SYSTEM,SYSTEM_HEAP_RESIZE,BOARD_BYTES,0,0);
    if (memory < 0) return;
    heap = active = (Byte *)memory; next = active+CELLS;
    reset(W,H);
    running = noise = 1; speed = 50; tool = LINE;
    rng = (unsigned)clock_ticks() | 1;
    if (*path) load_pattern_file(path);
    last_tick = clock_ticks();
    paint();
    while (!exit_requested) {
        int pending = pick_pending();
        CALL(SYS_WAIT_EVENT,EVENT_KEY|EVENT_POINTER|EVENT_AUX_POINTER,
             running || drag || pending ? 2 : -1,0,0);
        int changed = keys();
        if (pending) {
            const char *picked = pick_result();
            if (picked) { load_pattern_file(picked); changed = 1; }
        } else changed |= pointer();
        unsigned long now = clock_ticks();
        if (running && !drag && !pending) {
            unsigned long elapsed = now-last_tick;
            credit += (elapsed < 10 ? elapsed : 10)*speed;
            while (credit >= 100) {
                credit -= 100;
                generation();
                changed = 1;
            }
        } else credit = 0;
        last_tick = now;
        if (changed && !exit_requested) paint();
    }
}
