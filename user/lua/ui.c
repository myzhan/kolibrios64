// Shared native window for the interactive shell and Kolibri's base-library
// drawing extensions. Attached processes transfer bytes directly to TERM.
typedef struct { long value,extra; } Input;
extern Input sample_input(int);
extern int blit(unsigned *,int,int);
extern __attribute__((visibility("hidden"))) const unsigned char lua_font[],lua_small_font[];
static unsigned *canvas;
static int width,height,attached,graphic,closed;
static unsigned char text[25][80];
static int row,col;
static int window(int x,int y,int w,int h,const char *name) {
    if(attached || w<128 || h<1 || w>4096 || h>4096 || (long)w*h>4000000) return 0;
    if(canvas && width==w && height==h) return 1;
    long mem=call(10,48,4L*w*h,0,0);
    if(mem<=0) return 0;
    if(call(13,31,w|((long)h<<16),(x&65535)|((long)(y&65535)<<16),0)<0) {
        call(10,49,mem,0,0);return 0;
    }
    if(canvas) call(10,49,canvas,0,0);
    canvas=(unsigned *)mem;
    width=w;height=h;
    call(13,35,name,strlen(name),0);
    call(13,72,1,0,0);
    return 1;
}
static void pixel(int x,int y,unsigned ink) {
    if((unsigned)x<(unsigned)width && (unsigned)y<(unsigned)height) canvas[y*width+x]=ink;
}
static void glyph(int x,int y,unsigned ch,unsigned ink,int small) {
    int h=small?9:16;
    const unsigned char *p=(small?lua_small_font:lua_font)+(ch&255)*h;
    for(int j=0;j<h;j++) for(int i=0;i<(small?6:8);i++) if(p[j]&(1<<i)) pixel(x+i,y+j,ink);
}
static void show_console(void) {
    if(attached || graphic || closed || !window(192,150,640,400,"Lua 5.2.0")) return;
    memset(canvas,0,4*640*400);
    for(int y=0;y<25;y++) for(int x=0;x<80;x++)
        if(text[y][x]) glyph(8*x,16*y,text[y][x],0xc0c0c0,0);
    glyph(8*col,16*row,'_',0xffffff,0);
    blit(canvas,width,height);
}
static int key_in(void) {
    show_console();
    while(!closed) {
        long event=call(15,1|16|2048,-1,0,0);
        if(event<0 || (event&16)) {closed=1;break;}
        if(event&2048) show_console();
        if(event&1) {
            Input key=sample_input(2);
            int scan=key.extra&255;
            if(!scan || scan&128) continue;
            if(scan==1) return 27;
            if(scan==28) return 10;
            if(scan==14) return 8;
            if(key.value) return key.value&255;
        }
    }
    return EOF;
}
static long console_io(int writing,char *data,long len) {
    if(attached) return call(14,writing,data,len,0);
    if(!writing) {
        int c=key_in();
        if(c<0 || c==4 || c==27) {closed=1;return 0;}
        *data=c;return 1;
    }
    for(long i=0;i<len;i++) {
        unsigned char c=data[i];
        if(c=='\r') col=0;
        else if(c=='\b') {if(col) --col;}
        else if(c=='\n') {row++;col=0;}
        else if(c=='\t') col=(col+8)&~7;
        else text[row][col++]=c;
        if(col>=80) {col=0;row++;}
        if(row==25) {
            memmove(text,text[1],24*80);
            memset(text[24],0,80);
            row=24;
        }
    }
    return len;
}
static int finish(int status) {
    if(!attached && !graphic && !closed && (row || col || text[0][0])) {
        int key;
        do key=key_in(); while(key!=EOF && key!=27 && key!=10);
    }
    return status;
}
