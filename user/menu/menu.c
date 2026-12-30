// KolibriOS programs/system/menu. Preserve the DAT group IDs, button metrics
// and 18x18 icons. Window ownership is per process on K64. The shape mask
// exposes each panel independently while keeping one keyboard focus.
enum { PAGES=100, ITEMS=512, VISIBLE=16, BW=198, BH=26, PANELS=4, WIDTH=BW*PANELS, HEIGHT=BH*VISIBLE, TITLE=24,
       MASK_SIZE=WIDTH*(HEIGHT+TITLE)/4 };
typedef struct { char *label, *target; int icon, child; } Item;
typedef struct { int first, count, selected; } Page;
typedef struct {
    Page pages[PAGES];
    Item rows[ITEMS];
    int path[PAGES], depth, error, panels, from_top;
    const char *args;
    char executable[4096], original[4096];
    int edge;
} Menu;
_Static_assert(sizeof(Menu) <= 32768, "menu state allocation");

static int digit(char c) { return (unsigned)(c-'0') < 10; }
static int id(char **s) {
    if (!digit(**s)) return -1;
    int n = *(*s)++ - '0';
    if (digit(**s)) n = n*10 + *(*s)++ - '0';
    return n;
}

// TASKBAR.ASM supplies six four-hex-digit fields. Keep a normal
// filename argument intact unless the entire geometry record is valid.
int taskbar_argument(Menu *m, const char *arg) {
    m->edge = -1;
    if (!arg) return 0;
    unsigned fields[6];
    for (int i=0; i<6; ++i) {
        unsigned v=0;
        for (int j=0; j<4; ++j) {
            unsigned c=(unsigned char)*arg++;
            if (c-'0'<10) c-='0';
            else if ((c|32)-'a'<6) c=(c|32)-'a'+10;
            else return 0;
            v=v*16+c;
        }
        fields[i]=v;
    }
    if (*arg || !fields[1] || !fields[3] || !fields[4] || fields[5]>1) return 0;
    m->edge=fields[5];
    return 1;
}

int parse_menu(Menu *m, char *text) {
    // Input is a writable NUL-terminated copy. Keep references into it.
    int page=-1, used=0;
    m->depth = 0;
    m->from_top = 0;
    m->panels = PANELS;
    m->path[0] = 0;
    m->error = 0;
    for (int i=0; i<PAGES; i++) {
        m->pages[i].first = -1;
        m->pages[i].count = m->pages[i].selected = 0;
    }
    while (*text) {
        char *line = text;
        while (*text && *text!='\n' && *text!='\r') text++;
        if (*text) *text++=0;
        if (!*line) continue;
        if (*line=='#') {
            line++;
            if (*line=='#' && !line[1]) {
                for (int i=0; i<used; i++)
                    if (m->rows[i].child>=0 && !m->pages[m->rows[i].child].count) return 0;
                return m->pages[0].count;
            }
            page = id(&line);
            if (page<0 || (*line && *line!=' ') || m->pages[page].first>=0) return 0;
            m->pages[page].first = used;
            continue;
        }
        if (page<0 || used==ITEMS || !digit(line[0]) || !digit(line[1])) return 0;
        Item *r = &m->rows[used++];
        r->icon = id(&line);
        if (*line!=' ' || r->icon>=75) return 0;
        while (*line==' ') line++;
        r->label = line;
        while (*line && *line!='|') line++;
        if (!*line || line==r->label) return 0;
        *line++=0;
        while (*line==' ') line++;
        if (!*line) return 0;
        r->target = line;
        r->child = -1;
        if (*line=='@') {
            line++;
            r->child = id(&line);
            if (r->child<0 || *line) return 0;
        }
        m->pages[page].count++;
    }
    return 0; // Missing ## or truncated.
}

static int same(const char *a, const char *b) {
    while (*a && *a==*b) { ++a; ++b; }
    return *a==*b;
}

// MENU.DAT relative paths are relative to the original system directory.
// Keep this candidate separate from the flat-image compatibility path.
static int original_path(Menu *m, const char *target) {
    char *p=m->original;
    if (*target!='/' && !(digit(target[0]) && target[1]==':' && target[2]=='/'))
        for (const char *q="/SYS/"; *q; ++q) *p++=*q;
    while (*target) {
        if (p==m->original+sizeof(m->original)-1) return 0;
        *p++=*target++;
    }
    *p=0;
    return 1;
}

const char *installed(Menu *m) { return m->original; }

