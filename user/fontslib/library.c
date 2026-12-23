// Native adaptation of Alexey Teplov's fonts_lib.asm, see LICENSE.txt.
typedef unsigned char Byte;
typedef struct { unsigned w,h,pixels[]; } Surface;
extern long native_call(long,long,long,long,long);
#define OS(n,a,b,c,d) native_call(n,(long)(a),(long)(b),(long)(c),(long)(d))

static const char directory[]="/SYS/FONTS";
static char selected[1024];
static Byte bitmap[256][16];
static int loaded;

static int read_all(long fd,void *data,unsigned length) {
    Byte *p=data;
    while (length) {
        long n=OS(5,fd,p,length,0);
        if (n<=0 || n>length) return -1;
        length-=n;
        p+=n;
    }
    return 0;
}

static int read_font(const char *path,int load) {
    long fd=OS(4,path,0,0,0);
    if (fd<0) return -1;
    unsigned h[4];
    int result=-1;
    if (!read_all(fd,h,sizeof h) && h[0]==0x3130666b && h[1]==(8u<<16|16)
        && h[2]>=sizeof h && h[2]<=0xffffffffu-sizeof bitmap &&
        OS(7,fd,0,2,0)>=(long)h[2]+(long)sizeof bitmap) {
        if (!load) result=0;
        else if (OS(7,fd,h[2],0,0)==h[2]) result=read_all(fd,bitmap,sizeof bitmap);
    }
    OS(6,fd,0,0,0);
    return result;
}

int initialization_font(void) {
    Byte row[1024];
    selected[0]=0;
    long fd=OS(4,directory,0,0,0);
    if (fd<0) return -1;
    while (OS(13,105,fd,row,sizeof row)==sizeof row) {
        if (row[0]&0x10) continue;
        char tmp[1024];
        unsigned pos=0;
        for (;pos<sizeof directory-1;pos++) tmp[pos]=directory[pos];
        tmp[pos++]='/';
        if (row[32]) {
            for (unsigned i=32;i<1016 && row[i];i++) tmp[pos++]=row[i];
        } else {
            for (unsigned i=16;i<24 && row[i]!=' ';i++) tmp[pos++]=row[i];
            tmp[pos++]='.';
            for (unsigned i=24;i<27 && row[i]!=' ';i++) tmp[pos++]=row[i];
        }
        tmp[pos]=0;
        if (pos<=sizeof directory+4 || tmp[pos-4]!='.' || (tmp[pos-3]|32)!='k'
            || (tmp[pos-2]|32)!='s' || (tmp[pos-1]|32)!='f' || read_font(tmp,0)) continue;
        for (unsigned i=0;i<=pos;i++) selected[i]=tmp[i];
        break;
    }
    OS(6,fd,0,0,0);
    return selected[0] ? 0 : -1;
}

int get_font(unsigned size) {
    if (!selected[0] || size!=(8u<<16|16)) return -1;
    loaded=read_font(selected,1)==0;
    return loaded ? 0 : -1;
}

int free_fulder_info(void) { selected[0]=0; return 0; }
int free_font(void) { loaded=0; return 0; }

static void glyph(Surface *s,unsigned x,unsigned y,unsigned ch,const unsigned *palette) {
    for (unsigned r=0;r<16 && y+r<s->h;r++) {
        unsigned *row=s->pixels+(unsigned long)(y+r)*s->w;
        for (unsigned c=0;c<8 && x+c<s->w;c++)
            row[x+c]=palette[(bitmap[ch][r]>>(7-c))&1];
    }
}

int font_draw_on_string(const Byte *str,const unsigned *palette,unsigned xy,Surface *s) {
    if (!loaded || !str || !palette || !s) return -1;
    unsigned x=xy>>16,y=xy&65535;
    while (*str && x<s->w && y<s->h) {
        glyph(s,x,y,*str++,palette);
        x+=8;
    }
    return 0;
}

int show_all_glif(const unsigned *palette,Surface *s) {
    if (!loaded || !palette || !s) return -1;
    for (unsigned i=0;i<256;i++) glyph(s,10+(i%16)*8,20+(i/16)*16,i,palette);
    return 0;
}
