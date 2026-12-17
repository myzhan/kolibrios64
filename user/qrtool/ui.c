/* Native port of QR Tool 0.2b by Rustem Gimadutdinov (rgimad), GPLv2.
 * See programs/media/qr_tool/qr_tool.c for the original layout. */
enum { W=650, H=296, COLS=41, ROWS=8, MAX_TEXT=2047, X=284, Y=104 };
extern long native_call(long,long,long,long,long), qr_pointer(void), qr_paste(char *,long);
extern long qr_recognize(const char *,char *);
extern const char *qr_choose(void);
extern void present(int,int);
extern int key_event(void);
extern const unsigned char *glyphs(void);
extern __attribute__((visibility("hidden"))) unsigned frame[],qr_preview[];
#define OS(n,a,b,c,d) native_call(n,(long)(a),(long)(b),(long)(c),(long)(d))

static char qr_text[MAX_TEXT+1],qr_clip[MAX_TEXT+1];
static int length,cursor,anchor,scroll,mods,dragging,has_image;
static unsigned short lines[MAX_TEXT+2];
static int count,editing;
static unsigned theme[10];
static int earlier(void) { return cursor<anchor?cursor:anchor; }
static int later(void) { return cursor>anchor?cursor:anchor; }
static void rect(int x,int y,int w,int h,unsigned color) {
    for (int j=0;j<h;j++)
        for (int i=0;i<w;i++) frame[(y+j)*W+x+i]=color;
}
static void glyph(int x,int y,unsigned char c,unsigned ink) {
    const unsigned char *bits=glyphs()+16*c;
    for (int j=0;j<16;j++)
        for (int i=0;i<8;i++) if (bits[j]&(128>>i)) frame[(y+j)*W+x+i]=ink;
}
static void qr_label(int x,int y,const char *s,unsigned ink) {
    for (;*s;s++,x+=8) glyph(x,y,*s,ink);
}
static void layout(void) {
    count=1;
    lines[0]=0;
    for (int i=0;i<length;i++)
        if (qr_text[i]=='\n' || (i-lines[count-1]+1==COLS && qr_text[i+1]!='\n'))
            lines[count++]=i+1;
    lines[count]=length;
}
static int row_of(int pos) {
    int row=0;
    while (row+1<count && lines[row+1]<=pos) row++;
    return row;
}
static int index_at(int row,int col) {
    if (row<0) return 0;
    if (row>=count) return length;
    int end=lines[row+1];
    if (row+1<count) end--;
    int pos=lines[row]+col;
    return pos>end?end:pos;
}
static void follow(void) {
    int row=row_of(cursor);
    if (scroll>row) scroll=row;
    if (row>=scroll+ROWS) scroll=row-ROWS+1;
}
static void refresh(void) {
    OS(13,120,theme,sizeof theme,0);
    rect(0,0,W,H,theme[5]);
    if (has_image) {
        for (int j=0;j<256;j++)
            for (int i=0;i<256;i++) frame[(j+10)*W+i+10]=qr_preview[j*256+i];
    } else rect(10,10,256,256,0x919191);
    rect(280,10,100,30,theme[2]);
    rect(281,11,98,28,theme[6]);
    qr_label(292,17,"Open image",theme[7]);
    qr_label(280,50,"Recognition results below.",theme[8]);
    qr_label(280,70,"Selection & Ctrl+C available.",theme[8]);
    rect(280,100,340,150,0x919191);
    rect(281,101,338,148,0xffffff);
    int row=row_of(cursor);
    for (int r=scroll;r<count && r<scroll+ROWS;r++) {
        int y=Y+16*(r-scroll);
        for (int i=lines[r];i<lines[r+1];i++) {
            int x=X+8*(i-lines[r]);
            int selected=i>=earlier() && i<later();
            if (selected) rect(x,y,8,16,0x365672);
            if (qr_text[i]!='\n') glyph(x,y,qr_text[i],selected?0xffffff:0);
        }
        if (editing && r==row && cursor==anchor) rect(X+8*(cursor-lines[r]),y,1,16,0);
    }
    present(W,H);
}
static void replace(const char *s,int n) {
    int a=earlier(),b=later();
    if (n>MAX_TEXT-length+(b-a)) n=MAX_TEXT-length+(b-a);
    int delta=n-(b-a);
    if (delta>0) for (int j=length;j>=b;j--) qr_text[j+delta]=qr_text[j];
    if (delta<0) for (int j=b;j<=length;j++) qr_text[j+delta]=qr_text[j];
    for (int j=0;j<n;j++) qr_text[a+j]=s[j];
    length+=delta;
    anchor=cursor=a+n;
    layout();
}
static int normalize(char *buf,int n) {
    int j=0;
    for (int i=0;i<n;i++) {
        char c=buf[i];
        if (c=='\r') {
            if (i+1<n && buf[i+1]=='\n') i++;
            c='\n';
        }
        buf[j++]=c;
    }
    buf[j]=0;
    return j;
}
static void load_image(const char *path) {
    if (!path) return;
    long n=qr_recognize(path,qr_text);
    has_image=n>=0;
    if (has_image) length=normalize(qr_text,n);
    else {
        const char *s=n==-2?"Not enough memory":"Cannot open image";
        length=0;
        do { qr_text[length]=s[length]; } while (s[length++]);
        length--;
    }
    scroll=anchor=cursor=dragging=editing=0;
    layout();
}
static void choose(void) {
    mods=dragging=0;
    load_image(qr_choose());
}
static void key(int k) {
    int sc=k>>8,code=sc&~128;
    int bit=code==42?1:code==54?2:code==29?4:code==285?8:0;
    if (sc&128) { mods&=~bit; return; }
    if (bit) { mods|=bit; return; }
    if (sc==61 || ((mods&12) && sc==24)) { choose(); return; }
    editing=1;
    if (mods&12) {
        if (sc==30) { anchor=0; cursor=length; }
        if ((sc==46 || sc==45) && cursor!=anchor) {
            if (OS(13,6,qr_text+earlier(),later()-earlier(),0)>=0 && sc==45) replace(0,0);
        }
        if (sc==47) {
            long items=OS(13,4,0,0,0);
            long n=items>0?qr_paste(qr_clip,items-1):-1;
            if (n>0 && n<=MAX_TEXT) replace(qr_clip,normalize(qr_clip,n));
        }
        if (sc==0x147 || sc==0x14f) {
            cursor=sc==0x147?0:length;
            if (!(mods&3)) anchor=cursor;
        }
    } else if (sc==14 || sc==0x153) {
        if (cursor==anchor) {
            if (sc==14 && cursor>0) anchor--;
            if (sc==0x153 && cursor<length) anchor++;
        }
        replace(0,0);
    } else if (sc>=0x147 && sc<=0x151) {
        int row=row_of(cursor),col=cursor-lines[row];
        if (sc==0x147) cursor=lines[row];
        if (sc==0x14f) cursor=index_at(row,COLS);
        if (sc==0x14b && cursor>0) cursor--;
        if (sc==0x14d && cursor<length) cursor++;
        if (sc==0x148 || sc==0x150) cursor=index_at(row+(sc==0x148?-1:1),col);
        if (sc==0x149 || sc==0x151) cursor=index_at(row+(sc==0x149?-ROWS:ROWS),col);
        if (!(mods&3)) anchor=cursor;
    } else if ((k&255)>=32 || sc==28 || sc==0x11c) {
        char ch=(sc==28 || sc==0x11c)?'\n':k&255;
        replace(&ch,1);
    }
    follow();
}
static void mouse(void) {
    long p=qr_pointer();
    int x=p&65535,y=(p>>16)&65535,buttons=p>>32;
    if (buttons&256) {
        if (x>=280 && x<380 && y>=10 && y<40) { choose(); return; }
        dragging=x>=280 && x<620 && y>=100 && y<250;
    }
    if (dragging && x!=65535) {
        editing=1;
        int row=scroll+(y-Y)/16;
        if (y<Y && scroll) row=scroll-1;
        if (y>=Y+16*ROWS) row=scroll+ROWS;
        cursor=index_at(row,x<X?0:(x-X+4)/8);
        if ((buttons&256) && !(mods&3)) anchor=cursor;
        follow();
    }
    if (!(buttons&1)) dragging=0;
}
void qr_main(const char *arg) {
    OS(13,31,W|(H<<16),180|(200<<16),0);
    layout();
    if (arg && *arg) load_image(arg);
    refresh();
    for (;;) {
        long ev=OS(15,2059,dragging?2:-1,0,0);
        if (ev<0) return;
        if (ev&1) {
            int k=key_event();
            if ((k>>8)==1) return;
            key(k);
        }
        if ((ev&2) || dragging) mouse();
        if (ev&8) {
            int d=OS(13,50,0,0,0);
            scroll+=d;
            if (scroll>count-ROWS) scroll=count-ROWS;
            if (scroll<0) scroll=0;
        }
        refresh();
    }
}
