extern const unsigned char *compact_unicode_glyph(unsigned);

// Preserve the original 6x9 tiles wherever available. For other letters
// reduce the original Unicode font's 6x14 ink area to the same cell.
static int small_unicode(int x,int y,unsigned ink,unsigned ch) {
    const unsigned char *glyph=compact_unicode_glyph(ch);
    if (!glyph) return 0;
    unsigned used=0;
    for (unsigned row=0;row<9;row++) {
        unsigned first=1+row*14/9, end=1+(row+1)*14/9;
        unsigned bits=glyph[first];
        if (end>first+1) bits|=glyph[first+1];
        used|=bits;
        for (unsigned col=0;col<6;col++)
            if (bits&(2u<<col)) frame[(y+row)*client_width+x+col]=ink;
    }
    return used!=0;
}

extern const unsigned char *text_cjk_glyph(unsigned);

// Reduce a 16x16 source tile by area coverage. Thin strokes that only
// occupy one source pixel must remain visible on the compact panel rows.
static void small_cjk(int x,int y,unsigned ink,const unsigned char *glyph) {
    for (unsigned j=0;j<9;j++) {
        unsigned bits=0;
        for (unsigned row=j*16/9;row<(j+1)*16/9;row++)
            bits|=(glyph[2*row]<<8)|glyph[2*row+1];
        for (unsigned i=0;i<12;i++) {
            unsigned mask=(65535u>>(i*16/12))^(65535u>>((i+1)*16/12));
            if (bits&mask) frame[(y+j)*client_width+x+i]=ink;
        }
    }
}

static void compact_text(int x,int y,int cells,unsigned ink,const char *s,int glyph_width) {
    if (x<0 || y<0 || y+9>client_height || x>=client_width) return;
    int available=(client_width-x)/6;
    if(cells>available) cells=available;
    const unsigned char *font=glyphs();
    const unsigned char *p=(const unsigned char *)s;
    while(*p && cells-->0) {
        if (name_cells((const char *)p)==2) {
            if (cells<=0) break;
            unsigned code=((p[0]&15)<<12)|((p[1]&63)<<6)|(p[2]&63);
            const unsigned char *glyph=text_cjk_glyph(code);
            --cells;
            if (glyph) {
                small_cjk(x,y,ink,glyph);
                x+=12;
                p+=3;
                continue;
            }
            x+=6;
        }
        unsigned ch=*p++;
        if(ch>=128) {
            if(ch>=0xc2 && ch<0xe0 && (*p&192)==128) {
                ch=((ch&31)<<6)|(*p++&63);
                if(ch>=1040 && ch<1088) ch-=912;
                else if(ch>=1088 && ch<1104) ch-=864;
                else if(ch==1025 || ch==1105) ch=ch==1025?240:241;
                else if(small_unicode(x,y,ink,ch)) {
                    x+=6;
                    continue;
                } else ch='?';
            } else {
                while((*p&192)==128) p++;
                ch='?';
            }
        }
        for(int j=0;j<9;j++)
            for(int i=0;i<glyph_width;i++)
                if(font[ch*9+j]&(1<<i)) frame[(y+j)*client_width+x+i]=ink;
        x+=6;
    }
}
