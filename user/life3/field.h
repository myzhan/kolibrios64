#ifndef LIFE3_FIELD_H
#define LIFE3_FIELD_H

/* programs/games/life3/life3.asm reserves index zero. Retain the same
 * budget for live cells, their frontier, and recently vacated locations.
 * Two sparse fields let an oversized load or step leave the old one intact. */
enum { LIFE3_CELLS=90000, LIFE3_BUCKETS=131072, LIFE3_BOUND=67108863 };
typedef struct {
    int x, y;
    unsigned changed, next;
    unsigned char alive, neighbours;
} Life3Cell;
typedef struct {
    unsigned head[LIFE3_BUCKETS], count, live;
    Life3Cell cells[LIFE3_CELLS];
} Life3Field;
_Static_assert(2*sizeof(Life3Field)<=8*1024*1024, "Life3 heap");
static Life3Field *field_current, *field_work;
static int population, generation;

static unsigned field_bucket(int x,int y) {
    unsigned v=(unsigned)x*0x9e3779b1u ^ (unsigned)y*0x85ebca77u;
    return (v^(v>>16)) & (LIFE3_BUCKETS-1);
}

static void field_init(void *memory) {
    field_current=memory;
    field_work=field_current+1;
    for (unsigned i=0;i<LIFE3_BUCKETS;i++)
        field_current->head[i]=field_work->head[i]=0;
    field_current->count=field_work->count=0;
    field_current->live=field_work->live=0;
    population=generation=0;
}

static void field_begin(void) {
    /* Clear only buckets touched by the previous use of this buffer. */
    for (unsigned i=1;i<=field_work->count;i++) {
        Life3Cell *c=&field_work->cells[i];
        field_work->head[field_bucket(c->x,c->y)]=0;
    }
    field_work->count=field_work->live=0;
}

static Life3Cell *field_entry(int x,int y,unsigned when) {
    unsigned h=field_bucket(x,y);
    for (unsigned i=field_work->head[h];i;i=field_work->cells[i].next) {
        Life3Cell *c=&field_work->cells[i];
        if (c->x==x && c->y==y) return c;
    }
    if (field_work->count==LIFE3_CELLS-1) return 0;
    Life3Cell *c=&field_work->cells[++field_work->count];
    c->x=x; c->y=y; c->changed=when;
    c->alive=c->neighbours=0;
    c->next=field_work->head[h];
    field_work->head[h]=field_work->count;
    return c;
}

static int field_live(int x,int y,unsigned born,unsigned now) {
    if (x < -LIFE3_BOUND || x>LIFE3_BOUND || y < -LIFE3_BOUND || y>LIFE3_BOUND) return 0;
    Life3Cell *c=field_entry(x,y,now);
    if (!c) return 0;
    if (c->alive) return 1; /* overlapping #P blocks */
    c->alive=1;
    c->changed=born;
    field_work->live++;
    for (int j=-1;j<=1;j++)
        for (int i=-1;i<=1;i++) if (i || j) {
            Life3Cell *n=field_entry(x+i,y+j,now);
            if (!n) return 0;
            n->neighbours++;
        }
    return 1;
}

static int field_add(int x,int y) { return field_live(x,y,0,0); }

static void field_commit(void) {
    Life3Field *old=field_current;
    field_current=field_work;
    field_work=old;
    population=(int)field_current->live;
    generation=0;
}

static int next_gen(void) {
    if (!field_current->count) return 1;
    unsigned now=(unsigned)generation+1;
    field_begin();
    for (unsigned i=1;i<=field_current->count;i++) {
        const Life3Cell *c=&field_current->cells[i];
        if (c->neighbours==3 || (c->alive && c->neighbours==2)) {
            if (!field_live(c->x,c->y,c->alive?c->changed:now,now)) return 0;
        } else {
            /* Like pole_next_gen, reclaim isolated empty cells after five ticks. */
            unsigned changed=c->alive?now:c->changed;
            if (c->neighbours || now-changed<=5) {
                Life3Cell *vacant=field_entry(c->x,c->y,changed);
                if (!vacant) return 0;
                vacant->changed=changed;
            }
        }
    }
    field_commit();
    generation=(int)now;
    return 1;
}

static void each_cell(void (*draw)(int,int,unsigned)) {
    for (unsigned i=1;i<=field_current->count;i++) {
        const Life3Cell *c=&field_current->cells[i];
        if (c->alive) draw(c->x,c->y,(unsigned)generation-c->changed);
    }
}

static const char *lif_spaces(const char *p,const char *end) {
    while (p<end && (*p==' ' || *p=='\t')) p++;
    return p;
}

static int lif_number(const char **pos,const char *end,int *out) {
    const char *p=lif_spaces(*pos,end);
    int negative=p<end && *p=='-';
    if (negative || (p<end && *p=='+')) p++;
    if (p==end || *p<'0' || *p>'9') return 0;
    int v=0;
    while (p<end && *p>='0' && *p<='9') {
        v=v*10+(*p++-'0');
        if (v>LIFE3_BOUND) return 0;
    }
    *pos=p;
    *out=negative?-v:v;
    return 1;
}

static int load_lif(const char *data,unsigned len) {
    const char *p=data,*end=data+len;
    int x0=0,y=0,coords=0,valid=0;
    field_begin();
    while (p<end) {
        const char *line=p;
        while (p<end && *p!='\n' && *p!='\r') ++p;
        const char *stop=p;
        if (p<end && *p=='\r') ++p;
        if (p<end && *p=='\n') ++p;
        line=lif_spaces(line,stop);
        if (line==stop) continue;
        if (*line=='#') {
            if (stop-line>=10) {
                const char *tag="#Life 1.06";
                int i=0;
                while (i<10 && line[i]==tag[i]) ++i;
                if (i==10) { coords=1; continue; }
            }
            if (stop-line<2 || (line[1]!='P' && line[1]!='p')) continue;
            line+=2;
            if (!lif_number(&line,stop,&x0) || !lif_number(&line,stop,&y)) return 0;
            coords=0;
        } else if (coords) {
            int x,cy;
            if (!lif_number(&line,stop,&x) || !lif_number(&line,stop,&cy) ||
                lif_spaces(line,stop)!=stop || !field_add(x,cy)) return 0;
            valid=1;
        } else {
            int x=x0;
            for (;line<stop;++line) {
                if (*line==' ' || *line=='\t') continue;
                if (*line!='*' && *line!='.') return 0;
                if (x>LIFE3_BOUND || y>LIFE3_BOUND) return 0;
                if (*line=='*' && !field_add(x,y)) return 0;
                x++;
                valid=1;
            }
            y++;
        }
    }
    if (!valid) return 0;
    field_commit();
    return 1;
}
#endif
