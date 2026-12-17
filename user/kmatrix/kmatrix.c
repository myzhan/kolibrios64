// SPDX-License-Identifier: GPL-3.0-or-later
// KMatrix, originally written by Vitaliy Krylov, Copyright (C) 2021–2022.
extern long native_call(long, long, long, long, long, long);
extern long frame_event(long, long, int *);
extern const unsigned char video_font[] __attribute__((visibility("hidden")));

#define OS(n,a,b,c,d,e) native_call(n,(long)(a),(long)(b),(long)(c),(long)(d),(long)(e))
#define SYSTEM(a,b,c,d,e) OS(13,a,b,c,d,e)

enum { WIDTH=1024, HEIGHT=768, CELL_W=16, GLYPH_W=8, GRAPH_H=14,
       SHELL_H=16, SHELL_COLS=40, SHELL_ROWS=25, HMAX=HEIGHT/GRAPH_H,
       CMAX=WIDTH/CELL_W, UPLOAD_ROWS=64, FULLSCREEN=28, EVENT_KEY=1,
       EVENT_POINTER=2, BLIT_X=192, BLIT_Y=224 };

struct Drop { unsigned char glyph, level; };
struct Segment {
    signed char top;
    unsigned char length, gradient;
    unsigned char glyph[HMAX];
};
struct Rain {
    struct Segment segments[HMAX];
    struct Drop cells[HMAX];
    unsigned first, count;
};

static struct Rain rain[CMAX];
static unsigned *frame;
static unsigned random_seed;
static unsigned colors[3], levels[256];
static unsigned width, height, glyph_height, columns, rows, delay_ticks;
static int shell, saver, color_optimization, named_colors;
static char argument[4096];

static const unsigned palette[] = {
    0x000000, 0x800000, 0x008000, 0x808000,
    0x000080, 0x800080, 0x008080, 0xc0c0c0
};
static const char *const names[] = {
    "black","red","green","brown","blue","purple","turqoise","white"
};
static const unsigned rates[] = {33,22,10,4,1};
static const char help[] =
    "KMatrix 1.2\nUsage: kmatrix [OPTION]...\n"
    "  -F, --foreground COLOR    letters (default green)\n"
    "  -B, --background COLOR    background (default black)\n"
    "  -H, --highlight COLOR     lead symbols (default white)\n"
    "  -S, --speed VALUE         falls per second (default 10)\n"
    "  @ss                       dismiss on keyboard or mouse activity\n"
    "  --shell                   80 by 25 console layout\n"
    "  --ccopt                   update changed glyph cells only\n"
    "  -h, --help                display this help\n"
    "  --version                 display version and license\n\n"
    "Colors: black, red, green, brown, blue, purple, turqoise, white.\n"
    "Graphical mode also accepts R,G,B (each 0–255).\n"
    "Keys 1–8 select a color, backtick changes FG/BG/HL, +/- changes speed.\n"
    "Esc closes KMatrix.\n";
static const char version[] =
    "KMatrix 1.2\nCopyright (C) 2021–2022 Vitaliy Krylov\n"
    "GNU GPL version 3 or later. This program has no warranty.\n";

static unsigned length(const char *text)
{
    unsigned n = 0;
    while (text[n]) ++n;
    return n;
}

static int equal(const char *a, const char *b)
{
    while (*a && *a == *b) { ++a; ++b; }
    return *a == *b;
}

static unsigned random_word(void)
{
    unsigned next = random_seed * 1103515245u + 12345u;
    unsigned result = (next >> 16) & 2047;
    next = next * 1103515245u + 12345u;
    result = (result << 10) ^ ((next >> 16) & 1023);
    next = next * 1103515245u + 12345u;
    random_seed = next;
    return (result << 10) ^ ((next >> 16) & 1023);
}

static unsigned char random_glyph(void)
{
    unsigned ch = random_word() % 93 + '!';
    return ch + (ch >= '\\');
}

static int decimal(const char **input, unsigned limit, unsigned *value)
{
    const char *p = *input;
    if (*p < '0' || *p > '9') return 0;
    unsigned n = 0;
    do {
        unsigned digit = *p++ - '0';
        if (n > (limit - digit) / 10) return 0;
        n = n * 10 + digit;
    } while (*p >= '0' && *p <= '9');
    *input = p;
    *value = n;
    return 1;
}

static int read_color(const char *text, unsigned *color)
{
    for (unsigned i = 0; i < 8; ++i) {
        if (equal(text, names[i]) || (i == 6 && equal(text,"turquoise"))) {
            *color = palette[i];
            return 1;
        }
    }
    unsigned r,g,b;
    if (!decimal(&text,255,&r) || *text++ != ',' ||
        !decimal(&text,255,&g) || *text++ != ',' ||
        !decimal(&text,255,&b) || *text)
        return 0;
    *color = (r << 16) | (g << 8) | b;
    named_colors = 0;
    return 1;
}

