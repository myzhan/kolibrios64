// Reuse KIV's parsers without moving its file heap over live C-- objects.
// Pixel storage belongs to the returned image. Scratch dies on every exit.
static addr img_tiff(const byte *p,unsigned size) {
    using namespace kiv_tiff;
    Tiff t={};
    t.file=p;
    t.size=size;
    if (!tiff_read_fields(&t) || !tiff_layout(&t,65535,0xffffff)) return 0;
    qword strip=((qword)t.stride*t.rows+1)&~1UL;
    ImgBuffer tmp(strip+(t.compression==LZW ? sizeof(Lzw) : 0));
    if (!tmp.p) return 0;
    bool swap=t.orientation>=5;
    addr image=img_create(swap ? t.height : t.width,swap ? t.width : t.height,IMAGE_BPP32);
    if (image && !tiff_decode(&t,(unsigned *)((libimg_image *)image)->imgsrc,
                              tmp.p,(Lzw *)(tmp.p+strip),1)) {
        img_destroy(image);
        return 0;
    }
    return image;
}

static addr img_xcf(const byte *p,unsigned size) {
    using namespace kiv_xcf;
    Xcf x={};
    x.file=p;
    x.size=size;
    if (!xcf_header(&x,65535,0xffffff)) return 0;
    ImgBuffer tmp(TILE*TILE*5);
    if (!tmp.p) return 0;
    addr image=img_create(x.width,x.height,IMAGE_BPP32);
    if (image && !xcf_render(&x,(unsigned *)((libimg_image *)image)->imgsrc,tmp.p,65535,0xffffff)) {
        img_destroy(image);
        return 0;
    }
    return image;
}

static addr img_xbm(const byte *p,unsigned size) {
    using namespace kiv_xbm;
    xbm_layout layout;
    if (xbm_header(p,size,&layout)) return 0;
    addr image=img_create(layout.width,layout.height,IMAGE_BPP32);
    if (!image) return 0;
    auto pixels=(unsigned *)((libimg_image *)image)->imgsrc;
    if (xbm_pixels(layout,pixels)) {
        img_destroy(image);
        return 0;
    }
    for (unsigned i=0;i<layout.width*layout.height;i++) pixels[i]|=0xff000000;
    return image;
}

extern "C" void cmm_spectrum_row(dword *,const byte *,unsigned,unsigned);
static addr img_spectrum(const byte *p) {
    unsigned frames=1;
    for (unsigned i=6144;i<6912;i++) if (p[i]&128) { frames=2; break; }
    libimg_image *first=nullptr;
    for (unsigned phase=0;phase<frames;phase++) {
        auto frame=(libimg_image *)img_create(256,192,IMAGE_BPP32);
        if (!frame) { img_destroy((addr)first); return 0; }
        if (phase) {
            first->next=(addr)frame;
            frame->previous=(addr)first;
        } else first=frame;
        frame->flags=frames-1;
        frame->delay=frames==2 ? 32 : 0;
        auto pixels=(dword *)frame->imgsrc;
        for (unsigned y=0;y<192;y++) cmm_spectrum_row(pixels+256*y,p,y,phase);
        for (unsigned i=0;i<256*192;i++) pixels[i]|=0xff000000;
    }
    return (addr)first;
}
