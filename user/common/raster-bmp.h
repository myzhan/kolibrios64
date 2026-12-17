/* Uncompressed Windows BMP scanlines shared by native raster applications. */
static unsigned get32(const Byte *p) {
    return p[0]|(p[1]<<8)|(p[2]<<16)|((unsigned)p[3]<<24);
}
static unsigned get16(const Byte *p) { return p[0]|(p[1]<<8); }
static void put32(Byte *p,unsigned v) {
    for(int i=0;i<4;++i) { p[i]=v; v>>=8; }
}
static int read_exact(int fd,void *out,unsigned n) {
    Byte *p=out;
    while(n) {
        unsigned chunk=min(n,32768);
        long got=OS(5,fd,p,chunk,0);
        if(got<=0) return 0;
        n-=got; p+=got;
    }
    return 1;
}
static Byte row_bytes[MAX_SIDE*4];
static Pixel palette[256];
static int read_bmp(int fd,const Byte *h,unsigned w,unsigned ht,Pixel *out,long size) {
    unsigned bits=get16(h+28),offset=get32(h+10),dib=get32(h+14);
    int bottom=(int)get32(h+22)>0;
    if(dib<40 || (unsigned long)dib+14>offset || get16(h+26)!=1 || get32(h+30)) return 0;
    if(bits!=1 && bits!=4 && bits!=8 && bits!=24 && bits!=32) return 0;
    unsigned pitch=(w*bits+31)/32*4, colors=0;
    if((unsigned long)offset+(unsigned long)pitch*ht>(unsigned long)size) return 0;
    if(bits<=8) {
        colors=get32(h+46); if(!colors) colors=1u<<bits;
        if(colors>(1u<<bits) || (unsigned long)14+dib+colors*4>offset) return 0;
        if(OS(7,fd,14+dib,0,0)<0 || !read_exact(fd,palette,colors*4)) return 0;
    }
    if(OS(7,fd,offset,0,0)<0) return 0;
    for(unsigned y=0;y<ht;++y) {
        if(!read_exact(fd,row_bytes,pitch)) return 0;
        Pixel *row=out+(bottom?ht-1-y:y)*w;
        for(unsigned x=0;x<w;++x) {
            if(bits>=24) {
                Byte *p=row_bytes+x*(bits/8); row[x]=p[0]|(p[1]<<8)|(p[2]<<16);
            } else {
                int shift=8-bits-(x*bits)%8;
                unsigned index=(row_bytes[x*bits/8]>>shift)&((1u<<bits)-1);
                if(index>=colors) return 0;
                row[x]=palette[index]&0xffffff;
            }
        }
    }
    return 1;
}
static int write_bmp(const Pixel *canvas, unsigned width, unsigned height) {
    Byte h[54]={0};
    unsigned pitch=(width*3+3)&~3u;
    h[0]='B';h[1]='M'; put32(h+2,54+height*pitch);put32(h+10,54);
    put32(h+14,40); put32(h+18,width); put32(h+22,height); h[26]=1; h[28]=24;
    put32(h+34,height*pitch);
    if(OS(11,7,h,sizeof(h),0)<0) return 0;
    for(int y=height-1;y>=0;--y) {
        for(unsigned x=0;x<width;++x) {
            Pixel p=canvas[y*width+x]; Byte *dst=row_bytes+3*x;
            dst[0]=p; dst[1]=p>>8; dst[2]=p>>16;
        }
        for(unsigned i=width*3;i<pitch;++i) row_bytes[i]=0;
        if(OS(11,7,row_bytes,pitch,0)<0) return 0;
    }
    return 1;
}