static char *next_word(char **cursor)
{
    char *p = *cursor;
    while (*p == ' ' || *p == '\t') ++p;
    if (!*p) return 0;
    int quoted = *p == '"';
    if (quoted) ++p;
    char *word = p;
    while (*p && (quoted ? *p != '"' : *p != ' ' && *p != '\t')) ++p;
    if (*p) *p++ = 0;
    *cursor = p;
    return word;
}

static int report(const char *text, const char *raw, int result)
{
    if (OS(14,2,0,0,0,0) == 1) {
        while (*text) {
            unsigned size = length(text);
            if (size > 1024) size = 1024;
            long sent = OS(14,1,text,size,0,0);
            if (sent <= 0) return 1;
            text += sent;
        }
        return result;
    }
    const char prefix[] = "--exec /PROGRAMS/KMATRIX.BIN ";
    unsigned used = sizeof(prefix) - 1;
    unsigned count = length(raw);
    if (count + used >= sizeof(argument)) return 1;
    for (unsigned i=0; i<used; ++i) argument[i] = prefix[i];
    for (unsigned i=0; i<=count; ++i) argument[used+i] = raw[i];
    return OS(10,26,"/PROGRAMS/TERM.BIN",argument,0,0) < 0;
}

static void rebuild_levels(void)
{
    for (unsigned i=0; i<255; ++i) {
        unsigned mixed = 0;
        for (unsigned shift=0; shift<24; shift+=8) {
            unsigned bg = (colors[1] >> shift) & 255;
            unsigned fg = (colors[0] >> shift) & 255;
            mixed |= ((bg * (254-i) + fg * i) / 254) << shift;
        }
        levels[i] = mixed;
    }
    levels[255] = colors[2];
}

static void clear_frame(void)
{
    for (unsigned i=0; i<width*height; ++i) frame[i] = colors[1];
}

static void draw_cell(unsigned x, unsigned y, struct Drop cell)
{
    unsigned *pixel = frame + y*glyph_height*width + x*CELL_W;
    unsigned ink = levels[cell.level];
    const unsigned char *bitmap = video_font +
        ((cell.glyph ? cell.glyph : ' ') - ' ') * 16;
    for (unsigned dy=0; dy<glyph_height; ++dy) {
        unsigned bits = bitmap[dy];
        for (unsigned dx=0; dx<GLYPH_W; ++dx)
            pixel[dx] = (bits & (1u << dx)) ? ink : colors[1];
        pixel += width;
    }
}

static void advance_column(struct Rain *column, struct Drop *cells)
{
    if (column->count && column->segments[column->first].top+1 == (int)rows) {
        column->first = (column->first+1) % HMAX;
        --column->count;
    }
    unsigned index = column->first;
    struct Segment *last = 0;
    for (unsigned i=0; i<column->count; ++i) {
        last = &column->segments[index];
        ++last->top;
        index = (index+1) % HMAX;
    }
    if (!last || last->top > 0) {
        int preceding_letters = last && last->glyph[0];
        struct Segment *segment = &column->segments[index];
        segment->length = random_word() % rows + 1;
        segment->top = 1 - segment->length;
        segment->gradient = shell || segment->length < 3
            ? 0 : random_word() % (segment->length/2 + 1);
        if (!preceding_letters && random_word() % 3 == 2) {
            for (unsigned y=0; y<rows; ++y) segment->glyph[y] = random_glyph();
        } else {
            segment->glyph[0] = 0;
        }
        ++column->count;
    }

    index = column->first;
    for (unsigned i=0; i<column->count; ++i) {
        struct Segment *segment = &column->segments[index];
        index = (index+1) % HMAX;
        if (!segment->glyph[0]) continue;
        int tail = segment->top;
        int head = tail + segment->length - 1;
        for (int y=tail > 0 ? tail : 0; y <= head && y < (int)rows; ++y) {
            unsigned step = y-tail+1;
            unsigned level = y == head ? 255 : step <= segment->gradient
                ? step*254/(segment->gradient+1) : 254;
            cells[y] = (struct Drop){segment->glyph[y],level};
        }
    }
}

static void advance(int redraw)
{
    if (redraw) clear_frame();
    for (unsigned x=0; x<columns; ++x) {
        struct Rain *column = &rain[x];
        struct Drop cells[HMAX];
        for (unsigned y=0; y<rows; ++y) cells[y] = (struct Drop){0,0};
        advance_column(column,cells);
        for (unsigned y=0; y<rows; ++y) {
            struct Drop old = column->cells[y];
            struct Drop next = cells[y];
            if (redraw || !color_optimization ||
                next.glyph != old.glyph || next.level != old.level)
                draw_cell(x,y,next);
            column->cells[y] = next;
        }
    }
}

