// UTF-8 specimen viewer for KolibriOS TRUETYPE.K64.
#define TT_CLIENT
#include "truetype.h"
extern long native_call(long,long,long,long,long);
extern __attribute__((visibility("hidden"))) unsigned frame[];
extern __attribute__((visibility("hidden"))) const unsigned short keyboard_chars[];
extern const Byte *glyphs(void),*load_font(const char *,unsigned long *);
extern const char *choose_font(void);
extern void present(int,int);
extern int key_event(void),click_event(void);
#define OS(n,a,b,c,d) native_call(n,(long)(a),(long)(b),(long)(c),(long)(d))
enum { W=720,H=490,ILL=0x005a9b,INK=0x1c3041,PAPER=0xffffff,TOOLS=0xe3e9ee };
static const char istok[]="/FONTS/ISTOKWEB.TTF",droid[]="/FONTS/DROIDSANSMONO.TTF";
static TTFont face;
static const Byte *source;
static const char *message;
static long library;
static int size,edited,length;
static char sample[96];
static const char title[]="TrueType viewer";
static const char example[]="KolibriOS 64";
static int resolve(void) {
    library=OS(10,23,"/LIB/TRUETYPE.K64",0,0);
    if (library<0) return 0;
#define LOAD(name) do { \
    long symbol=OS(10,29,library,#name,0); \
    if (symbol<=0) return 0; \
    name=(__typeof__(name))symbol; \
} while (0)
    LOAD(START);
    LOAD(version);
    LOAD(version_min);
    LOAD(truetype);
    LOAD(get_length);
    LOAD(get_width);
    LOAD(text_out);
    LOAD(text_out_mem);
    LOAD(init_font);
    LOAD(free_picture);
#undef LOAD
    return START() && version()==1 && version_min()==0;
}
static void caption(const char *s) {
    int n=0;
    for (const char *p=s;*p;p++) if (*p=='/') s=p+1;
    while (s[n] && n<60) n++;
    OS(13,35,s,n,0);
}
static void open_file(const char *path) {
    if (!path) return;
    unsigned long bytes=0;
    const Byte *p=load_font(path,&bytes);
    if (!p) {message="Unable to open font";return;}
    TTFont next;
    if (!init_font(&next,p,bytes)) {
        OS(10,49,p,0,0);
        message="Invalid or unsupported font";
        return;
    }
    if (source) OS(10,49,source,0,0);
    source=p;
    face=next;
    caption(path);
    message=0;
}
static void box(int x,int y,int w,int h,unsigned color) {
    for (int r=y;r<y+h;r++) for (int c=x;c<x+w;c++) frame[r*W+c]=color;
}
static void small(int x,int y,const char *s,unsigned color) {
    const Byte *f=glyphs();
    for (;*s && x<=W-6;s++,x+=6) {
        const Byte *ch=f+(Byte)*s*9;
        for (int j=0;j<9;j++) for (int i=0;i<6;i++)
            if (ch[j]&(1<<i)) frame[(y+j)*W+x+i]=color;
    }
}
static void number(int x,int y,int n) {
    char buf[12];
    int k=11;
    buf[k]=0;
    do {buf[--k]='0'+n%10;n/=10;} while(n);
    small(x,y,buf+k,ILL);
}
static void line(int x,int y,int h,const char *s,unsigned ink) {
    char copy[192];
    // Keep the complete alphabet visible for fonts with wider advances.
    if (ink==INK) while (h>12 && get_width(s,&face,h)>W-x-16) h-=2;
    int bytes=get_length(s,&face,h,W-x-16);
    if (bytes<0 || bytes>=(int)sizeof copy) return;
    for (int i=0;i<bytes;i++) copy[i]=s[i];
    copy[bytes]=0;
    TTPicture *pic=text_out_mem(copy,&face,h,ink,PAPER);
    if (!pic) {message="Glyph rendering failed";return;}
    for (int j=0;j<h;j++) for (int i=0;i<pic->width;i++) {
        Byte *p=pic->bgr+3*(j*pic->width+i);
        frame[(y+j)*W+x+i]=p[0]|p[1]<<8|p[2]<<16;
    }
    free_picture(pic);
}
static const int left[]={10,92,206,362,410,540},width[]={74,106,144,40,40,164};
static void button(int i,const char *s) {
    box(left[i],6,width[i],24,0x9aaebd);
    box(left[i]+1,7,width[i]-2,22,PAPER);
    small(left[i]+8,14,s,INK);
}
static void draw(void) {
    box(0,0,W,H,PAPER);
    box(0,0,W,36,TOOLS);
    button(0,"Open (F3)");
    button(1,"Istok Web (F1)");
    button(2,"Droid Sans Mono (F2)");
    button(3,"A-");
    button(4,"A+");
    button(5,"Reset sample (Enter)");
    number(465,14,size);
    small(488,14,"px",INK);
    box(0,462,W,28,TOOLS);
    if (source) {
        const char *s=edited?sample:example;
        line(18,39,size,s,ILL);
        box(18,150,W-36,1,TOOLS);
        line(18,159,44,"ABCDEFGHIJKLMNOPQRSTUVWXYZ",INK);
        line(18,206,44,"abcdefghijklmnopqrstuvwxyz",INK);
        line(18,257,42,"0123456789   !? @ # $ % & * ( )",INK);
        line(18,311,38,"АБВГДЕЁЖЗИЙКЛМНОПРСТУФХЦЧШЩЪЫЬЭЮЯ",INK);
        line(18,357,38,"абвгдеёжзийклмнопрстуфхцчшщъыьэюя",INK);
        box(18,407,W-36,1,TOOLS);
        int pixels=get_width(s,&face,size);
        if (pixels>=0) {
            small(556,472,"Sample width",INK);
            number(640,472,pixels);
            small(682,472,"px",INK);
        }
    }
    small(14,472,message?message:"Type to preview   Up / Down to resize   Esc to close",message?0xb00000:INK);
    present(W,H);
    if (source) text_out("The quick brown fox jumps over the lazy dog.",&face,32,ILL,PAPER,18,418);
}
static void action(int i) {
    if (i==0) open_file(choose_font());
    if (i==1) open_file(istok);
    if (i==2) open_file(droid);
    if (i==3 && size>12) size-=4;
    if (i==4 && size<108) size+=4;
    if (i==5) {size=64;edited=length=0;sample[0]=0;message=0;}
}
static void type_char(unsigned ch) {
    if (ch<32 || ch==127) return;
    unsigned cp=ch<128?ch:keyboard_chars[ch-128];
    int bytes=cp<128?1:cp<2048?2:3;
    if (length+bytes>=(int)sizeof sample) return;
    if (bytes==3) sample[length++]=0xe0|(cp>>12);
    if (bytes>=2) sample[length++]=(bytes==2?0xc0:0x80)|((cp>>6)&63);
    sample[length++]=bytes==1?cp:0x80|(cp&63);
    sample[length]=0;
    edited=1;
}
static void run(void) {
    for (;;) {
        draw();
        long e=OS(15,1|2|16|2048,-1,0,0);
        if (e<0 || e&16) return;
        if (e&1) {
            unsigned key=key_event(),scan=key>>8,ch=key&255;
            if (scan==1) return;
            if (scan==0x3b || scan==0x3c) action(scan-0x3a);
            else if (scan==0x3d) action(0);
            else if (scan==0x148 || scan==0x150) action(scan==0x148?4:3);
            else if (scan==0x1c) action(5);
            else if (scan==14 && length) {
                while (--length>0 && (sample[length]&0xc0)==0x80) {}
                sample[length]=0;
            } else type_char(ch);
        }
        if (e&2) {
            unsigned p=click_event(),x=p&65535,y=p>>16;
            if (y>=6 && y<30) for (int i=0;i<6;i++)
                if (x-(unsigned)left[i]<(unsigned)width[i]) action(i);
        }
    }
}
void viewer_main(const char *arg) {
    size=64;
    caption(title);
    if (!resolve()) {
        message="Cannot load /LIB/TRUETYPE.K64";
        draw();
        OS(15,1|16,-1,0,0);
    } else {
        open_file(*arg?arg:istok);
        run();
        if (source) OS(10,49,source,0,0);
    }
    if (library>=0) OS(10,25,library,0,0);
}
