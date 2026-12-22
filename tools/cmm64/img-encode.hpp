// ImageEdit exports PNG, Windows BMP and binary portable pixmaps.
// The caller owns the returned buffer, including when the file write fails.
static void img_put32(byte *p,dword value) {
    p[0]=value>>24; p[1]=value>>16; p[2]=value>>8; p[3]=value;
}
static byte *img_chunk(byte *p,dword tag,unsigned n) {
    img_put32(p,n);
    img_put32(p+4,tag);
    img_put32(p+8+n,img_crc(p+4,n+4));
    return p+12+n;
}
static addr img_png(const libimg_image *p,dword &size) {
    unsigned ch=img_channels(p->type);
    unsigned stride=1+p->w*ch;
    qword raw=(qword)stride*p->h;
    // Stored DEFLATE blocks may split a row or even one RGBA pixel.
    qword stream=6+raw+5*((raw+65534)/65535);
    byte *file=(byte *)cmm_try_allocate(57+stream);
    if (!file) return 0;
    img_put32(file,0x89504e47);
    img_put32(file+4,0x0d0a1a0a);
    img_put32(file+16,p->w);
    img_put32(file+20,p->h);
    file[24]=8; file[25]=ch==4 ? 6 : 2;
    file[26]=file[27]=file[28]=0;
    byte *idat=img_chunk(file+8,0x49484452,13);
    byte *out=idat+8;
    *out++=0x78; *out++=1;
    unsigned a=1,b=0,left=0;
    const byte *src=(const byte *)p->imgsrc;
    for (unsigned y=0;y<p->h;y++) {
        for (unsigned i=0;i<stride;i++) {
            if (!left) {
                left=raw>65535 ? 65535 : (unsigned)raw;
                *out++=raw==left;
                *out++=left; *out++=left>>8;
                *out++=~left; *out++=(~left)>>8;
                raw-=left;
            }
            byte c=0;
            if (i) {
                unsigned component=(i-1)%ch;
                c=src[component==3 ? 3 : 2-component];
                if (component+1==ch) src+=ch;
            }
            *out++=c;
            --left;
            a+=c;
            if (a>=65521) a-=65521;
            b+=a;
            if (b>=65521) b-=65521;
        }
    }
    img_put32(out,(b<<16)|a);
    byte *end=img_chunk(idat,0x49444154,(unsigned)stream);
    img_chunk(end,0x49454e44,0);
    size=(dword)(57+stream);
    return (addr)file;
}
static addr img_bmp(const libimg_image *p,dword &size) {
    unsigned stride=(3*p->w+3)&~3u;
    qword bytes=54+(qword)stride*p->h;
    byte *file=(byte *)cmm_try_allocate(bytes);
    if (!file) return 0;
    size=(dword)bytes;
    for (unsigned i=0;i<54;i++) file[i]=0;
    file[0]='B'; file[1]='M';
    *(cmm_packed_dword *)(file+2)=size;
    file[10]=54; file[14]=40;
    *(cmm_packed_dword *)(file+18)=p->w;
    *(cmm_packed_dword *)(file+22)=p->h;
    file[26]=1; file[28]=24;
    *(cmm_packed_dword *)(file+34)=size-54;
    for (unsigned y=0;y<p->h;y++) {
        byte *row=file+54+(p->h-1-y)*stride;
        for (unsigned x=0;x<p->w;x++) {
            dword c=img_pixel(p,x,y);
            row[x*3]=c; row[x*3+1]=c>>8; row[x*3+2]=c>>16;
        }
        for (unsigned i=p->w*3;i<stride;i++) row[i]=0;
    }
    return (addr)file;
}
static byte *img_decimal(byte *p,unsigned n) {
    unsigned scale=1;
    while (scale<=n/10) scale*=10;
    while (scale) {
        *p++='0'+n/scale;
        n%=scale;
        scale/=10;
    }
    return p;
}
static addr img_pnm(const libimg_image *p,dword &size) {
    byte *file=(byte *)cmm_try_allocate(19+(qword)p->w*p->h*3);
    if (!file) return 0;
    byte *out=file;
    *out++='P'; *out++='6'; *out++='\n';
    out=img_decimal(out,p->w); *out++=' ';
    out=img_decimal(out,p->h); *out++='\n';
    *out++='2'; *out++='5'; *out++='5'; *out++='\n';
    for (unsigned y=0;y<p->h;y++) for (unsigned x=0;x<p->w;x++) {
        dword c=img_pixel(p,x,y);
        *out++=c>>16; *out++=c>>8; *out++=c;
    }
    size=(dword)(out-file);
    return (addr)file;
}
static addr img_encode(addr image,unsigned format,unsigned options,dword &size) {
    size=0;
    auto p=(const libimg_image *)image;
    if (!p || !p->imgsrc || !p->w || !p->h ||
        p->w>65535 || p->h>65535 || options) return 0;
    if (p->type==IMAGE_BPP1 || p->type==IMAGE_BPP8g) {
        addr rgb=img_convert_layer(image,0,IMAGE_BPP24,0,0);
        if (!rgb) return 0;
        addr result=img_encode(rgb,format,options,size);
        img_destroy(rgb);
        return result;
    }
    if (!img_channels(p->type)) return 0;
    if (format==LIBIMG_FORMAT_PNG) return img_png(p,size);
    if (format==LIBIMG_FORMAT_BMP) return img_bmp(p,size);
    if (format==LIBIMG_FORMAT_PNM) return img_pnm(p,size);
    return 0;
}
// EasyShot and IconEdit pass a packed BGR buffer. Borrow it for encoding
// instead of cloning a potentially full-screen frame.
template<class P> static addr save_image(addr pixels,unsigned w,unsigned h,P path) {
    if (!pixels || !w || !h || w>65535 || h>65535) return (addr)"Error creating image!";
    libimg_image view;
    view.imgsrc=pixels; view.w=w; view.h=h; view.type=IMAGE_BPP24;
    dword size;
    addr data=img_encode((addr)&view,LIBIMG_FORMAT_PNG,0,size);
    if (!data) return (addr)"Error encoding image!";
    int result=CreateFile(size,data,path);
    cmm_release((void *)data);
    return result ? (addr)"'Error saving image file!\nNot enough space? Path wrong?\nFile system is not writable?..' -E" : 0;
}
