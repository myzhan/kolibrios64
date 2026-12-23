/* Alexandr Gorbovets' FreeCell for MeOS, programs/games/freecell/freecell.asm.
 * classic-pips.bgr concatenates the raw top-down BGR pixels at BMP offset 54
 * from Heart, Diam, Club, Spade in that order. Each group contains the
 * 16x16 normal and UD images followed by the 8x8 Sml image. */
extern const unsigned char *classic_suits(void);

static void card_stamp(int x, int y, const unsigned char *src, int size, unsigned mask) {
    for (int j=0; j<size; ++j) {
        for (int i=0; i<size; ++i, src+=3) {
            unsigned color=src[0] | (src[1]<<8) | (src[2]<<16);
            rect(x+i,y+j,1,1,color^mask);
        }
    }
}

static void draw_card(int x, int y, int code, int selected) {
    if ((unsigned)code >= 52) return;
    unsigned mask=selected ? 0xffffff : 0;
    unsigned paper=0xffffff^mask;
    int suit=code%4, rank=code/4;
    const unsigned char *normal=classic_suits()+suit*(16*16*2+8*8)*3;
    const unsigned char *inverted=normal+16*16*3;
    const unsigned char *small=inverted+16*16*3;

    rect(x+2,y+2,76,116,paper);
    for (int side=0; side<2; ++side) {
        int dx=side ? -1 : 1, left=x+79*side;
        rect(left,y+5,1,110,mask);
        rect(left+dx,y+5,1,110,paper);
        rect(x+5,y+119*side,70,1,mask);
        rect(x+5,y+119*side+dx,70,1,paper);
        for (int end=0; end<2; ++end) {
            int dy=end ? -1 : 1, top=y+119*end;
            rect(left+dx,top+4*dy,1,1,mask);
            rect(left+dx,top+3*dy,1,1,mask);
            rect(left+2*dx,top+2*dy,1,1,mask);
            rect(left+3*dx,top+dy,1,1,mask);
            rect(left+4*dx,top+dy,1,1,mask);
        }
    }
    card_stamp(x+4,y+12,small,8,mask);
    char label[3]={"A234567891JQK"[rank], rank==9 ? '0' : 0, 0};
    text(x+4,y+4,label,(suit<2 ? 0xff0000 : 0)^mask);

    /* draw_1 through draw_7 are combinations of one, two or four pips.
     * The original J, Q and K carry only the upper-left index. */
    static const unsigned char groups[13]={1,2,3,4,5,12,44,20,21,116,0,0,0};
    int g=groups[rank];
    if (g&1) card_stamp(x+32,y+52,normal,16,mask);
    if (g&2) {
        card_stamp(x+32,y+14,normal,16,mask);
        card_stamp(x+32,y+90,inverted,16,mask);
    }
    for (int offset=14; offset<=50; offset+=36) {
        if (g&4) {
            card_stamp(x+offset,y+14,normal,16,mask);
            card_stamp(x+offset,y+90,inverted,16,mask);
        }
        if (g&8) card_stamp(x+offset,y+52,normal,16,mask);
        if (g&16) {
            card_stamp(x+offset,y+40,normal,16,mask);
            /* draw_5 offsets the lower left pip by two extra pixels. */
            card_stamp(x+(offset==14 ? 16 : offset),y+66,inverted,16,mask);
        }
    }
    if (g&32) card_stamp(x+32,y+26,normal,16,mask);
    if (g&64) card_stamp(x+32,y+80,inverted,16,mask);
}
