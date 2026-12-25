// Port of other/outdated/bgitest/{bgitest.asm,bgifont.inc}, Ivushkin
// Andrey aka Willow (2004-2005). The original fonts are external CHR files.
#include "libgfx.h"
typedef unsigned char Byte;
typedef struct { long result; unsigned long second; } Reply;
extern Reply native_call(long,long,long,long,long,long);
extern void rotation(float radians,float *cosine,float *sine);
#define CALL(n,a,b,c,d,e) native_call(n,a,(long)(b),(long)(c),(long)(d),(long)(e))
#define OS(n,a,b,c,d) CALL(n,a,b,c,d,0).result
enum { W=710,H=480,X=340,Y=240,FONTS=11,KEY=1,CLOSE=16,REDRAW=2048 };
#define METHOD(name) static __typeof__(&gfx_##name) name
METHOD(open);
METHOD(close);
METHOD(bind);
METHOD(pen_color);
METHOD(brush_color);
METHOD(line);
METHOD(move_to);
METHOD(line_to);
METHOD(fillrect);
static Gfx *ctx;
static unsigned *frame;

typedef struct {
    const Byte *data,*offsets,*widths,*vectors;
    unsigned count,first,height,size,id;
    char path[20];
} Font;
static Font fonts[FONTS];
// IDs 4..E follow load order, without holes when CHR files are missing.
static int current,page,loaded,selection[FONTS];
static int angle,sx,sy,bold,italic,horizontal,vertical;
static unsigned word(const Byte *s) { return s[0]+256*s[1]; }

