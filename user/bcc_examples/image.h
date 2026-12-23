// The native CNV_PNG plugin returns a RAW header followed by BGR pixels.
struct Request { void *input; Byte *raw; unsigned status,bytes; };
extern "C" void START(Request *);
struct FileInfoBlock { long fd; };
static FileInfoBlock *FileOpen(const char *name) {
    static FileInfoBlock f;
    f.fd=OS(4,name,0,0,0);
    if (f.fd<0) f.fd=OS(4,"/SYS/BCC32/LIBIMG_1/1.PNG",0,0,0);
    return f.fd<0 ? nullptr : &f;
}
static long FileGetLength(FileInfoBlock *f) {
    long n=OS(7,f->fd,0,2,0);
    return OS(7,f->fd,0,0,0)==0 ? n : -1;
}
static long FileRead(FileInfoBlock *f,void *p,long n) { return OS(5,f->fd,p,n,0); }
static void FileClose(FileInfoBlock *f) { OS(6,f->fd,0,0,0); }
struct Image { unsigned magic,Width,Height,bits,depth,palette,paletteBytes,offset,length; };
static Image *img_decode(void *src,unsigned bytes,int) {
    Request r={src,nullptr,1,bytes};
    START(&r);
    auto img=(Image *)r.raw;
    if (r.status || !img || img->bits!=24 || img->paletteBytes ||
        3UL*img->Width*img->Height!=img->length) {
        Kolibri::Free(img);
        return nullptr;
    }
    return img;
}
static void img_to_rgb2(Image *img,Byte *dest) {
    auto src=(Byte *)img+img->offset;
    for (unsigned i=0;i<img->length;i++) dest[i]=src[i];
}
static void img_destroy(Image *img) { Kolibri::Free(img); }
