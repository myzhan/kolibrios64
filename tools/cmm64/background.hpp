// Original lib/kolibri.h uses 1 for tile, 2 for stretch. Native mode 2
// denotes a gradient, so convert only at the kernel boundary.
enum { DRAW_DESKTOP_BG_TILE=1, DRAW_DESKTOP_BG_STRETCH=2 };
static bool cmm_bg_size(unsigned w,unsigned h) {
    return w && h && ((w<=1024 && h<=768) || (w<=4096 && h<=16));
}
static bool SetBackgroundImage(unsigned w,unsigned h,addr pixels,unsigned mode) {
    if (!pixels || !cmm_bg_size(w,h) || (mode!=1 && mode!=2)) return false;
    return cmm_call(13,34,pixels,w|(h<<16),0x200|(mode==1 ? 1 : 3))==0;
}
// Stage partial writes locally. An invalid transaction must never publish
// a stale image or leak the recycled heap contents to the desktop.
static struct {
    addr pixels;
    unsigned width,height,size,mode;
    bool invalid;
} cmm_bg;
static bool BG_PaintMode(unsigned mode) {
    cmm_bg.mode=mode;
    return mode==1 || mode==2;
}
static bool BG_SetImageSize(unsigned w,unsigned h) {
    cmm_release((void *)cmm_bg.pixels);
    cmm_bg.pixels=0;
    cmm_bg.invalid=true;
    if (!cmm_bg_size(w,h)) return false;
    unsigned size=3*w*h;
    byte *data=(byte *)cmm_try_allocate(size);
    if (!data) return false;
    for (unsigned i=0;i<size;i++) data[i]=0;
    cmm_bg.pixels=(addr)data;
    cmm_bg.width=w; cmm_bg.height=h; cmm_bg.size=size;
    cmm_bg.invalid=false;
    return true;
}
static bool BG_PutPixels(addr data,unsigned offset,unsigned bytes) {
    if (cmm_bg.invalid || !data || !cmm_bg.pixels || offset>cmm_bg.size || bytes>cmm_bg.size-offset) {
        cmm_bg.invalid=true;
        return false;
    }
    memmov(cmm_bg.pixels+offset,data,bytes);
    return true;
}
static bool BG_Redraw() {
    return !cmm_bg.invalid && SetBackgroundImage(cmm_bg.width,cmm_bg.height,cmm_bg.pixels,cmm_bg.mode);
}