// BGIfont_Prepare. Keep the data in its original allocation and validate
// each glyph's interval, including the last glyph which ends at EOF.
static int prepare(Font *f,const Byte *data,unsigned long length) {
    if(length<16 || length>131072 || word(data)!=0x4b50 || word(data+2)!=0x0808) return 0;
    unsigned at=4;
    while(at<length && at<256 && data[at]!=26) at++;
    if(at==256 || ++at+8>length) return 0;
    unsigned head=word(data+at),size=word(data+at+6);
    if(head<at+8 || size<16 || head+size>length) return 0;
    for(int i=0;i<4;i++) if(data[at+2+i]!=f->path[11+i]) return 0;
    const Byte *p=data+head;
    if(*p!='+') return 0;
    unsigned count=word(p+1),offset=word(p+5);
    if(!count || count+p[4]>256 || offset<16+count*3 || offset>size) return 0;
    f->first=p[4]; f->height=p[8]; f->count=count;
    f->offsets=p+16;
    f->widths=f->offsets+2*count;
    f->vectors=p+offset;
    f->size=size-offset;
    unsigned previous=0;
    for(unsigned i=0;i<count;i++) {
        unsigned pos=word(f->offsets+2*i);
        if(pos>f->size || (pos&1) || pos<previous) return 0;
        // CHR glyphs end in a pen advance and a stop word. Do not allow
        // a bad offset to consume strokes from the following glyph.
        unsigned end=i+1<count?word(f->offsets+2*i+2):f->size;
        if(end>f->size || end<pos+4 || (end&1)) return 0;
        unsigned stop=pos;
        while(stop<end && (word(f->vectors+stop)&0x8080)) stop+=2;
        if(stop==pos || stop==end) return 0;
        previous=pos;
    }
    f->data=data;
    return 1;
}
static void init_fonts(void) {
    // Original _FI order, followed by the extra BOLD.CHR from FONTS.
    const char *names="LCOMEUROGOTHLITTTRIPSCRISMALTSCRSANSSIMPBOLD";
    for(unsigned i=0;i<FONTS;i++) {
        Font *f=fonts+i;
        for(int k=0;k<20;k++) f->path[k]="/SYS/FONTS/xxxx.CHR"[k];
        for(int k=0;k<4;k++) f->path[11+k]=*names++;
        Reply file=CALL(10,51,f->path,0,0,0);
        if(file.result<=0) continue;
        if(prepare(f,(Byte*)file.result,file.second)) {
            f->id=loaded+4;
            selection[loaded++]=i;
        }
        else (void)OS(10,49,file.result,0,0);
    }
}
static int glyph(const Font *f,Byte c) {
    unsigned index=c-f->first;
    return index<f->count?index:0;
}
static int signed7(Byte c) { return ((c&127)^64)-64; }
// x87 FISTP with the default round-to-nearest-even mode.
static int nearest(float x) {
    int i=(int)x;
    float fraction=x-i;
    if(fraction>0.5f || (fraction==0.5f && (i&1))) i++;
    if(fraction< -0.5f || (fraction== -0.5f && (i&1))) i--;
    return i;
}
// bgifont.inc transforms the alignment displacement and each local vector
// separately. Scale/shear are rounded before rotation, including advances.
static Point transform(int x,int y,int free_text,float cosine,float sine) {
    if(!free_text) return (Point){(x*3+2)>>2,-((y*3+2)>>2)};
    int rx=nearest((x+(italic?y*0.4f:0))*(sx*0.05f));
    int ry=nearest(-y*(sy*0.05f));
    return (Point){nearest(rx*cosine-ry*sine),nearest(ry*cosine+rx*sine)};
}
static void text(const Font *f,const char *s,int x,int y,unsigned color,int free_text) {
    if(!f->data) return;
    float cosine=1,sine=0;
    if(free_text && angle) rotation(angle*0.017453f,&cosine,&sine);
    int width=0;
    for(const char *p=s;*p;p++) width+=f->widths[glyph(f,*p)];
    int hx=free_text?horizontal:page==0?0:2,vy=free_text?vertical:0;
    int left=hx==1?width:hx==2?width/2:0;
    int top=vy==1?f->height:vy==2?f->height/2:0;
    Point shift=transform(left,top,free_text,cosine,sine);
    x-=shift.x;
    y-=shift.y;
    pen_color(ctx,color);
    for(;*s;s++) {
        unsigned i=glyph(f,*s);
        unsigned start=word(f->offsets+i*2);
        unsigned end=i+1<f->count?word(f->offsets+i*2+2):f->size;
        int px=x,py=y;
        for(unsigned pos=start;pos+1<end;pos+=2) {
            const Byte *v=f->vectors+pos;
            unsigned op=word(v)&0x8080;
            if(!op) break;
            Point offset=transform(signed7(v[0]),signed7(v[1]),free_text,cosine,sine);
            int tx=x+offset.x,ty=y+offset.y;
            if(op==0x8080) {
                if(free_text && bold) line(ctx,px+1,py,tx+1,ty);
                move_to(ctx,px,py);
                line_to(ctx,tx,ty);
            }
            px=tx; py=ty;
        }
        x=px; y=py;
    }
}
static void pixel_text(const char *s,int x,int y,unsigned color) {
    (void)OS(13,159,(x<<16)|y,0x90000000U|color,s);
}
static void help_text(void) {
    const char *p="HOT KEYS:\0Space - font list/this message/demo;\0"
        "<-> arrows - rotate text string;\0V - toggle vertical alignment;\0"
        "H - toggle horizontal alignment;\0[,] - scale on X axis;\0"
        "A,Z - scale on Y axis;\0B,I - toggle bold & italic mode;\0"
        "R - reset font options;\0F1..F11 - select font;\0Esc - close demo :-(\0";
    for(int i=0;*p;i++) {
        if(loaded) text(fonts+selection[0],p,X,60+40*i,0x4ba010,0);
        else pixel_text(p,X-80,60+40*i,0x4ba010);
        while(*p++) {}
    }
}
static void display(void) {
    brush_color(ctx,0x261212);
    fillrect(ctx,0,0,W-1,H-1);
    if(!page) {
        for(int i=0;i<FONTS;i++) {
            Font *f=fonts+i;
            text(f,f->path,250,55+38*i+18,0xb800e7,0);
        }
    } else if(page==1) {
        if(loaded) help_text();
    } else if(page==2 && loaded) {
        pen_color(ctx,0x4b331a);
        line(ctx,30,Y,2*X-30,Y);
        line(ctx,X,30,X,2*Y-30);
        text(fonts+current,"This is a Sample text!",X,Y,0xb800e7,1);
    }
    CALL(13,154,frame,(W<<16)|H,0,32);
    // Raster text draws directly into the client, after presenting the frame.
    if(page==1 && !loaded) help_text();
    if(!page) {
        pixel_text("Font name",10,30,0x6e00f7);
        pixel_text("Status",95,30,0x6e00f7);
        pixel_text("ID",180,30,0x6e00f7);
        pixel_text("Filename",265,30,0x6e00f7);
        for(int i=0;i<FONTS;i++) {
            int y=55+38*i;
            Font *f=fonts+i;
            char name[5],id[9];
            for(int k=0;k<4;k++) name[k]=f->path[11+k];
            name[4]=0;
            id[0]="0123456789ABCDEF"[f->id];
            for(int k=1;k<8;k++) id[k]='0';
            id[8]=0;
            pixel_text(name,20,y,0x777fac);
            pixel_text(f->data?"loaded":"not found",90,y,f->data?0x00f000:0xf00010);
            pixel_text(id,170,y,0xffffff);
            if(!f->data) pixel_text(f->path,250,y,0xb800e7);
        }
    }
    if(!loaded && page!=1) {
        pixel_text("Sorry, no vector font *.CHR found.",420,180,0xff0000);
        pixel_text("Check /SYS/FONTS and restart.",420,205,0xff0000);
    }
    char title[29];
    for(int i=0;i<29;i++) title[i]="BGIFONT.INC demo - FONT font"[i];
    if(page==2 && loaded) for(int i=0;i<4;i++) title[19+i]=fonts[current].path[11+i];
    (void)OS(13,35,title,page==2 && loaded?28:16,0);
}
static void reset(void) {
    current=selection[0];
    angle=bold=italic=0;
    sx=sy=20;
    horizontal=vertical=2;
}
static void keypress(int key,int scan) {
    if(key==' ') { page=(page+1)%3; return; }
    if(page!=2 || !loaded) return;
    if(scan==0x14b) angle=(angle-5)%360;
    if(scan==0x14d) angle=(angle+5)%360;
    int slot=-1;
    if(scan>=0x3b && scan<=0x44) slot=scan-0x3b;
    if(scan==0x57) slot=10;
    if(key>='1' && key<='9') slot=key-'1';
    if(key=='0') slot=9;
    if(slot>=0 && slot<loaded) current=selection[slot];
    if(key=='r') reset();
    if(key=='b') bold^=1;
    if(key=='i') italic^=1;
    if(key=='h') horizontal=(horizontal+1)%3;
    if(key=='v') vertical=(vertical+1)%3;
    if(key=='[' && sx>-180) sx-=3;
    if(key==']' && sx<180) sx+=3;
    if(key=='z' && sy>-180) sy-=3;
    if(key=='a' && sy<180) sy+=3;
}
int demo_main(void) {
    long h=OS(10,23,"/LIB/LIBGFX.K64",0,0);
    if(h<=0) return 1;
#define RESOLVE(fn) fn=(void*)OS(10,29,h,"gfx_"#fn,0);if((long)fn<=0)return 1
    RESOLVE(open);
    RESOLVE(close);
    RESOLVE(bind);
    RESOLVE(pen_color);
    RESOLVE(brush_color);
    RESOLVE(line);
    RESOLVE(move_to);
    RESOLVE(line_to);
    RESOLVE(fillrect);
    frame=(void*)OS(10,48,W*H*4,0,0);
    ctx=open(1);
    if((long)frame<=0 || !ctx || !bind(ctx,frame,W,H)) return 1;
    init_fonts();
    reset();
    (void)OS(13,72,1,0,0);
    if(OS(13,31,W|(H<<16),10|(100<<16),0)<0) return 1;
    unsigned long deadline=CALL(13,164,0,0,0,0).second+300;
    for(;;) {
        display();
        long delay=-1;
        if(deadline) {
            delay=deadline-CALL(13,164,0,0,0,0).second;
            if(delay<=0) { page=1; deadline=0; continue; }
        }
        Reply ev=CALL(15,KEY|REDRAW|CLOSE,delay,0,0,0);
        if(ev.result<0 || ev.result&CLOSE) break;
        if(!ev.result && deadline) { page=1; deadline=0; }
        if(ev.result&KEY) {
            Reply key=CALL(2,0,0,0,0,0);
            if(key.second==1 || key.result==27) break;
            if(key.second&0x80) continue;
            if((Byte)key.result==' ') deadline=0;
            keypress((Byte)key.result,key.second);
        }
    }
    close(ctx);
    (void)OS(10,25,h,0,0);
    return 0;
}
