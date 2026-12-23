/* Native port of KolibriOS exif.asm and examples/viev_exif.asm (11.03.16).
 * Original tag dictionaries, colors, toolbar and view order are retained.
 * Every IFD offset is relative to a bounded TIFF view, never a machine address.
 */
#include "raster-image.h"
typedef unsigned char byte;
typedef unsigned uint;
#define EXIF_CLIENT
#include "exif.h"
typedef ExifDirectory Directory;
typedef ExifSpan Span;
enum { W=590, H=516, LIMIT=80, ROWS=47 };
typedef struct { Directory main, exif, gps, interop, maker; Span jpg; } Metadata;
extern long native_call(long,long,long,long,long);
extern __attribute__((visibility("hidden"))) uint frame[];
extern __attribute__((visibility("hidden"))) const uint toolbar[];
extern const byte *glyphs(void);
extern const byte *load_photo(const char *,unsigned long *);
extern const char *choose_photo(int);
extern void present(int,int);
extern int key_event(void), click_event(void);
#define OS(n,a,b,c,d) native_call(n,(long)(a),(long)(b),(long)(c),(long)(d))
static long library;
static int load_library(void) {
    library=OS(10,23,"/LIB/EXIF.K64",0,0);
    if (library<0) return 0;
#define LOAD(name) do { \
    long symbol=OS(10,29,library,#name,0); \
    if (symbol<=0) return 0; \
    name=(__typeof__(name))symbol; \
} while (0)
    LOAD(exif_get_app1);
    LOAD(exif_get_app2);
    LOAD(exif_get_child);
    LOAD(exif_get_tag);
    LOAD(exif_get_tag_id);
    LOAD(exif_get_thumbnail);
#undef LOAD
    return 1;
}
static Span photo;
static Metadata data;
static struct k64_jpeg_thumbnail thumb;
static int page,top;
static const char *status;
static const byte button_x[]={5,30,55,85,110,135,160};
static void box(int x,int y,int w,int h,uint color) {
    for (int j=0;j<h;j++) for (int i=0;i<w;i++) frame[(y+j)*W+x+i]=color;
}
static void text(int x,int y,uint ink,const char *s) {
    const byte *font=glyphs();
    for (;*s && x<=W-6;s++,x+=6) {
        const byte *c=font+9*(byte)*s;
        for (int j=0;j<9;j++) for (int i=0;i<6;i++)
            if (c[j]&(1<<i)) frame[(y+j)*W+x+i]=ink;
    }
}
static void caption(const char *s) {
    int n=0;
    for (const char *p=s;*p;p++) if (*p=='/') s=p+1;
    while (s[n] && n<40) ++n;
    OS(13,35,s,n,0);
}
static void clear(void) {
    if (photo.p) OS(10,49,photo.p,0,0);
    if (thumb.image.pixels) k64_image_resize(0);
    thumb=(struct k64_jpeg_thumbnail){0};
    photo=(Span){0};
    data=(Metadata){0};
    top=page=0;
    status=0;
    caption("Exif viewer");
}
static void open_photo(const char *path) {
    unsigned long bytes=0;
    const byte *p=load_photo(path,&bytes);
    if (!p) { status="Cannot read this file."; return; }
    Span next={p,(uint)bytes,0};
    Metadata parsed;
    if (exif_get_app1(p,&parsed.main,bytes)<0) {
        OS(10,49,p,0,0); status="Not a JPEG file."; return;
    }
    exif_get_child(&parsed.main,&parsed.exif,0x8769);
    exif_get_child(&parsed.main,&parsed.gps,0x8825);
    exif_get_child(&parsed.exif,&parsed.interop,0xa005);
    exif_get_app2(&parsed.main,&parsed.maker);
    exif_get_thumbnail(&parsed.main,&parsed.jpg);
    clear();
    photo=next;
    data=parsed;
    caption(path);
    if (data.jpg.p && k64_jpeg_preview(-1,data.jpg.n,data.jpg.p,&thumb,4096,560*418)) {
        thumb=(struct k64_jpeg_thumbnail){0};
        k64_image_resize(0);
    }
}
static const Directory *second(void) {
    return page==1 ? &data.gps : page==2 ? &data.maker : &data.exif;
}
static void draw_directory(const Directory *d, uint ink, int *row) {
    char line[LIMIT+1];
    for (uint i=0;i<d->count && *row<ROWS;i++,(*row)++) {
        if (*row<0) continue;
        exif_get_tag(d,i+1,line,sizeof line);
        text(8,34+*row*10,ink,line);
    }
}
static void preview(void) {
    static const uint ids[]={0x10f,0x110,0x132};
    char line[LIMIT+1];
    for (int i=0;i<3;i++) {
        if (exif_get_tag_id(&data.main,ids[i],line,sizeof line)) text(8,34+10*i,0xb0,line);
    }
    if (!thumb.image.pixels) { text(8,74,0xb000,"No usable embedded thumbnail."); return; }
    text(8,74,0xb000,"Embedded JPEG thumbnail");
    uint w=thumb.image.width,h=thumb.image.height,step=1;
    while (w>560*step || h>418*step) step++;
    for (uint j=0;j<h;j+=step) for (uint i=0;i<w;i+=step)
        frame[(86+j/step)*W+8+i/step]=thumb.image.pixels[j*w+i];
}
static void draw(void) {
    uint colors[10];
    if (OS(13,120,colors,sizeof colors,0)!=sizeof colors) return;
    box(0,0,W,H,colors[5]);
    for (int i=0;i<7;i++) {
        int x=button_x[i];
        box(x,5,20,20,i==page+3 ? colors[8] : colors[6]);
        for (int j=0;j<16;j++) for (int k=0;k<16;k++)
            frame[(7+j)*W+x+2+k]=toolbar[i*256+j*16+k];
    }
    box(5,31,570,480,0xffffd0);
    text(188,11,colors[8],status ? status :
         "New  Open  Save as     1 EXIF   2 GPS   3 MakerNotes   4 Preview");
    if (!photo.p) text(8,34,0xb000,"Open a JPEG image.");
    else if (!data.main.bytes.p) text(8,34,0xb000,"This JPEG has no valid Exif directory.");
    else if (page==3) preview();
    else {
        int row=-top;
        draw_directory(&data.main,0xb0,&row);
        draw_directory(second(),0xb00000,&row);
        if (!page) draw_directory(&data.interop,0xb00000,&row);
        if (!second()->count && row>=0 && row<ROWS)
            text(8,34+row*10,0xb000,"No information for this group.");
    }
    present(W,H);
}
static void action(int button) {
    status=0;
    if (!button) clear();
    else if (button==1 || button==2) {
        if (button==2 && !photo.p) { status="Open a JPEG image before saving."; return; }
        const char *path=choose_photo(button==2);
        if (!path) return;
        if (button==1) open_photo(path);
        else status=OS(11,0,path,photo.p,photo.n) ? "Cannot save image." : "Image saved.";
    } else if (button>=3 && button<=6) { top=0; page=button-3; }
}
static void viewer(const char *arg) {
    if (*arg) open_photo(arg);
    for (;;) {
        draw();
        long events=OS(15,1|2|8|2048,-1,0,0);
        if (events<0) return;
        if (events&1) {
            int scan=key_event()>>8;
            if (scan==1) return;
            if (scan>=2 && scan<=5) action(scan+1);
            if (scan==0x31) action(0);
            if (scan==0x18) action(1);
            if (scan==0x1f) action(2);
            if (scan==0x150) top++;
            if (scan==0x148) top--;
            if (scan==0x151) top+=ROWS;
            if (scan==0x149) top-=ROWS;
            if (scan==0x147) top=0;
            if (scan==0x14f) top=65536;
        }
        if (events&2) {
            int p=click_event();
            int x=p&65535,y=(uint)p>>16;
            if (y>=5 && y<25) for (int i=0;i<7;i++)
                if (x>=button_x[i] && x<button_x[i]+20) action(i);
        }
        if (events&8) top-=(int)OS(13,50,0,0,0)*3;
        int maximum=(int)data.main.count+(int)second()->count+
            (page==0?(int)data.interop.count:0)+(!second()->count)-ROWS;
        if (top>maximum) top=maximum;
        if (top<0) top=0;
    }
}

void exif_main(const char *arg) {
    clear();
    if (load_library()) viewer(arg);
    else {
        status="Cannot load /LIB/EXIF.K64";
        draw();
        OS(15,1|16,-1,0,0);
    }
    if (library>=0) OS(10,25,library,0,0);
}