static int present(void)
{
    if (shell) return OS(1,frame,BLIT_X,BLIT_Y,width,height) < 0;
    for (unsigned y=0; y<height; y+=UPLOAD_ROWS)
        if (SYSTEM(FULLSCREEN,1,frame+y*width,y,UPLOAD_ROWS)) return 1;
    return SYSTEM(FULLSCREEN,2,0,0,0) != 0;
}

static unsigned next_delay(unsigned current, int faster)
{
    unsigned index = 0;
    while (index+1 < 5 && current < rates[index]) ++index;
    if (faster && index+1 < 5) ++index;
    if (!faster && index) --index;
    return rates[index];
}

int kmatrix_main(const char *raw)
{
    unsigned mode = 0;
    colors[0] = palette[2];
    colors[1] = palette[0];
    colors[2] = palette[7];
    delay_ticks = 10;
    named_colors = 1;
    unsigned count = length(raw);
    if (count >= sizeof(argument)) return 1;
    for (unsigned i=0; i<=count; ++i) argument[i] = raw[i];
    char *cursor = argument;
    for (char *word; (word = next_word(&cursor));) {
        if (equal(word,"--help") || equal(word,"-h")) return report(help,raw,0);
        if (equal(word,"--version")) return report(version,raw,0);
        if (equal(word,"--shell")) { shell = 1; continue; }
        if (equal(word,"@ss")) { saver = 1; continue; }
        if (equal(word,"--ccopt")) { color_optimization = 1; continue; }

        int channel;
        if (equal(word,"--foreground") || equal(word,"-F")) channel = 0;
        else if (equal(word,"--background") || equal(word,"-B")) channel = 1;
        else if (equal(word,"--highlight") || equal(word,"-H")) channel = 2;
        else if (equal(word,"--speed") || equal(word,"-S")) channel = -1;
        else return report("KMatrix: Unknown option. Use --help.\n",raw,1);

        const char *value = next_word(&cursor);
        if (!value) return report("KMatrix: Option requires a value. Use --help.\n",raw,1);
        if (channel >= 0) {
            if (!read_color(value,&colors[channel]))
                return report("KMatrix: Invalid color. Use --help.\n",raw,1);
        } else {
            unsigned speed;
            if (!decimal(&value,2147483647u,&speed) || *value || !speed)
                return report("KMatrix: Speed must be a positive integer.\n",raw,1);
            delay_ticks = 100/speed;
        }
    }
    if (shell && (saver || !named_colors))
        return report("KMatrix: Shell mode requires named colors and excludes @ss.\n",raw,1);

    glyph_height = shell ? SHELL_H : GRAPH_H;
    width = shell ? SHELL_COLS*CELL_W : WIDTH;
    height = shell ? SHELL_ROWS*SHELL_H : HEIGHT;
    columns = width/CELL_W;
    rows = height/glyph_height;
    long address = SYSTEM(57,width*height*4,0,0,0);
    if (address < 0) return 1;
    frame = (unsigned *)address;
    if (shell) {
        static const char title[] = "KMatrix -- Matrix for KolibriOS";
        if (SYSTEM(31,width | (height<<16),192 | (180<<16),0,0)) return 1;
        SYSTEM(35,title,sizeof(title)-1,0,0);
    } else if (SYSTEM(FULLSCREEN,0,0,0,0)) return 1;

    random_seed = SYSTEM(41,0,0,0,0) ^ SYSTEM(3,0,0,0,0);
    // The launcher can still be releasing Enter. Only key makes dismiss
    // the saver, while pointer movement is sampled independently.
    long pointer_start = saver ? SYSTEM(11,0,0,0,0) : 0;
    rebuild_levels();
    clear_frame();
    if (present()) return 1;

    int redraw = 0, key = 0;
    long now = frame_event(0,0,&key);
    long due = now;
    while (now >= 0) {
        if (saver && SYSTEM(11,0,0,0,0) != pointer_start) break;
        if (key > 0 && !(key & 0x80)) {
            if (key == 1 || saver) break;
            if (!shell && key >= 2 && key <= 9) {
                colors[mode] = palette[key-2];
                rebuild_levels();
                redraw = 1;
            }
            if (!shell && (key == 12 || key == 13))
                delay_ticks = next_delay(delay_ticks,key == 13);
            if (!shell && key == 41) mode = (mode+1)%3;
        }
        if (redraw || now >= due) {
            advance(redraw);
            if (present()) return 1;
            redraw = 0;
            due = now + delay_ticks;
        }
        key = 0;
        long wait = due > now ? due-now : 0;
        long tick = frame_event(EVENT_KEY | (saver ? EVENT_POINTER : 0),wait,&key);
        if (tick < 0 || (key < 0 && saver)) break;
        now = key ? frame_event(0,0,&key) : tick;
    }
    return 0;
}
