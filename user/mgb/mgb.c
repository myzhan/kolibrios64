/* Native port of programs/testing/mgb 0.9 by Mikhail Lisovin, Mike Semenako,
 * Marat Zakiyanov and Kiril Lipatov. The result order is part of the file ABI. */
typedef unsigned U;
typedef unsigned long L;
typedef unsigned char Byte;
extern long native_call(long,long,long,long,long);
#define OS(n,a,b,c,d) native_call(n,(long)(a),(long)(b),(long)(c),(long)(d))
#define XY(x,y) ((x)|((y)<<16))
#define RANGE(a,b) (((a)<<16)|(b))
enum { PUT_PIXEL=156, DRAW_RECT=157, DRAW_LINE=158 };
extern L clock_ticks(void);
extern U key_event(void),click_event(void);
extern void present(int,int),draw_text(int,int,U,const char *);
extern long blit(const U *,int,int,int,int),receive_result(long,void *);
extern long picture_bgr(const Byte *),picture_blitter(const U *);
extern long load_bounded(const char *,void *,L);
extern const char *choose_file(int);
extern U pixels[] __attribute__((visibility("hidden")));
extern long benchmark_draw(U,L,U,L,U,L);
enum { W=520,H=338,N=15,CYAN=0x00cccc,YELLOW=0xffff00,TEAL=0x007f7f };
typedef struct {U score[N];char comment[44];} Record;
_Static_assert(sizeof(Record)==104,"MGB file layout");
static Record left,right;
static const char *const names[]={
    "Window Of Type #3, 325x400 px","Filled Rectangle, 100x250 px",
    "Get a piece of screen f.36, 90x123, px","Get a piece of screen GS, 90x123, px",
    "Picture, 90x123, px","Picture for Blitter, 90x123, px",
    "Vertical Line, 350 px","Horizontal Line, 270 px","Free-angled Line, 350 px",
    "Fixed-width Text, 34 chars","Fixed-width Text(mem), 34 chars",
    "Proportional Text, 34 chars","Proportional Text(mem), 34 chars",
    "Decimal Number, 8 digits","Single Pixel"
};
static char *decimal(char *p,L v) {
    if(v>=10) p=decimal(p,v/10);
    *p++='0'+v%10;
    *p=0;
    return p;
}
static int length(const char *s) {int i=0;while(s[i]) i++;return i;}
static void copy(char *p,const char *s) {while((*p++=*s++)) {}}
static void fill(U *p,int n,U c) {while(n--) *p++=c;}

// The old GS selector read the scanout directly. Use the native clean desktop
// read for that row and the cursor-inclusive service for the f.36 row.
static U surface[325*400],shot[90*123];
static Byte bgr[90*123*3];
static int grab(int clean) {
    for(int y=0;y<123;y+=41)
        if(OS(13,clean?112:10,shot+90*y,XY(15,33+y),XY(90,41))!=90*41*4) return -1;
    for(int i=0;i<90*123;i++) {
        bgr[3*i]=shot[i];
        bgr[3*i+1]=shot[i]>>8;
        bgr[3*i+2]=shot[i]>>16;
    }
    return 0;
}
static void expand(void) {
    for(int i=0;i<90*123;i++)
        shot[i]=bgr[3*i]|(bgr[3*i+1]<<8)|(bgr[3*i+2]<<16);
}
static int operation(int row) {
    switch(row) {
    case 0:
        if(OS(13,31,XY(325,400),XY(100,79),0)<0) return -1;
        fill(surface,325*400,0);
        return blit(surface,0,0,325,400);
    case 1: return OS(13,DRAW_RECT,RANGE(10,100),RANGE(30,250),0x6a73d0);
    case 2: case 3: return grab(row==3);
    case 4: return picture_bgr(bgr);
    case 5: return picture_blitter(shot);
    case 6: return OS(13,DRAW_LINE,RANGE(300,300),RANGE(30,380),0x1090207f);
    case 7: return OS(13,DRAW_LINE,RANGE(30,300),RANGE(380,380),0x1090207f);
    case 8: return OS(13,DRAW_LINE,RANGE(30,300),RANGE(380,30),0x1090207f);
    case 9: case 10: case 11: case 12: {
        const char *s="This is a 34-charachters test text";
        U color=row>=11?0x10e7b850:0xaa66;
        if(row&1) {
            U pos=row==9?RANGE(12,300):RANGE(27,315);
            return benchmark_draw(159,pos,color,(L)s,34,0);
        }
        // Original testDrawText1m / testDrawText2m sizes and clipping.
        surface[0]=row==10?204:228;
        surface[1]=9;
        if(benchmark_draw(159,0,color|0x08000000,(L)s,34,(L)surface)<0) return -1;
        U pos=row==10?RANGE(18,309):RANGE(33,324);
        return benchmark_draw(154,(L)(surface+2),RANGE(surface[0],9),pos,0,32);
    }
    case 13: return benchmark_draw(160,RANGE(42,333),0xe0b27b,12345678,8<<16,0);
    default: return OS(13,PUT_PIXEL,100,100,0xffffff);
    }
}
static int benchmark(long parent) {
    for(int row=0;row<N;row++) {
        if(row==5) expand();
        if(row==10 || row==12) fill(surface,228*9+2,0);
        L start=clock_ticks()+1;
        while(clock_ticks()<start) {}
        U count=0;
        do {
            if(operation(row)<0) return 1;
            count++;
            if((count&15)==1) {
                long e=OS(15,17,0,0,0);
                if((e&16) || ((e&1) && (key_event()>>8)==1)) return 1;
            }
        } while(clock_ticks()-start<100);
        left.score[row]=count;
    }
    return OS(10,6,parent,left.score,sizeof left.score)<0;
}

