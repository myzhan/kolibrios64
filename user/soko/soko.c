/* Native adaptation of Ivushkin Andrey's programs/games/soko/SOKO.ASM.
 * Read the original LEV sets and 16x240 skin directly from the desktop disk. */
extern long native_call(long,long,long,long,long);
extern long load_bounded(const char *,void *,unsigned long);
extern int key_event(void),click_event(void);
extern void present(int,int);
extern const unsigned char *glyphs(void);
extern void *memset(void *,int,unsigned long);
extern void *memcpy(void *,const void *,unsigned long);
static unsigned char field[65536];
static int width,height,mode,player;
#include "levels.h"
#include "rules.h"

#define DIR "/KOLIBRIOS/GAMES/SOKO/"
enum { BACK=0xaabbcc, INK=0x4e00e7, GREEN=0x107a30, RED=0xac0000,
       MAX_FILE=131072, LEFT=43, TOP=40 };
unsigned *pixels;
static int W,H,page,playing,result,editing,current;
static unsigned char lev_buffer[MAX_FILE],skin[11520];
static char filename[4096],path[4096];
static unsigned used;
static const char *notice;

static void box(int x,int y,int w,int h,unsigned color) {
    for(int j=y;j<y+h && j<H;++j)
        for(int i=x;i<x+w && i<W;++i) pixels[j*W+i]=color;
}
static void label6(int x,int y,const char *s,unsigned color) {
    const unsigned char *font=glyphs();
    for(;*s && x+6<=W && y+9<=H;++s,x+=6) {
        const unsigned char *ch=font+9*(unsigned char)*s;
        for(int j=0;j<9;++j)
            for(int i=0;i<6;++i)
                if(ch[j]&(1<<i)) pixels[(y+j)*W+x+i]=color;
    }
}
static int place(int w,int h) {
    if(w<128) w=128;
    if(w>1024 || h>744) return 0;
    int x=w>874?1024-w:150,y=h>694?744-h:50;
    if(native_call(13,31,w|(h<<16),x|(y<<16),0)<0) return 0;
    W=w; H=h;
    return 1;
}
static void menu(void) {
    box(10,160,300,16,editing?0xe0e0e0:BACK);
    label6(15,164,used?filename+(used>48?used-48:0):editing?"":"or enter a filename",GREEN);
    box(130,180,66,1,0xffffff);
    box(130,181,1,14,0xffffff);
    box(130,194,66,1,0x687888);
    box(195,180,1,14,0x687888);
    label6(135,184,"Open file",GREEN);
    for(int i=0;i<10 && page+i<level_count;++i) {
        int n=page+i;
        char num[]={'0'+n/100%10,'0'+n/10%10,'0'+i,'.',0};
        label6(40,45+i*10,num,INK);
        label6(65,45+i*10,level_name(n),INK);
    }
    label6(40,148,"Choose a level (0-9, PgUp, PgDn)",INK);
    if(notice) label6(10,25,notice,RED);
}
static void tile(int x,int y,int id) {
    static const unsigned char basic[]={15,9,0,0,1,1,5,6};
    static const unsigned char nex[]={2,7,8,3,4,10,10,10,10};
    int img=15;
    if(mode==0xf3 && id>=7 && id<=15) img=nex[id-7];
    else if(mode==0xf2 && id>=8 && id<=11) img=11+id-8;
    else if(id<8) img=basic[id];
    if(img==15) return;
    const unsigned char *p=skin+img*768;
    for(int j=0;j<16;++j)
        for(int i=0;i<16;++i,p+=3)
            pixels[(y+j)*W+x+i]=p[0]|p[1]<<8|p[2]<<16;
}
static void game(void) {
    label6(LEFT,9,level_name(current),INK);
    if(result) label6(W>=300?135:5,25,result==1?"You've completed the level!":"You can't move! Game over...",RED);
    else if(used) label6(LEFT,25,filename,INK);
    for(int i=0;i<width*height;++i) {
        int x=LEFT+(i%width)*16,y=TOP+(i/width)*16;
        tile(x,y,field[i]);
        if(mode==0xf3) {
            if(beams[i]&1) box(x,y+7,16,2,0xe9e25c);
            if(beams[i]&2) box(x+7,y,2,16,0xe9e25c);
        }
    }
}
static void redraw(void) {
    box(0,0,W,H,BACK);
    if(playing) game(); else menu();
    present(W,H);
}
static int standard(void) {
    char file[]=DIR "SOKO-4.LEV";
    unsigned len=0;
    for(int i=4;i<=9;++i) {
        file[sizeof(DIR)-1+5]='0'+i;
        long n=load_bounded(file,lev_buffer+len,MAX_FILE-len);
        if(n>0) len+=n;
    }
    return len && load_levels(lev_buffer,len);
}
static void open_set(void) {
    editing=0; page=0; notice=0;
    if(used) {
        unsigned base=filename[0]=='/'?0:sizeof(DIR)-1;
        if(base+used<sizeof path) {
            memcpy(path,DIR,base);
            memcpy(path+base,filename,used+1);
            long n=load_bounded(path,lev_buffer,MAX_FILE);
            if(n>0 && load_levels(lev_buffer,n)) return;
        }
        notice="Cannot load level set";
        used=0;
        filename[0]=0;
    }
    if(!standard()) { level_count=0; notice="Cannot load standard levels"; }
}
static void select_level(int index) {
    if(index>=level_count) return;
    if(!decode_level(index) || !place(width*16+61,height*16+62)) {
        notice="Cannot display level";
        playing=0;
        return;
    }
    notice=0; playing=1; current=index;
    result=mode==0xf3?lasers():0;
}
static void back(void) {
    playing=result=editing=0;
    place(320,200);
}
static int key(int event) {
    int scan=(event>>8)&127,ch=event&255;
    if(event&0x8000) return 1;
    if(result) { back(); return 1; }
    if(playing) {
        if(scan==0x47) back();
        else if(scan==1) select_level(current);
        else if(scan==0x4b) result=move_player(-1,0);
        else if(scan==0x4d) result=move_player(1,0);
        else if(scan==0x48) result=move_player(0,-1);
        else if(scan==0x50) result=move_player(0,1);
    } else if(editing) {
        if(scan==1) editing=0;
        else if(scan==28) open_set();
        else if(scan==14 && used) filename[--used]=0;
        else if(ch>=32 && ch!=127 && used<sizeof filename-1) {
            filename[used++]=ch; filename[used]=0;
        }
    } else if(scan==1) return 0;
    else if(scan==0x49 && page>=10) page-=10;
    else if(scan==0x51 && page+10<level_count) page+=10;
    else if(ch>='0' && ch<='9') select_level(page+ch-'0');
    else if(ch==' ') editing=1;
    return 1;
}
static void mouse(int pos) {
    if(pos<0) return;
    int x=pos&65535,y=pos>>16;
    if(result) back();
    else if(!playing) {
        if(y>=160 && y<176 && x>=10 && x<310) editing=1;
        else if(y>=180 && y<=194 && x>=130 && x<=195) open_set();
        else if(y>=45 && y<145 && x>=40 && x<310) select_level(page+(y-45)/10);
    }
}
void soko_main(const char *arg) {
    long base=native_call(13,57,1024*744*4,0,0);
    if(base<0 || !place(320,200)) return;
    pixels=(unsigned *)base;
    if(load_bounded(DIR "SKIN.RAW",skin,sizeof skin)!=sizeof skin) {
        notice="Cannot open SKIN.RAW";
    } else {
        while(arg && arg[used] && used<sizeof filename-1) { filename[used]=arg[used]; ++used; }
        filename[used]=0;
        open_set();
    }
    redraw();
    for(;;) {
        long ev=native_call(15,3,-1,0,0);
        if(ev<0 || ((ev&1) && !key(key_event()))) return;
        if(ev&2) mouse(click_event());
        redraw();
    }
}