static const char *resolve(Menu *m, const char *target) {
    if (!original_path(m,target)) return 0;
    m->args = "";
    if (same(target,"/sys/welcome.htm")) {
        m->args=target;
        return "/PROGRAMS/WEBVIEW.BIN";
    }
    if (same(target,"/sys/example.asm")) {
        m->args="/EXAMPLE.ASM";
        return "/PROGRAMS/TINYPAD.BIN";
    }
    if (same(target,"allgames")) {
        m->args="/settings/games.ini";
        return "/PROGRAMS/SYSPANEL.BIN";
    }
    if (same(target,"/sys/@reshare")) return "/PROGRAMS/RESHARE.BIN";
    // Graphics uses Burer's assembly picker. Bare pipet is the C-- app.
    if (same(target,"develop/pipet")) return "/SYS/DEVELOP/PIPET";
    if (same(target,"terminal")) return "/PROGRAMS/TERM.BIN";
    if (same(target,"File Managers/kfar")) return "/PROGRAMS/KFAR.BIN";
    if (same(target,"File Managers/kfm2")) return "/PROGRAMS/KFM2.BIN";
    if (same(target,"File Managers/Eolite"))
        return "/PROGRAMS/EOLITE.BIN";
    if (*target=='/' && !same(target,"/kolibrios/media/zsea/zsea") &&
        !same(target,"/kolibrios/media/ImgF/ImgF") && !same(target,"/kolibrios/media/fplay") &&
        !same(target,"/kolibrios/emul/e80/e80")) return target;
    // The native image places programs in one directory, including demos/.
    const char *base=target;
    for (const char *p=target; *p; ++p) if (*p=='/') base=p+1;
    if (!*base) return 0;
    char *out=m->executable;
    for (const char *p="/PROGRAMS/"; *p; ++p) *out++=*p;
    while (*base) {
        if (out>=m->executable+sizeof(m->executable)-5) return 0;
        *out++=*base++;
    }
    for (const char *p=".BIN"; *p; ++p) *out++=*p;
    *out=0;
    return m->executable;
}

static int top(Page *p) {
    return p->selected < VISIBLE ? 0 : p->selected - VISIBLE + 1;
}

// The normal window manager clips a wide backing surface without rescaling.
// Keep the active panel visible even on desktops narrower than the cascade.
void set_width(Menu *m, unsigned width) {
    int n=width/BW;
    m->panels=n<1 ? 1 : n>PANELS ? PANELS : n;
}

int anchor_menu(Menu *m, unsigned work_top) {
    // Safe-area mode reserves space above a bottom bar as well.
    m->from_top = m->edge<0 ? work_top!=0 : !m->edge;
    return m->from_top;
}

// Return the first visible ancestor. Each child starts level with its
// parent's selected row, moving up only enough to stay on the desktop.
static int layout(Menu *m, int y[PANELS]) {
    int first = m->depth<m->panels ? 0 : m->depth+1-m->panels;
    int anchor=m->from_top ? 0 : VISIBLE;
    for (int i=first; i<=m->depth; ++i) {
        Page *p=&m->pages[m->path[i]];
        int limit=p->count>=VISIBLE ? 0 : VISIBLE-p->count;
        if (anchor>limit) anchor=limit;
        y[i-first]=anchor;
        anchor+=p->selected-top(p);
    }
    return first;
}

static int hit(Menu *m, unsigned point, int *row) {
    unsigned x=point & 65535, y=point>>16;
    if (x>=WIDTH || y>=HEIGHT) return -1;
    int offsets[PANELS];
    int panel=x/BW, level=layout(m,offsets)+panel;
    if (level>m->depth) return -1;
    Page *p=&m->pages[m->path[level]];
    int local=(int)y/BH-offsets[panel];
    if (local<0 || local+top(p)>=p->count) return -1;
    *row=local+top(p);
    return level;
}

// A child stays open while crossing its parent, as in menu.asm's mouse handler.
// A press outside any panel also closes the menu on an empty desktop, where
// clicking need not activate another task. Use displayed client geometry.
int pointer_move(Menu *m, unsigned point, unsigned origin, unsigned size, int press, int error) {
    unsigned x=(point&65535)-(origin&65535), y=(point>>16)-(origin>>16);
    unsigned w=size&65535, h=size>>16;
    if (x>=w || y>=h) return press ? -1 : 0;
    if (error==2) return press && (x>=BW*2 || y>=BH) ? -1 : 0;
    int row;
    int level=hit(m,x|(y<<16),&row);
    if (level<0) return press ? -1 : 0;
    if (level!=m->depth || press) return 0;
    Page *page=&m->pages[m->path[level]];
    if (row==page->selected) return 0;
    page->selected=row;
    m->error=0;
    return 1;
}

