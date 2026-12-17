// Tahoma KF v1. Same size directory, CP1251 slots and 2/9 diagonal
// smoothing as fb2read/font.inc, with variable stride and a column clip.
static unsigned char kf[256*1024],advances[256];
static int kf_size,glyph_height;
static unsigned long rows_kf[256][32],edges_kf[256][32];
static unsigned mix(unsigned a,unsigned b,unsigned weight) {
    unsigned out=0;
    for (int i=0;i<24;i+=8)
        out|=(((a>>i&255)*weight+(b>>i&255)*(255-weight)+127)/255)<<i;
    return out;
}
static unsigned kf_word(unsigned char *p) {
    return p[0]|p[1]<<8|p[2]<<16|(unsigned)p[3]<<24;
}
static void prepare_font(void) {
    glyph_height=0;
    if (font_size==9) return;
    if (kf_size<=0) kf_size=load_bounded("/SYS/FONTS/TAHOMA.KF",kf,sizeof kf);
    if (kf_size<162 || font_size<10 || font_size>22) return;
    unsigned offset=kf_word(kf+4*(font_size-8));
    if (offset>kf_size-162) return;
    unsigned char *block=kf+156+offset;
    unsigned size=kf_word(block);
    if (size<6 || size>kf_size-156-offset || (size-6)%256) return;
    unsigned w=block[size-2],h=block[size-1],stride=(size-6)/256;
    if (!w || w>63 || !h || h>32 || stride*8<w*h) return;
    glyph_height=h;
    const unsigned char *p=block+4;
    for (unsigned i=0;i<256;i++,p+=stride) {
        unsigned right=0;
        for (unsigned j=0;j<h;j++) {
            unsigned long mask=0;
            for (unsigned k=0;k<w;k++) {
                unsigned bit=j*w+k;
                if ((p[bit/8]>>(bit%8))&1) {
                    mask|=1ul<<k;
                    if (k>right) right=k;
                }
            }
            rows_kf[i][j]=mask;
            edges_kf[i][j]=0;
            if (j && smoothing) {
                unsigned long top=rows_kf[i][j-1]&~mask,bottom=mask&~rows_kf[i][j-1];
                edges_kf[i][j]|=top&((bottom>>1)|(bottom<<1));
                edges_kf[i][j-1]|=bottom&((top>>1)|(top<<1));
            }
        }
        advances[i]=(right?right:w/3)+2;
    }
}
static void file_name(int x,int y,int end,unsigned ink,unsigned bg,const char *s) {
    int bold=!!(settings&BOLD),small_y=y+(ROW_HEIGHT-9)/2;
    if (!glyph_height) {
        int cells=(end-x-bold)/6;
        small(x,small_y,cells,ink,s);
        if (bold) small(x+1,small_y,cells,ink,s);
        return;
    }
    unsigned gray=mix(ink,bg,57);
    int top=y+(ROW_HEIGHT-glyph_height)/2;
    while (*s && x<end) {
        const char *start=s;
        unsigned ch=(unsigned char)*s++;
        if (ch>=128) {
            unsigned next=(unsigned char)*s;
            if (ch>=0xc2 && ch<0xe0 && (next&192)==128) {
                unsigned cp=((ch&31)<<6)|(next&63);
                s++;
                ch=cp>=0x410 && cp<=0x44f?cp-0x410+192:cp==0x401?168:cp==0x451?184:0;
            } else {
                while ((*s&192)==128) s++;
                ch=0;
            }
            if (!ch) {
                int cells=name_cells(start);
                if (x+6*cells+bold>end) break;
                small(x,small_y,cells,ink,start);
                if (bold) small(x+1,small_y,cells,ink,start);
                x+=6*cells+bold;
                continue;
            }
        }
        if (x+advances[ch]+bold>end) break;
        for (int j=0;j<glyph_height;j++) {
            if (top+j<y || top+j>=y+ROW_HEIGHT) continue;
            unsigned long mask=rows_kf[ch][j],edge=edges_kf[ch][j];
            if (bold) {mask|=mask<<1;edge|=edge<<1;}
            for (unsigned long bits=mask|edge;bits;bits&=bits-1) {
                int k=__builtin_ctzl(bits);
                if (x+k<end) frame[(top+j)*WIDTH+x+k]=(mask&(1ul<<k))?ink:gray;
            }
        }
        x+=advances[ch]+bold;
    }
}
