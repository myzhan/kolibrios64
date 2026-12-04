typedef unsigned char Byte;
extern long native_call(long,long,long,long,long),clock_ticks(void);
extern int key_event(void),click_event(void),beat_modifiers(void),play_sample(const char *);
extern void present(int,int);
extern const Byte *glyphs(void);
#define OS(n,a,b,c,d) native_call(n,(long)(a),(long)(b),(long)(c),(long)(d))
enum {BW=330,BH=176};
static unsigned *const surface=(unsigned *)0x100600000UL;
static struct Button {int x,y,w,h;} buttons[201];
static int button,pending_key;
static unsigned strlen(const char *s){unsigned n=0;while(s[n])++n;return n;}
static void _ksys_draw_bar(int x,int y,int w,int h,unsigned c) {
    for(int j=y<0?0:y;j<y+h && j<BH;++j)for(int i=x<0?0:x;i<x+w && i<BW;++i)surface[j*BW+i]=c&0xffffff;
}
static void showRectangle(int x,int y,int w,int h,unsigned c) {
    _ksys_draw_bar(x,y,w,1,c);_ksys_draw_bar(x,y+h-1,w,1,c);
    _ksys_draw_bar(x,y,1,h,c);_ksys_draw_bar(x+w-1,y,1,h,c);
}
static void _ksys_make_button(int x,int y,int w,int h,unsigned id,unsigned c) {
    int hidden=id&0x40000000;
    id&=255;
    if(id>200)return;
    buttons[id]=(struct Button){x,y,++w,++h};
    if(!hidden) {_ksys_draw_bar(x,y,w,h,c);showRectangle(x,y,w,h,0x9a9a9a);}
}
static void deleteButton(unsigned id){if(id<=200)buttons[id].w=0;}
static void showButton(int x,int y,int w,int h,unsigned style,unsigned id,unsigned c) {
    _ksys_make_button(x,y,w-1,h-1,id|(style<<24),c);
}
static void letters(int x,int y,const char *s,unsigned n,unsigned c,int scale) {
    const Byte *font=glyphs();
    while(n-- && *s) {
        const Byte *g=font+16*(Byte)*s++;
        for(int j=0;j<16;++j)for(int i=0;i<8;++i)
            if(g[j]&(128>>i))_ksys_draw_bar(x+i*scale,y+j*scale,scale,scale,c);
        x+=8*scale;
    }
}
static void _ksys_write_text(int x,int y,unsigned ink,const char *s,int n) {
    letters(x,y,s,n?n:strlen(s),ink,1);
}
static void showNumber(int x,int y,unsigned format,unsigned style,unsigned ink,unsigned v) {
    char number[12];int i=11;number[i]=0;
    do {number[--i]='0'+v%10;v/=10;}while(v);
    letters(x,y,number+i,11-i,ink,(style&15)?(style&15):1);
}
static int _ksys_get_key(void){return pending_key<<8;}
static int _ksys_get_button_id(void){return button;}
static int getControlKeysOnAKeyboard(void){return beat_modifiers()&12;}
static int wait_ui(long timeout) {
    present(BW,BH);
    long ev=OS(15,3,timeout,0,0);
    if(ev&1) {
        int k=key_event(),scan=k>>8;
        if(scan&128)return 0;
        pending_key=scan==1?27:k&255;
        if(scan==0x14b || scan==0x14d) {
            pending_key=scan==0x14b?0xb0:0xb3;
            if(getControlKeysOnAKeyboard())pending_key-=0x60;
        }
        return EVENT_KEY;
    }
    if(ev&2) {
        int pos=click_event();
        if(pos>=0)for(int id=1;id<=200;++id) {
            struct Button b=buttons[id];int x=pos&65535,y=pos>>16;
            if(x>=b.x && x<b.x+b.w && y>=b.y && y<b.y+b.h){button=id;return EVENT_BUTTON;}
        }
    }
    return 0;
}
