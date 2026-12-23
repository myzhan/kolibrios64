// stb 1.02 takes a pointer without a byte count. Validate the required sfnt
// sections and the selected cmap before using the original lookup routines.
static unsigned be32(const Byte *p) {
    return ((unsigned)ttUSHORT(p)<<16)|ttUSHORT(p+2);
}
static unsigned table_size(const Byte *data,unsigned start,const char *tag) {
    const Byte *p=data+start+12;
    for (int i=0;i<ttUSHORT(data+start+4);i++,p+=16)
        if (stbtt_tag(p,tag)) return be32(p+12);
    return 0;
}
static int valid_map(const Byte *p,unsigned len) {
    if (len<6) return 0;
    unsigned fmt=ttUSHORT(p);
    if (fmt==12 || fmt==13)
        return len>=16 && be32(p+4)<=len && be32(p+4)>=16 && be32(p+12)<=(be32(p+4)-16)/12;
    if (ttUSHORT(p+2)>len) return 0;
    len=ttUSHORT(p+2);
    if (fmt==0) return len>=6;
    if (fmt==6) return len>=10 && ttUSHORT(p+8)<=(len-10)/2;
    if (fmt!=4 || len<24) return 0;
    unsigned n=ttUSHORT(p+6)/2,pow=1,bits=0;
    if (!n || n>(len-16)/8) return 0;
    while (pow*2<=n) {pow*=2;bits++;}
    if (ttUSHORT(p+8)!=2*pow || ttUSHORT(p+10)!=bits || ttUSHORT(p+12)!=2*(n-pow)) return 0;
    unsigned end=0;
    for (unsigned i=0;i<n;i++) {
        unsigned first=ttUSHORT(p+16+2*n+2*i);
        if (i && first<=end) return 0;
        end=ttUSHORT(p+14+2*i);
        if (first>end) return 0;
        unsigned pos=16+6*n+2*i,offset=ttUSHORT(p+pos);
        if (offset && pos+offset+2*(end-first+1)>len) return 0;
    }
    return end==65535;
}
static unsigned location(const stbtt_fontinfo *f,unsigned index) {
    const Byte *p=f->data+f->loca;
    return f->indexToLocFormat?be32(p+4*index):2u*ttUSHORT(p+2*index);
}
static int load_font(stbtt_fontinfo *f,const Byte *data,unsigned long bytes) {
    if (!data || bytes<12 || bytes>0x7fffffff) return 0;
    unsigned start=0;
    if (stbtt_tag(data,"ttcf")) {
        if (bytes<16 || !be32(data+8)) return 0;
        start=be32(data+12);
    }
    if (start>bytes-12 || !stbtt__isfont(data+start)) return 0;
    unsigned count=ttUSHORT(data+start+4);
    if (count>(bytes-start-12)/16) return 0;
    for (unsigned i=0;i<count;i++) {
        const Byte *p=data+start+12+i*16;
        unsigned off=be32(p+8);
        if (off>bytes || be32(p+12)>bytes-off) return 0;
    }
#define SIZE(tag) table_size(data,start,tag)
    unsigned cmap=stbtt__find_table((Byte *)data,start,"cmap"),len=SIZE("cmap");
    if (SIZE("head")<54 || SIZE("maxp")<6 || SIZE("hhea")<36 || len<4 ||
        ttUSHORT(data+cmap+2)>(len-4)/8) return 0;
    for (unsigned i=0;i<ttUSHORT(data+cmap+2);i++)
        if (be32(data+cmap+8+8*i)>=len) return 0;
    if (!stbtt_InitFont(f,data,start) || !valid_map(data+f->index_map,cmap+len-f->index_map)) return 0;
    unsigned n=f->numGlyphs,m=ttUSHORT(data+f->hhea+34);
    if (!n || !m || m>n || SIZE("hmtx")<2*(m+n) || f->indexToLocFormat>1 ||
        SIZE("loca")<(n+1)*(f->indexToLocFormat?4:2) ||
        ttSHORT(data+f->hhea+4)<=ttSHORT(data+f->hhea+6)) return 0;
    unsigned limit=SIZE("glyf"),prev=0;
    for (unsigned i=0;i<=n;i++) {
        unsigned pos=location(f,i);
        if (pos<prev || pos>limit || (i && pos!=prev && pos-prev<10)) return 0;
        prev=pos;
    }
#undef SIZE
    return 1;
}

// Check exactly the contours referenced by a rendered glyph. The visit
// budget bounds cyclic or exponentially nested composite descriptions.
static int valid_shape(const stbtt_fontinfo *f,unsigned glyph,int depth,int *budget) {
    if (glyph>=(unsigned)f->numGlyphs || depth>12 || --*budget<0) return 0;
    unsigned start=location(f,glyph),length=location(f,glyph+1)-start;
    if (!length) return 1;
    const Byte *p=f->data+f->glyf+start;
    int contours=ttSHORT(p);
    if (!contours) return 1;
    unsigned pos=10;
    if (contours<0) {
        unsigned flags;
        do {
            if (pos+4>length) return 0;
            flags=ttUSHORT(p+pos);
            unsigned child=ttUSHORT(p+pos+2);
            if (!(flags&2) || child>32767 || !valid_shape(f,child,depth+1,budget)) return 0;
            pos+=4+(flags&1?4:2)+(flags&8?2:flags&64?4:flags&128?8:0);
            if (pos>length) return 0;
        } while(flags&32);
        return 1;
    }
    if (pos+2*contours+2>length) return 0;
    unsigned count=0;
    for (int j=0;j<contours;j++,pos+=2) {
        unsigned next=1+ttUSHORT(p+pos);
        if (next<=count) return 0;
        count=next;
    }
    pos+=2+ttUSHORT(p+pos);
    unsigned coords=0;
    for (unsigned i=0;i<count;) {
        if (pos>=length) return 0;
        unsigned flags=p[pos++],run=1;
        if (flags&8) {
            if (pos>=length) return 0;
            run+=p[pos++];
        }
        if (run>count-i || (i+run==count && !(flags&1) &&
            (count==1 || (contours>1 && ttUSHORT(p+6+2*contours)==count-2)))) return 0;
        coords+=run*((flags&2?1:flags&16?0:2)+(flags&4?1:flags&32?0:2));
        i+=run;
    }
    return coords<=length-pos;
}
