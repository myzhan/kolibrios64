// Keep the optional CJK bitmap off the fixed application data area. Load
// it on the first wide glyph, and never keep a partially read font.
extern "C" long load_bounded(const char *,void *,qword);
extern "C" const byte *compact_unicode_glyph(unsigned);
static const byte *cmm_wide_glyph(unsigned code) {
    static byte *tiles;
    static bool tried;
    if (!tried) {
        tried=true;
        constexpr unsigned size=(0xa000-0x3000)*32;
        tiles=(byte *)cmm_try_allocate(size);
        if (tiles && load_bounded("/FONTS/CJK16.RAW",tiles,size)!=size) {
            cmm_release(tiles);
            tiles=nullptr;
        }
    }
    return tiles ? tiles+(code-0x3000)*32 : nullptr;
}
static void WriteTextUTF8(int x,int y,int style,dword ink,const char *text) {
    if (!text) return;
    int big=style&16,scale=(style&15)+1;
    int cell=big ? 8 : 6,height=big ? 16 : 9;
    while (*text && x<(int)frame_w) {
        unsigned code;
        text+=utf8_cell(text,4,&code);
        int wide=utf8_cell_width(code)==2;
        int width=cell*(1+wide);
        if (x+width*scale>(int)frame_w) break;
        const byte *glyph=nullptr;
        if (wide) glyph=cmm_wide_glyph(code);
        else if (code>=128) glyph=compact_unicode_glyph(code);
        if (!glyph) {
            char single[2]={(char)(code<128 ? code : '?'),0};
            WriteText(x,y,style,ink,single);
        } else {
            // Downsample the entire source footprint so thin strokes
            // survive in 12x9 path labels. CJK rows are MSB first.
            for (int row=0;row<height;row++) {
                int first=big ? row : wide ? row*16/9 : 1+row*14/9;
                int end=big ? row+1 : wide ? (row+1)*16/9 : 1+(row+1)*14/9;
                unsigned bits=0;
                for (int r=first;r<end;r++)
                    bits|=wide ? (glyph[2*r]<<8)|glyph[2*r+1] : glyph[r];
                for (int i=0;i<width;i++) {
                    unsigned mask=wide ? (65535u>>(i*16/width))^(65535u>>((i+1)*16/width))
                                       : (big ? 1u : 2u)<<i;
                    if (bits&mask) DrawBar(x+i*scale,y+row*scale,scale,scale,ink);
                }
            }
        }
        x+=width*scale;
    }
}
