/* Willow's SOKO.ASM format. The caller owns the current immutable file
 * buffer until another level set has been accepted. */
enum { SOKO_LEVEL_LIMIT=1024 };
static const unsigned char *level_data;
static unsigned level_offsets[SOKO_LEVEL_LIMIT];
static int level_count;

/* Header: mode, columns, rows, title length, then title and tile runs.
 * 0xff terminates each record, including the two title-only credits. */
static unsigned level_size(const unsigned char *r, unsigned left) {
    if (left<5 || !r[1] || !r[2] || r[3]>=left-4) return 0;
    unsigned allowed;
    switch (r[0]) {
    case 0xf1: allowed=0xdf; break;   /* floor, targets and occupied targets */
    case 0xf2: allowed=0xf15; break;  /* four colors */
    case 0xf3: allowed=0xff95; break; /* holes, connectors, plates and lasers */
    default: return 0;
    }
    unsigned pos=4+r[3];
    for (unsigned i=4;i<pos;++i) if (!r[i] || r[i]==255) return 0;
    if (r[pos]==255) return pos+1;
    unsigned remaining=r[1]*r[2], players=0;
    while (remaining) {
        if (pos==left || r[pos]==255) return 0;
        unsigned code=r[pos++], tile=code>>4, run=(code&15)+1;
        if (!(allowed&(1u<<tile)) || run>remaining) return 0;
        if (tile==2 || tile==3) players+=run;
        remaining-=run;
    }
    /* 32 distributed boards contain a redundant final floor/wall run.
     * As in decode_field, stop painting at width*height. */
    if (pos<left && (r[pos]==0 || r[pos]==15 || r[pos]==0x4f)) ++pos;
    if (players!=1 || pos==left || r[pos]!=255) return 0;
    return pos+1;
}

static int load_levels(const unsigned char *data,unsigned len) {
    if (!data) return 0;
    unsigned offsets[SOKO_LEVEL_LIMIT];
    int n=0;
    for (unsigned pos=0;pos<len;) {
        if (data[pos]==0xf0 && len-pos==1) break;
        if (n==SOKO_LEVEL_LIMIT) return 0;
        unsigned size=level_size(data+pos,len-pos);
        if (!size) return 0;
        offsets[n++]=pos;
        pos+=size;
    }
    if (!n) return 0;
    for (int i=0;i<n;++i) level_offsets[i]=offsets[i];
    level_data=data;
    level_count=n;
    return 1;
}

static const char *level_name(int index) {
    static char title[256];
    if ((unsigned)index>=(unsigned)level_count) return "";
    const unsigned char *r=level_data+level_offsets[index];
    for (unsigned i=0;i<r[3];++i) title[i]=(char)r[4+i];
    title[r[3]]=0;
    return title;
}

static int decode_level(int index) {
    if ((unsigned)index>=(unsigned)level_count) return 0;
    const unsigned char *r=level_data+level_offsets[index], *src=r+4+r[3];
    if (*src==255) return 0;
    mode=r[0]; width=r[1]; height=r[2];
    int size=width*height;
    for (int i=0;i<size;) {
        unsigned code=*src++, tile=code>>4;
        if (tile==2 || tile==3) player=i;
        for (unsigned j=0;j<=(code&15);++j) field[i++]=(unsigned char)tile;
    }
    return 1;
}
