// Little-endian fields in disk headers may be unaligned.
static unsigned img_le16(const byte *p) { return *(const cmm_packed_word *)p; }
static unsigned img_le32(const byte *p) { return *(const cmm_packed_dword *)p; }
static unsigned img_bgr(const byte *p) { return p[0]|(p[1]<<8)|(p[2]<<16); }

// Windows BI_RGB. Icons store the color bitmap and AND mask together,
// with their combined height in the header and no explicit pixel offset.
static addr img_dib(const byte *p,unsigned n,unsigned offset,unsigned iw,unsigned ih) {
    if (n<40) return 0;
    unsigned header=img_le32(p),w=img_le32(p+4),bits=img_le16(p+14);
    int rows=(int)img_le32(p+8);
    if (header<40 || header>n || !w || w>65535 || !rows || rows< -65535 || rows>65535 ||
        img_le16(p+12)!=1 || img_le32(p+16) ||
        (bits!=1 && bits!=4 && bits!=8 && bits!=24 && bits!=32)) return 0;
    unsigned colors=img_le32(p+32);
    if (bits<=8) {
        if (!colors) colors=1u<<bits;
        if (colors>(1u<<bits)) return 0;
    }
    if (colors>(n-header)/4) return 0;
    unsigned start=header+4*colors;
    if (iw) {
        if (w!=iw || rows!=(int)(ih*2)) return 0;
        offset=start;
    }
    if (offset<start || offset>n) return 0;
    unsigned h=iw ? ih : (unsigned)(rows<0 ? -rows : rows);
    unsigned stride=((w*bits+31)/32)*4,mask_stride=((w+31)/32)*4;
    if ((qword)stride*h>n-offset) return 0;
    const byte *pixels=p+offset,*mask=pixels+stride*h;
    bool alpha=false;
    if (iw && bits==32) {
        for (unsigned i=3;i<stride*h;i+=4) if (pixels[i]) { alpha=true; break; }
    }
    if (iw && !alpha && mask_stride*h>n-offset-stride*h) return 0;
    auto out=(libimg_image *)img_create(w,h,iw ? IMAGE_BPP32 : IMAGE_BPP24);
    if (!out) return 0;
    for (unsigned y=0;y<h;y++) {
        unsigned line=rows<0 ? y : h-1-y;
        const byte *row=pixels+line*stride;
        for (unsigned x=0;x<w;x++) {
            const byte *v;
            if (bits<=8) {
                unsigned bit=x*bits,index=(row[bit/8]>>(8-bits-bit%8))&((1u<<bits)-1);
                if (index>=colors) { img_destroy((addr)out); return 0; }
                v=p+header+4*index;
            } else v=row+x*(bits/8);
            unsigned c=img_bgr(v);
            if (alpha) c|=(unsigned)v[3]<<24;
            else if (iw && !(mask[line*mask_stride+x/8]&(128>>(x%8)))) c|=0xff000000;
            img_store(out,x,y,c);
        }
    }
    return (addr)out;
}

static addr img_icon(const byte *p,unsigned size) {
    unsigned count=img_le16(p+4),best=0;
    if (count>(size-6)/16) return 0;
    addr result=0;
    for (unsigned i=0;i<count;i++) {
        const byte *e=p+6+16*i;
        unsigned w=e[0] ? e[0] : 256,h=e[1] ? e[1] : 256;
        unsigned n=img_le32(e+8),offset=img_le32(e+12);
        if (e[3] || offset<6+16*count || offset>size || n>size-offset || n<24) continue;
        const byte *data=p+offset;
        bool png=img_be(data)==0x89504e47;
        if (png && (img_be(data+16)!=w || img_be(data+20)!=h)) continue;
        unsigned score=w*h*64+(png ? 32 : img_le16(data+14));
        if (score<=best) continue;
        addr candidate=png ? img_read_png(data,n) : img_dib(data,n,0,w,h);
        if (candidate) {
            img_destroy(result);
            result=candidate;
            best=score;
        }
    }
    return result;
}

