static dword GetPixelColorFromScreen(unsigned x,unsigned y) {
    dword size=(dword)cmm_call(13,9,0,0,0);
    if (x>=(word)size || y>=(size>>16)) return ~0u;
    return (dword)cmm_call(13,167,(long)y*(word)size+x,0,0);
}
// gui.h ShadowImage operates on tightly packed 24-bit BGR triples.
static void ShadowImage(addr image,int w,int h,int strength) {
    if (!image || w<=0 || h<=0 || w>65535 || h>65535) return;
    long factor=10L-strength;
    for (qword i=0;i<(qword)w*h*3;i++) {
        long c=factor*((byte *)image)[i]/10;
        ((byte *)image)[i]=c<0 ? 0 : c>255 ? 255 : (byte)c;
    }
}

// Original call 36 returns tightly packed, top-down BGR pixels. Read a
// single snapshot in bounded BGRX batches even across a display resize.
static int CopyScreen(addr dest,unsigned x,unsigned y,unsigned w,unsigned h) {
    if (!dest || !w || !h || w>65535 || h>65535 || x>65535-w || y>65535-h) return 0;
    dword size=(dword)cmm_call(13,9,0,0,0);
    if (x+w>(word)size || y+h>(size>>16) || cmm_call(13,12,0,0,0)) return 0;
    dword pixels[1024];
    byte *out=(byte *)dest;
    int ok=1;
    for (unsigned j=0;j<h && ok;j++) {
        for (unsigned i=0;i<w;) {
            unsigned count=w-i>1024 ? 1024 : w-i;
            if (cmm_call(13,13,(addr)pixels,(x+i)|((y+j)<<16),count|65536)!=count*4) {
                ok=0;
                break;
            }
            for (unsigned k=0;k<count;k++) {
                dword c=pixels[k];
                *out++=c; *out++=c>>8; *out++=c>>16;
            }
            i+=count;
        }
    }
    cmm_call(13,14,0,0,0);
    return ok;
}