static long worker;
static int editing,field,cursor;
static char drafts[2][44];
static const char *notice;
static void box(int x,int y,int w,int h,U color) {
    for(int i=0;i<h;i++) fill(pixels+(y+i)*W+x,w,color);
}
static void score(int x,int y,U n,U color) {
    char value[12];
    decimal(value,n);
    draw_text(x-8*length(value),y,color,value);
}
static void paint(void) {
    static const char *const buttons[]={"Test","Comments","Open","Save","Move >"};
    fill(pixels,W*H,0);
    for(int i=0;i<5;i++) {
        int x=20+96*i;
        box(x,4,84,24,worker?0x304040:TEAL);
        draw_text(x+42-length(buttons[i])*4,8,0xddeeff,buttons[i]);
    }
    for(int x=3;x<W-3;x+=2) pixels[33*W+x]=pixels[293*W+x]=TEAL;
    for(int i=0;i<N;i++) {
        int y=36+17*i;
        U a=left.score[i],b=right.score[i];
        draw_text(5,y,CYAN,names[i]);
        score(379,y,a,a==b?0xffff7f:a>b?0x7fff7f:0xff7f7f);
        score(451,y,b,a==b?0xffff7f:a<b?0x7fff7f:0xff7f7f);
        if(b) {
            long delta=(long)a*100/b-100;
            L diff=delta<0?-delta:delta;
            if(diff>1 && diff!=100) {
                char value[24];
                value[0]=delta<0?'-':'+';
                if(diff>99999) copy(value,">99999%");
                else copy(decimal(value+1,diff),"%");
                draw_text(460,y,delta<0?0xff0000:0x00ff00,value);
            }
        }
    }
    draw_text(5,297,CYAN,"Left    :");
    draw_text(5,314,CYAN,"Right   :");
    draw_text(85,297,YELLOW,left.comment);
    draw_text(85,314,YELLOW,right.comment);
    if(worker) {
        box(16,4,480,24,TEAL);
        draw_text(24,8,0xffffff,"Running tests   Esc to cancel");
    } else if(notice) {
        box(16,295,480,37,TEAL);
        draw_text(24,302,0xffffff,notice);
    }
    if(editing) {
        box(55,108,410,115,0xc0c0c0);
        box(55,108,410,22,TEAL);
        draw_text(63,111,0xffffff,"Edit comments");
        for(int i=0;i<2;i++) {
            int y=137+i*28;
            draw_text(60,y+2,0,i?"Right":"Left");
            box(104,y,355,21,0xffffff);
            draw_text(108,y+2,0,drafts[i]);
            if(field==i) box(108+8*cursor,y+1,1,18,0);
        }
        draw_text(66,197,0,"Tab: switch    Enter: apply    Esc: cancel");
    }
    present(W,H);
}
static void edit(U key) {
    int scan=key>>8,ch=key&255;
    char *p=drafts[field];
    int n=length(p);
    if(scan==1) editing=0;
    else if(scan==28) {
        copy(left.comment,drafts[0]);
        copy(right.comment,drafts[1]);
        editing=0;
    } else if(scan==15 || scan==72 || scan==80) {
        field^=1;
        cursor=length(drafts[field]);
    } else if(scan==71) cursor=0;
    else if(scan==79) cursor=n;
    else if(scan==75 && cursor) cursor--;
    else if(scan==77 && cursor<n) cursor++;
    else if((scan==14 && cursor) || (scan==83 && cursor<n)) {
        if(scan==14) cursor--;
        for(int i=cursor;i<n;i++) p[i]=p[i+1];
    } else if(ch>=32 && ch!=127 && n<43) {
        for(int i=n;i>=cursor;i--) p[i+1]=p[i];
        p[cursor++]=ch;
    }
}
static void load_record(const char *path) {
    Record record;
    if(load_bounded(path,&record,sizeof record)!=sizeof record) {
        notice="Cannot open MGB results";
        return;
    }
    record.comment[43]=0;
    right=record;
}
static void action(int i) {
    notice=0;
    if(i==0) {
        char arg[32]="@mgb:";
        decimal(arg+5,OS(10,1,0,0,0));
        worker=OS(10,26,"/PROGRAMS/MGB.BIN",arg,0);
        if(worker<=0) {worker=0;notice="Cannot start test window";}
    } else if(i==1) {
        editing=1;
        field=0;
        copy(drafts[0],left.comment);
        copy(drafts[1],right.comment);
        cursor=length(drafts[0]);
    } else if(i==2 || i==3) {
        const char *path=choose_file(i==3);
        if(!path) return;
        if(i==2) load_record(path);
        else {
            // Version 0.9 writes the left scores with the right comment.
            Record record=left;
            __builtin_memset(record.comment,0,44);
            copy(record.comment,right.comment);
            notice=OS(11,0,path,&record,sizeof record)<0?"Cannot save MGB results":"Results saved";
        }
    } else if(i==4) right=left;
}
int mgb_main(const char *arg) {
    if(arg[0]=='@' && arg[1]=='m' && arg[2]=='g' && arg[3]=='b' && arg[4]==':') {
        L parent=0;
        for(arg+=5;*arg;arg++) {
            if(*arg<'0' || *arg>'9' || parent>(~0UL-9)/10) return 1;
            parent=10*parent+*arg-'0';
        }
        return parent?benchmark(parent):1;
    }
    if(OS(13,31,XY(W,H),XY(460,80),0)<0) return 1;
    copy(left.comment,"current test");
    copy(right.comment,"previous test");
    if(*arg) load_record(arg);
    int received=0;
    for(;;) {
        paint();
        long e=OS(15,19|2048|(worker?320:0),-1,0,worker);
        if(e<0 || (e&16)) {
            if(worker) OS(13,2,worker,0,0);
            return 0;
        }
        if(e==2048) continue;
        if(worker) {
            if((e&1) && key_event()>>8==1) OS(13,2,worker,0,0);
            if(e&2) click_event();
            if(e&(64|256)) {
                Byte message[128];
                if(receive_result(worker,message)==sizeof left.score) {
                    __builtin_memcpy(left.score,message,sizeof left.score);
                    received=1;
                }
                if((e&256) && OS(10,5,worker,0,0)!=-12) {
                    worker=0;
                    if(!received) notice="Test stopped";
                    received=0;
                }
            }
            continue;
        }
        if(e&1) {
            U k=key_event();
            if(editing) edit(k);
            else if((k>>8)==1) return 0;
            else for(int i=0;i<5;i++) if(((k&255)|32)=="tcosm"[i]) {
                action(i);
                break;
            }
        } else if(e&2) {
            U pos=click_event();
            int x=pos&65535,y=pos>>16;
            if(editing) {
                if(x>=104 && x<459 && y>=137 && y<193) {
                    field=(y-137)/28;
                    cursor=(x-104)/8;
                    if(cursor>length(drafts[field])) cursor=length(drafts[field]);
                } else if(y>=194 && y<222) edit((x<302?28:1)<<8);
            } else if(x>=20 && x<488 && (x-20)%96<84 && y>=4 && y<28) action((x-20)/96);
        }
    }
}
