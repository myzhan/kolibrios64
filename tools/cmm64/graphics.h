// Source-level Kolibri drawing calls. Draw into the same client canvas
// as buttons and text so a later WaitEvent flush keeps the image.
extern qword cmm_menu_geometry(void);
extern int cmm_screen_png(addr path);
extern qword cmm_workarea(void);
extern addr cmm_icon_region(unsigned kind,qword minimum);
static int GetClientTop(void) { return (word)(cmm_workarea()>>16); }
static int GetClientHeight(void) { return (word)cmm_workarea(); }
static int GetSkinHeight(void) { return (int)(cmm_workarea()>>32); }

// A press between samples freezes the square at the press position.
extern long cmm_screen_pick(dword *pixels,qword *token,unsigned side);
static int GetScreenPick(dword *pixels,qword *token,unsigned side) {
    if (!pixels || !token || !(side&1) || side>63) return 0;
    return cmm_screen_pick(pixels,token,side)==(long)side*side*4;
}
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
static void PutPixel(int x,int y,dword color) {
    if ((unsigned)x>=frame_w || (unsigned)y>=(unsigned)frame_h) return;
    dword *p=frame+y*frame_w+x;
    *p=(color&0x1000000 ? ~*p : color)&0xffffff;
    cmm_dirty=1;
}
static void DrawWideRectangle(int x,int y,int w,int h,int border,dword color) {
    if (w<=0 || h<=0 || border<=0) return;
    if (border>=w-border || border>=h-border) { DrawBar(x,y,w,h,color); return; }
    DrawBar(x,y,w,border,color);
    DrawBar(x,y+h-border,w,border,color);
    DrawBar(x,y+border,border,h-2*border,color);
    DrawBar(x+w-border,y+border,border,h-2*border,color);
}
static void DefineUnDragableWindow(int x,int y,int w,int h) {
    // C-- passes inclusive extents. Hide the non-client area from both
    // the compositor and hit testing. The kernel owns a copy of the mask.
    int caption=GetSkinHeight();
    if (w<127 || w>=65535 || h<0 || h>=65535 || y<caption) ExitProcess();
    ++w; ++h;
    int resize=frame_w!=(unsigned)w || frame_h!=h;
    DefineAndDrawWindow(x,y-caption,w,h,1,0,"",0);
    if (resize) {
        byte *mask=(byte *)frame;
        long bytes=(long)w*(h+caption);
        if (bytes>(long)cmm_frame_pixels*4) ExitProcess();
        for (long i=0;i<bytes;i++) mask[i]=i>=(long)w*caption;
        if (cmm_call(13,100,(addr)mask,0,0)) ExitProcess();
        DrawBar(0,0,w,h,0);
    }
}
// Match the source depths and MSB-first packing of system call 65.
// Clip destination coordinates before reading pixels, retaining source pitch.
static int PutPaletteImage(addr src,int w,int h,int x,int y,int bits,addr palette) {
    if (!src || w<1 || h<1 || w>65535 || h>65535) return 0;
    if (bits==1 || bits==2 || bits==4 || bits==8) {
        if (!palette) return 0;
    } else if (bits!=9 && bits!=15 && bits!=16 && bits!=24 && bits!=32) return 0;
    if (x<=-w || y<=-h || x>=(int)frame_w || y>=frame_h) return 1;
    int storage=bits==9 ? 8 : bits==15 ? 16 : bits;
    long stride=(w*storage+7)/8;
    if (w>(int)frame_w-x) w=(int)frame_w-x;
    if (h>frame_h-y) h=frame_h-y;
    for (int j=y<0 ? -y : 0;j<h;j++) {
        const byte *row=(const byte *)(src+j*stride);
        for (int i=x<0 ? -x : 0;i<w;i++) {
            dword color;
            if (bits<=8) {
                int bit=i*bits;
                unsigned index=(row[bit>>3]>>(8-bits-(bit&7)))&((1<<bits)-1);
                color=((const cmm_packed_dword *)palette)[index];
            } else if (bits==9) color=row[i]*0x10101u;
            else if (bits<=16) {
                unsigned v=((const cmm_packed_word *)row)[i];
                color=(v&31)<<3;
                if (bits==15) color|=((v&0x3e0)<<6)|((v&0x7c00)<<9);
                else color|=((v&0x7e0)<<5)|((v&0xf800)<<8);
            } else {
                const byte *p=row+i*(bits/8);
                color=p[0]|(p[1]<<8)|(p[2]<<16);
            }
            frame[(y+j)*frame_w+x+i]=color&0xffffff;
        }
    }
    cmm_dirty=1;
    return 1;
}
static void PutImage(int x,int y,int w,int h,addr pixels) {
    PutPaletteImage(pixels,w,h,x,y,24,0);
}
static int cmm_draw_icon(int x,int y,unsigned kind,dword bg,dword index) {
    unsigned side=kind ? 18 : 32;
    qword bytes=side*side*4;
    addr base=cmm_icon_region(kind,((qword)index+1)*bytes);
    if (!base) return 0;
    addr src=base+index*bytes;
    if (kind) return PutPaletteImage(src,18,18,x,y,32,0);
    // The 32px set uses zero pixels for the caller's background.
    dword tile[32*32];
    for (unsigned i=0;i<32*32;i++) {
        dword pixel=((const dword *)src)[i];
        tile[i]=pixel ? pixel : bg;
    }
    return PutPaletteImage((addr)tile,32,32,x,y,32,0);
}
static int draw_icon_32(int x,int y,dword bg,dword index) { return cmm_draw_icon(x,y,0,bg,index); }
static int draw_icon_16(int x,int y,dword index) { return cmm_draw_icon(x,y,1,0,index); }
static int draw_icon_16w(int x,int y,dword index) { return cmm_draw_icon(x,y,2,0,index); }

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
