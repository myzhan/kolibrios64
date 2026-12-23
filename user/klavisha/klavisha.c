// Adapted from Dron2004 and Mario79's programs/games/klavisha/klavisha.asm.
#include "lesson.h"
extern long native_call(long,long,long,long,long),clock_ticks(void);
extern int key_event(void),click_event(void);
extern long load_packed_file(const char *,void *);
extern const Byte *glyphs(void);
extern void present(int,int);
enum { W=780,H=556,BG=0xcccccc,RED=0xaa0000,GREEN=0x00aa00,GRAY=0x777777 };
static const Byte *large,*mark;
static Byte loaded[512*1024];
unsigned *pixels;

static void rect(int x,int y,int w,int h,unsigned color) {
    for(int j=0;j<h;j++) for(int i=0;i<w;i++) pixels[W*(y+j)+x+i]=color;
}
static void small_text(int x,int y,const char *s,unsigned color) {
    const Byte *font=glyphs();
    for(;*s;s++,x+=6) {
        const Byte *p=font+9*(Byte)*s;
        for(int j=0;j<9;j++) for(int i=0;i<6;i++)
            if(p[j]&(1<<i)) pixels[W*(y+j)+x+i]=color;
    }
}
static void bitmap(int x,int y,const Byte *p,int w,int h,unsigned color) {
    for(int j=0;j<h;j++,p+=w/8)
        for(int i=0;i<w;i++)
            if(p[i/8]&(128>>(i%8))) pixels[W*(y+j)+x+i]=color;
}
static void digits(char *s,unsigned n) {
    for(int i=3;i>=0;i--) { s[i]='0'+n%10; n/=10; }
}
static void draw(void) {
    rect(0,0,W,H,BG);
    bitmap(12,12,mark,32,12,GREEN);
    char n[5];
    n[4]=0;
    small_text(60,15,"ОШИБОК:",RED);
    digits(n,mistakes);
    small_text(105,15,n,RED);
    small_text(140,15,"СТРОКА        ИЗ",GREEN);
    digits(n,current_line);
    small_text(195,15,n,GREEN);
    digits(n,total_lines);
    small_text(252,15,n,GREEN);
    rect(295,8,145,18,0x99cc99);
    rect(450,8,145,18,0xcc9999);
    rect(605,8,145,18,0xdd7777);
    small_text(310,14,"Следующее упражнение",0);
    small_text(465,14,"Повторить упражнение",0);
    small_text(626,14,"Начать курс заново",0);

    char result[]="Упражнение завершено!\0Средняя скорость набора: 0000 зн./мин.\376";
    const Byte *p=line_start;
    if(complete) {
        char *count=result+sizeof("Упражнение завершено!")+sizeof("Средняя скорость набора: ")-1;
        digits(count,speed);
        if(*count=='0') *count=' ';
        p=(const Byte *)result;
    }
    int x=18,y=40;
    while(*p!=LESSON_END && y+32<=H) {
        if(!*p) { x=18; y+=33; }
        else if(x+40<=W) {
            unsigned color=complete?GREEN:p<cursor?GRAY:p==cursor?RED:0;
            bitmap(x,y,large+64*(*p),16,32,color);
            x+=18;
        }
        p++;
    }
    present(W,H);
}
static const Byte *load(const char *arg,const Byte *demo) {
    if(!arg || !*arg) return demo;
    char path[4096]="/KOLIBRIOS/GAMES/KLAVISHA/";
    if(*arg!='/') {
        unsigned i=sizeof("/KOLIBRIOS/GAMES/KLAVISHA/")-1;
        while(*arg && i<sizeof path-1) path[i++]=*arg++;
        if(*arg) return demo;
        path[i]=0;
        arg=path;
    }
    long n=load_packed_file(arg,loaded);
    return valid_course(loaded,n)?loaded:demo;
}
void tutor(const char *arg,const Byte *font16,const Byte *logo,const Byte *demo) {
    long base=native_call(13,57,W*H*4,0,0);
    if(base<0) return;
    pixels=(unsigned *)base;
    large=font16;
    mark=logo;
    course=load(arg,demo);
    begin_lesson(course);
    draw();
    for(;;) {
        long ev=native_call(15,3,-1,0,0);
        if(ev<0) return;
        int changed=0;
        if(ev&1) {
            int key=key_event(),scan=(key>>8)&255;
            if(scan==1) return;
            if(!(scan&128)) changed=type_key(scan==28?13:key&255,clock_ticks());
        }
        if(ev&2) {
            int click=click_event(),x=click&65535,y=click>>16;
            if(y>=8 && y<26 && x>=295 && x<750 && (x-295)%155<145) {
                if(x<450) next_lesson();
                else begin_lesson(x<605?lesson:course);
                changed=1;
            }
        }
        if(changed) draw();
    }
}
