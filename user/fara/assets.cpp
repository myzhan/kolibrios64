// Consume the stock archive directly. The first two entries are JPEG,
// and the last two are raw LZMA with the same properties as KPCK.
bool CKosBitmap::LoadFromArch(SCompBmpHeader *d,Byte *archive,int id) {
    const int widths[]={240,505,41,12}, heights[]={160,406,615,200};
    if(d->sizeX!=widths[id] || d->sizeY!=heights[id]) return false;
    sizeX=d->sizeX;
    sizeY=d->sizeY;
    bmpID=id;
    unsigned area=sizeX*sizeY;
    buffer=new RGB[area];
    Byte *data=archive+d->physicalOffset;
    if(id<2) {
        k64_jpeg_thumbnail image;
        if(k64_jpeg_preview(-1,d->compressedSize,data,&image,arena_bytes,area)
           || image.image.width!=sizeX || image.image.height!=sizeY) return false;
        for(unsigned i=0;i<area;i++) buffer[i]=RGB(image.image.pixels[i]);
        return true;
    }
    return d->uncompressedSize==3*area &&
           decode_kp((Byte *)buffer,3*area,data,d->compressedSize);
}
[[noreturn]] void kos_ExitApp() {
    ReleaseTop10();
    stop();
}
static void init_game() {
    long base=k64_image_resize(arena_bytes);
    if(base<=0) stop();
    heap=(Block *)base;
    *heap={nullptr,arena_bytes-sizeof(Block),0};
    Byte *archive=new Byte[65536];
    long size=load_bounded("/KOLIBRIOS/GAMES/FARA/FARA.GFX",archive,65536);
    if(size<68 || *(Dword *)archive!=4) stop();
    auto headers=(SCompBmpHeader *)(archive+4);
    CKosBitmap *images[]={&mainWndFace,&gameFace,&gameBlocks,&gameNumbers};
    for(int i=0;i<4;i++) {
        SCompBmpHeader *h=headers+i;
        if(h->physicalOffset<68 || h->physicalOffset>size || h->compressedSize<5 ||
           h->compressedSize>size-h->physicalOffset || !images[i]->LoadFromArch(h,archive,i)) stop();
    }
    delete[] archive;
    k64_image_resize(arena_bytes);
    native_call(13,72,1,0,0);
    rtlSrand(kos_GetSystemClock());
    memcpy(top10FilePath,score_path,sizeof score_path);
    PrepareTop10();
}
