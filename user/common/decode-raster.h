extern int k64_xbm_file(int,unsigned long,unsigned long,struct k64_decoded_image *);
extern int k64_tiff_file(int,unsigned long,unsigned long,struct k64_decoded_image *,unsigned,unsigned);
extern int k64_xcf_file(int,unsigned long,unsigned long,struct k64_decoded_image *,unsigned,unsigned);
// Optional scratch holds AREA pixels for PNG and BMP. Otherwise decoded
// pixels live above preserve bytes until the caller installs them
// and trims the scratch heap. The caller supplies MAX_SIDE and AREA.
static int decode_raster(int fd,unsigned long preserve,Pixel *scratch,struct k64_decoded_image *out) {
    Byte h[54];
    long bytes=OS(7,fd,0,2,0);
    if(bytes<8 || OS(7,fd,0,0,0) || !read_exact(fd,h,bytes<54?bytes:54)) return 0;
    U magic=get32(h);
    int png=magic==0x474e5089 && get32(h+4)==0x0a1a0a0d;
    if(!png && get16(h)!=0x4d42) {
        int error;
        if(get16(h)==0xd8ff) error=k64_jpeg_file(fd,bytes,preserve,out,MAX_SIDE,AREA);
        else if(magic==0x2a004d4d || magic==0x002a4949)
            error=k64_tiff_file(fd,bytes,preserve,out,MAX_SIDE,AREA);
        else if(magic==0x706d6967 && get32(h+4)==0x66637820)
            error=k64_xcf_file(fd,bytes,preserve,out,MAX_SIDE,AREA);
        else error=k64_xbm_file(fd,bytes,preserve,out);
        return !error && out->width && out->height &&
            out->width<=MAX_SIDE && out->height<=MAX_SIDE && out->width*out->height<=AREA;
    }
    if(bytes<54) return 0;
    U w=png?__builtin_bswap32(get32(h+16)):get32(h+18);
    U height=png?__builtin_bswap32(get32(h+20)):get32(h+22);
    if(!png && (int)height<0) height=0u-height;
    if(!w || !height || w>MAX_SIDE || height>MAX_SIDE || w*height>AREA) return 0;
    long base=scratch?0:k64_image_resize(preserve+4UL*w*height);
    if(base<0) return 0;
    out->heap=(Byte *)base;out->width=w;out->height=height;
    out->pixels=scratch?scratch:(Pixel *)(base+preserve);
    if(png) return !decode_png(fd,bytes,out->pixels,w,height);
    return read_bmp(fd,h,w,height,out->pixels,bytes);
}