// Command is a PC scan code or 0x100 for a client click at packed (x,y).
const char *navigate(Menu *m, int command, unsigned point) {
    Page *page=&m->pages[m->path[m->depth]];
    m->error=0;
    if (command==0x100) {
        int row;
        int level=hit(m,point,&row);
        if (level<0) return 0;
        m->depth=level;
        page=&m->pages[m->path[level]];
        page->selected=row;
        command=0x1c;
    }
    if (command==0x4b || command==0x0e || command==1) {
        if (m->depth) --m->depth;
    } else if (command==0x48) {
        if (--page->selected<0) page->selected=page->count-1;
    } else if (command==0x50) {
        if (++page->selected>=page->count) page->selected=0;
    } else if (command==0x1c || command==0x4d) {
        Item *r=&m->rows[page->first+page->selected];
        if (r->child>=0) {
            for (int i=0; i<=m->depth; i++)
                if (m->path[i]==r->child) { m->error=1; return 0; }
            m->path[++m->depth]=r->child;
        } else if (command==0x1c) {
            const char *path=resolve(m,r->target);
            if (!path) m->error=1;
            return path;
        }
    }
    return 0;
}

const char *arguments(Menu *m) { return m->args; }

static void draw_label(unsigned *dst, const unsigned char *font, const char *s, int n) {
    while (n-- && *s) {
        const unsigned char *glyph=font+16*(unsigned char)*s++;
        for (int y=0; y<16; y++)
            for (int x=0; x<8; x++)
                if (glyph[y] & (128>>x)) dst[y*WIDTH+x]=0x151515;
        dst+=8;
    }
}

// A 2x2 tile exactly divides both the 198x26 button and the title height.
// Zero tiles hide the native frame and pass clicks through gaps to the desktop.
void make_shape(Menu *m, volatile unsigned char *mask, int error) {
    for (int i=0; i<MASK_SIZE; ++i) mask[i]=0;
    int offsets[PANELS];
    int first=0, last=1;
    if (error!=2) {
        first=layout(m,offsets);
        last=m->depth;
    }
    for (int i=first; i<=last; ++i) {
        int panel=i-first;
        int start=error==2 ? 0 : offsets[panel];
        int rows=error==2 ? 1 : m->pages[m->path[i]].count;
        if (rows>VISIBLE) rows=VISIBLE;
        for (int y=(TITLE+start*BH)/2; y<(TITLE+(start+rows)*BH)/2; ++y)
            for (int x=0; x<BW/2; ++x)
                mask[y*(WIDTH/2)+panel*(BW/2)+x]=1;
    }
}

int at_root(Menu *m) { return !m->depth; }

void draw_menu(Menu *m, unsigned *dst, const unsigned *icons, const unsigned char *font, int error) {
    if (error==2) {
        for (int i=0; i<WIDTH*BH; ++i) dst[i]=0xddd7cf;
        draw_label(dst+5*WIDTH+6,font,"Cannot load MENU.DAT  -  Esc to close",46);
        return;
    }
    int offsets[PANELS];
    int ancestor=layout(m,offsets);
    for (int panel=0; panel<=m->depth-ancestor; ++panel) {
        Page *page=&m->pages[m->path[ancestor+panel]];
        int first=top(page);
        for (int i=0; i<VISIBLE && i+first<page->count; ++i) {
            Item *r=&m->rows[page->first+first+i];
            unsigned *base=dst+(i+offsets[panel])*BH*WIDTH+panel*BW;
            unsigned bg=i+first==page->selected ? 0xf7f1e9 : 0xddd7cf;
            for (int y=0; y<BH; ++y)
                for (int x=0; x<BW; ++x)
                    base[y*WIDTH+x]=!x||!y ? 0xf2efec :
                        x==BW-1||y==BH-1 ? 0x99958f : bg;
            for (int y=0; y<18; ++y)
                for (int x=0; x<18; ++x) {
                    unsigned color=icons[r->icon*324+y*18+x];
                    if (!(color>>24)) base[(y+4)*WIDTH+x+3]=color;
                }
            const char *text=r->label;
            if (i+first==page->selected && panel+ancestor==m->depth) {
                if (error) text="Cannot start program";
                else if (m->error) text="Invalid menu target";
            }
            draw_label(base+5*WIDTH+22,font,text,21);
        }
    }
}