// TGA true color and grayscale. Packet lengths count pixels and may
// cross scanline boundaries. Both origin bits apply after expansion.
static addr img_tga(const byte *p,unsigned size) {
    if (size<18 || p[1] || (p[17]&0xc0) || p[0]>size-18) return 0;
    unsigned type=p[2],w=img_le16(p+12),h=img_le16(p+14),bits=p[16],flags=p[17];
    bool gray=type==3 || type==11,rle=type>=10;
    if (!gray && type!=2 && type!=10) return 0;
    if (gray ? bits!=8 && bits!=16 : bits!=16 && bits!=24 && bits!=32) return 0;
    unsigned step=bits/8,total=w*h,attr=flags&15;
    if (attr && attr!=(bits==16 && !gray ? 1u : bits==32 || (gray && bits==16) ? 8u : 0u)) return 0;
    const byte *end=p+size;
    p+=18+p[0];
    if (!total || total>0xffffff || (!rle && total*step>(qword)(end-p))) return 0;
    auto out=(libimg_image *)img_create(w,h,IMAGE_BPP32);
    if (!out) return 0;
    unsigned i=0;
    while (i<total && p<end) {
        unsigned tag=rle ? *p++ : 0,count=rle ? (tag&127)+1 : total;
        unsigned bytes=step*((tag&128) ? 1 : count);
        if (count>total-i || bytes>(qword)(end-p)) break;
        for (unsigned j=0;j<count;j++,i++) {
            const byte *v=p+((tag&128) ? 0 : j*step);
            unsigned c,a=255;
            if (gray) {
                c=v[0]*0x010101;
                if (attr) a=v[1];
            } else if (bits==16) {
                unsigned word=img_le16(v);
                auto expand=[](unsigned k) { k&=31; return (k<<3)|(k>>2); };
                c=(expand(word>>10)<<16)|(expand(word>>5)<<8)|expand(word);
                if (attr && !(word&32768)) a=0;
            } else {
                c=img_bgr(v);
                if (attr) a=v[3];
            }
            unsigned x=i%w,y=i/w;
            img_store(out,flags&16 ? w-1-x : x,flags&32 ? y : h-1-y,c|(a<<24));
        }
        p+=bytes;
    }
    if (i!=total) { img_destroy((addr)out); return 0; }
    return (addr)out;
}

// WBMP type 0 has no unique signature. Require the exact packed size.
static addr img_wbmp(const byte *p,unsigned size) {
    unsigned pos=2;
    auto dimension=[&]() -> unsigned {
        unsigned v=0;
        for (unsigned i=0;i<3 && pos<size;i++) {
            unsigned c=p[pos++];
            v=(v<<7)|(c&127);
            if (!(c&128)) return v;
        }
        return 0;
    };
    unsigned w=dimension(),h=dimension();
    if (!w || !h || w>65535 || h>65535 || ((w+7)/8)*h!=size-pos) return 0;
    auto out=(libimg_image *)img_create(w,h,IMAGE_BPP1);
    if (!out) return 0;
    memmov(out->imgsrc,(addr)(p+pos),size-pos);
    return (addr)out;
}

static addr img_decode(addr data,dword size,unsigned options) {
    const byte *p=(const byte *)data;
    if (options || !p || size<2) return 0;
    if ((p[0]=='I' && p[1]=='I') || (p[0]=='M' && p[1]=='M')) return img_tiff(p,size);
    if (size>=8 && img_be(p)==0x67696d70 && img_be(p+4)==0x20786366) return img_xcf(p,size);
    if (p[0]==0xff && p[1]==0xd8) return img_plugin(p,size,false);
    if (size>=6 && p[0]=='G' && p[1]=='I' && p[2]=='F') return img_plugin(p,size,true);
    if (p[0]=='B' && p[1]=='M') {
        if (size<54 || img_le32(p+10)<54) return 0;
        return img_dib(p+14,size-14,img_le32(p+10)-14,0,0);
    }
    if (p[0]=='P' && (p[1]=='5' || p[1]=='6')) return img_read_pnm(p,size);
    if (size>=4 && img_be(p)==0x89504e47) return img_read_png(p,size);
    if (size>=6 && !img_le16(p) && (img_le16(p+2)==1 || img_le16(p+2)==2)) {
        addr icon=img_icon(p,size);
        if (icon) return icon;
    }
    addr raster=img_tga(p,size);
    if (!raster && !img_le16(p)) raster=img_wbmp(p,size);
    if (!raster && (*p=='#' || *p=='/' || img_space(*p))) raster=img_xbm(p,size);
    if (!raster && (size==6912 || size==6929)) raster=img_spectrum(p+size-6912);
    return raster;
}
