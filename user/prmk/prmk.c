/* Native PrMK. Keyboard matrix, MKP layout, stack lifting and branch
 * conventions from programs/emulator/PrMK/{PrMK.asm,opcodes.inc}. */
typedef unsigned char Byte;
typedef unsigned Pixel;
extern long native_call(long,long,long,long,long);
extern const Byte *glyphs(void),*keypad(void);
extern Pixel *get_canvas(void);
extern void present(int,int);
extern int key_event(void),click_event(void);
extern unsigned long clock_ticks(void);
extern double prmk_math(int,double,double);
#define OS(n,a,b,c,d) native_call(n,(long)(a),(long)(b),(long)(c),(long)(d))
#define PI 3.14159265358979323846
enum { PATH=4096, HEADER=178, SIZE=434 };
static double stack[5],reg[15];
#define X1 stack[0]
#define X stack[1]
#define Y stack[2]
#define Z stack[3]
#define T stack[4]
static Byte pmem[256],returns[5],pc;
static int angle,program,shift,pending,hexpos,address,running,compact;
static int typing,lift,decimal,exponent,negative,expsign,digits,power;
static unsigned mantissa,divisor;
static char path[PATH];
static int dialog,selected,ctrl;
static const char *notice;
static unsigned seed;
static int valid(double x) { return __builtin_isfinite(x); }
static double absval(double x) { return x<0?-x:x; }
static const char hex[]="0123456789ABCDEF";
static int len(const char *s) { int i=0; while(s[i]) ++i; return i; }
static void copy(char *dst,const char *s) { while(*s) *dst++=*s++; *dst=0; }
static void bytes(void *dst,const void *src,int n) {
    Byte *p=dst;
    const Byte *q=src;
    while(n-->0) *p++=*q++;
}
static void reset_entry(void) {
    pending=address=shift=typing=0;
    hexpos=-1;
}
static int transfer(int save) {
    // Original CP866 tags <СТЕК> <РГСТ> <ПРГМ>, 20 little-endian doubles.
    static const Byte tags[3][6]={
        {'<',0x91,0x92,0x85,0x8a,'>'},{'<',0x90,0x83,0x91,0x92,'>'},
        {'<',0x8f,0x90,0x83,0x8c,'>'}};
    static const int off[]={0,46,172};
    Byte data[SIZE];
    if(save) {
        for(int i=0;i<3;i++) bytes(data+off[i],tags[i],6);
        bytes(data+6,stack,40);
        bytes(data+52,reg,120);
        bytes(data+HEADER,pmem,256);
        return !OS(11,0,path,data,SIZE);
    }
    int fd=OS(4,path,0,0,0);
    if(fd<0) return 0;
    long size=OS(7,fd,0,2,0);
    int ok=size>=HEADER && size<=SIZE && !OS(7,fd,0,0,0) && OS(5,fd,data,size,0)==size;
    OS(6,fd,0,0,0);
    if(!ok) return 0;
    for(int i=0;i<3;i++) for(int j=0;j<6;j++) if(data[off[i]+j]!=tags[i][j]) return 0;
    for(int i=0;i<20;i++) {
        double n;
        bytes(&n,data+(i<5?6:12)+8*i,8);
        if(!valid(n)) return 0;
    }
    bytes(stack,data+6,40);
    bytes(reg,data+52,120);
    for(int i=0;i<256;i++) pmem[i]=HEADER+i<size?data[HEADER+i]:0;
    for(int i=0;i<5;i++) returns[i]=0;
    pc=program=running=lift=0;
    reset_entry();
    return 1;
}
static void push(double x) { T=Z; Z=Y; Y=X; X=x; }
static void error(void) {
    running=0;
    reset_entry();
    notice="Error";
}
static void number(int op) {
    if(op==13) { X=0; typing=lift=0; return; }
    if(op==11 && !typing) { X=-X; return; }
    if(!typing) {
        if(lift && op!=12) push(0);
        mantissa=digits=decimal=exponent=power=negative=expsign=0;
        divisor=1;
        typing=1;
    }
    if(op==12) {
        if(!exponent) { exponent=1; if(!digits && !X) X=1; }
        return;
    }
    if(exponent) {
        double m=X;
        for(int i=0;i<power;i++) m=expsign?m*10:m/10;
        if(op==11) expsign=!expsign;
        else if(op<10) power=power%10*10+op;
        for(int i=0;i<power;i++) m=expsign?m/10:m*10;
        if(!valid(m)) { error(); return; }
        X=m;
        return;
    }
    if(op==10) decimal=1;
    else if(op==11) negative=!negative;
    else if(digits<9) {
        mantissa=mantissa*10+op;
        digits++;
        if(decimal) divisor*=10;
    }
    X=(negative?-1.0:1.0)*mantissa/divisor;
}
static void branch(int target,int call) {
    if(call) {
        for(int i=4;i>0;i--) returns[i]=returns[i-1];
        returns[0]=pc;
    }
    pc=target;
}
static int condition(int group) {
    switch(group) {
        case 7: return X!=0;
        case 9: return X>=0;
        case 12: return X<0;
        default: return X==0;
    }
}
static void execute(int op) {
    if(op<=13) { number(op); return; }
    typing=0; lift=1;
    int group=op>>4,r=op&15;
    if(group==4 || group>=6) {
        if(group==15 || r==15) { error(); return; }
        if(group==4) { reg[r]=X; return; }
        if(group==6) { push(reg[r]); return; }
        if((group==7 || group==9 || group==12 || group==14) && condition(group)) return;
        if(r<4) reg[r]--;
        else if(r<7) reg[r]++;
        double n=absval(reg[r]);
        if(n>255) { error(); return; }
        int address=(int)(n+0.5);
        if(group==11 || group==13) {
            int index=address&15;
            if(index==15) { error(); return; }
            if(group==11) reg[index]=X;
            else push(reg[index]);
        } else branch(address,group==10);
        return;
    }
    if(group==5) {
        if(op==0x50) { running=0; OS(13,42,0x37,4,0); return; }
        if(op==0x52) {
            pc=returns[0];
            for(int i=0;i<4;i++) returns[i]=returns[i+1];
            returns[4]=0;
            return;
        }
        if(op==0x54) return;
        if(op==0x55 || op==0x56 || op==0x5f) { error(); return; }
        int target=pmem[pc++];
        if(op==0x51 || op==0x53) branch(target,op==0x53);
        else if(op==0x58 || op==0x5a || op==0x5b || op==0x5d) {
            int i=op==0x58?2:op==0x5a?3:op==0x5b?1:0;
            if(--reg[i]!=0) pc=target;
        } else if(!condition(r)) pc=target;
        return;
    }
    double x=X,y=Y,result=x,unit=angle==1?PI/200:angle==2?PI/180:1;
    switch(op) {
        case 14: push(x); lift=0; return;
        case 15: push(X1); return;
        case 0x10: result=y+x; break;
        case 0x11: result=y-x; break;
        case 0x12: result=y*x; break;
        case 0x13: if(!x) { error(); return; } result=y/x; break;
        case 0x14: Y=x; result=y; break;
        case 0x15: case 0x16: case 0x17: case 0x18:
        case 0x21: case 0x24: result=prmk_math(op,x,y); break;
        case 0x19: case 0x1a: case 0x1b: result=prmk_math(op,x,y)/unit; break;
        case 0x1c: case 0x1d: case 0x1e: result=prmk_math(op,x*unit,y); break;
        case 0x20: X1=x; push(PI); return;
        case 0x22: result=x*x; break;
        case 0x23: if(!x) { error(); return; } result=1/x; break;
        case 0x25: result=y; Y=Z; Z=T; T=X1; break;
        case 0x31: result=absval(x); break;
        case 0x32: result=x<0?-1:1; break;
        case 0x34: case 0x35:
            result=absval(x)>=0x1p53?x:(double)(long)x;
            if(op==0x35) result=x-result;
            break;
        case 0x36: result=x>y?x:y; break;
        case 0x3b: seed=1664525*seed+1013904223; X1=x; push(seed/4294967296.0); return;
        default: error(); return;
    }
    if(!valid(result)) { error(); return; }
    if((op>=0x10 && op<=0x13) || op==0x36) { Y=Z; Z=T; }
    X1=x; X=result;
}
static void step(void) {
    if(pc==255) { running=0; return; }
    execute(pmem[pc++]);
}

// Each row corresponds to five keys in MK_b3-34_hand.bmp, left to right.
// F/K maps are the original but_table and buttabnum arguments.
static const Byte normal[30]={
    0,0,0,0x52,0x50, 0,0x60,0x40,0x51,0x53,
    7,8,9,0x12,0x10, 4,5,6,0x13,0x11, 1,2,3,0x14,14, 0,10,11,12,13};
static const Byte fkey[30]={
    0,0x5c,0x5e,0x59,0x57, 0,0x5d,0x5b,0x58,0x5a,
    0x1c,0x1d,0x1e,0x22,0x20, 0x19,0x1a,0x1b,0x23,0x21,
    0x16,0x17,0x18,0x24,15, 0x15,0x25,11,12,13};
static const Byte kkey[30]={
    0,0xc0,0xe0,0x90,0x70, 0,0xd0,0xb0,0x80,0xa0,
    0x34,0x35,0x36,0,0, 0x31,0x32,0,0,0, 0,0,0,0,0x3b, 0x54,0,0,0,0};
static void nibble(int n) {
    if(hexpos<0) { hexpos=n; return; }
    int op=hexpos*16+n;
    if(address==1) pc=op;
    else pmem[pc++]=op;
    reset_entry();
}
static void button(int i) {
    notice=0;
    if(running) { if(i==4) running=0; return; }
    if(!i || i==5) { shift=i?2:1; return; }
    int op=normal[i];
    if(address || pending) {
        if(op>14) { reset_entry(); return; }
        if(address) { nibble(op); return; }
        op|=pending;
        pending=0;
    } else {
        int mod=shift;
        shift=0;
        if(mod==1 && (op==12 || op==13)) {
            program=op==12;
            reset_entry();
            return;
        }
        if(mod==1) op=fkey[i];
        else if(mod==2 && kkey[i]) op=kkey[i];
        else if(i==1 || i==2) { pc+=i==1?1:-1; return; }
        if(op==0x40 || op==0x60 || op>=0x70) { pending=op; return; }
        if(op==0x51 || (program && (op==0x53 || (op>=0x57 && op<=0x5e)))) {
            if(program) pmem[pc++]=op;
            address=program?2:1;
            hexpos=-1;
            return;
        }
    }
    if(program) pmem[pc++]=op;
    else if(op==0x52) pc=0;
    else if(op==0x53) step();
    else if(op==0x50) running=1;
    else if(op>=0x57 && op<=0x5e) return;
    else execute(op);
}
static void prompt(int action) {
    running=0;
    dialog=action;
    selected=1;
    notice=0;
}
static void confirm(void) {
    int ok=transfer(dialog==2);
    if(ok) {
        notice=dialog==2?"Saved":"Loaded";
        dialog=0;
    } else notice="File error";
}
static int key(int raw) {
    int scan=(raw>>8)&255,ch=raw&255;
    if((scan&127)==29) ctrl=!(scan&128);
    if(scan&128) return 1;
    if(scan==1) {
        if(dialog) dialog=0;
        else if(running) running=0;
        else if(shift || address || pending || hexpos>=0) reset_entry();
        else return 0;
        return 1;
    }
    if(dialog) {
        int n=len(path);
        if(scan==28) confirm();
        else if(scan==14 || scan==83) {
            if(selected) n=0;
            else if(n) {
                --n;
                while(n && ((Byte)path[n]&192)==128) --n;
            }
            path[n]=0; selected=0;
        } else if(ch>=32 && ch<127 && !ctrl) {
            if(selected) n=0;
            if(n<PATH-1) { path[n]=ch; path[n+1]=0; }
            selected=0;
        }
        return 1;
    }
    if((ctrl && scan==31) || scan==60) prompt(2);
    else if((ctrl && scan==38) || scan==61) prompt(1);
    else if(scan==28 || scan==57) button(4);
    else if(!running) {
        notice=0;
        if(scan==14) { hexpos=-1; address=0; }
        else if(scan==75 || scan==77) pc+=scan==77?1:-1;
        else if(scan==71) pc=0;
        else if(ch=='s' || ch=='S') hexpos=16;
        else if(hexpos==16) { hexpos=-1; address=ch=='k' || ch=='K'; }
        else if(ch>='0' && ch<='9') nibble(ch-'0');
        else if((ch|32)>='a' && (ch|32)<='f') nibble((ch|32)-'a'+10);
    }
    return 1;
}
static void click(int x,int y) {
    if(dialog) {
        if(y>=8 && y<28 && x>=146) confirm();
        return;
    }
    if(y>=50 && y<58 && x>=140 && x<166) angle=(x-140)/9;
    if(y>=61 && y<73 && x>=176 && x<189) {
        int w=compact?485:198;
        long size=(343L<<48)|((long)w<<32)|0xffffffffL;
        if(OS(13,99,13,0,size)>=0) compact=!compact;
    }
    if(y>=89 && y<322 && x>=8 && x<180 &&
       (x-8)%36<28 && (y-89)%42<23) button((y-89)/42*5+(x-8)/36);
    if(x>=400 && x<451 && y>=24 && y<310 && !running) {
        int target=pc/26*26+(y-24)/11;
        if(target<256) pc=target;
        reset_entry();
    }
}

static Pixel *pixels;
static int width;
static void box(int x,int y,int w,int h,Pixel c) {
    for(int j=0;j<h;j++) for(int i=0;i<w;i++) pixels[(y+j)*width+x+i]=c;
}
static void text(int x,int y,const char *s,Pixel c) {
    const Byte *font=glyphs();
    while(*s && x+6<=width) {
        const Byte *glyph=font+9*(Byte)*s++;
        for(int j=0;j<9;j++) for(int i=0;i<6;i++)
            if(glyph[j]&(1<<i)) pixels[(y+j)*width+x+i]=c;
        x+=6;
    }
}
static void code(int x,int y,int n,Pixel c) {
    char s[3]={hex[n>>4],hex[n&15],0};
    text(x,y,s,c);
}
// Eight significant digits as on the calculator, including signed exponents.
static void value(int x,int y,double n,Pixel color) {
    char buf[24],*s=buf;
    if(n<0) { *s++='-'; n=-n; }
    int e=0;
    if(n) {
        while(n>=10) { n/=10; e++; }
        while(n<1) { n*=10; e--; }
    }
    int d=(int)(n*10000000+0.5);
    if(d==100000000) { d/=10; e++; }
    int sci=e<0 || e>7;
    for(int factor=10000000,i=0;factor;i++,factor/=10) {
        *s++='0'+d/factor;
        d%=factor;
        if(i==(sci?0:e)) {
            if(!d) break;
            *s++='.';
        } else if(!d && (sci || i>e)) break;
    }
    if(sci) {
        *s++='E';
        if(e<0) { *s++='-'; e=-e; }
        if(e>=100) *s++='0'+e/100;
        if(e>=10) *s++='0'+e/10%10;
        *s++='0'+e%10;
    }
    *s=0;
    text(x,y,buf,color);
}
static void draw(void) {
    width=compact?198:485;
    box(0,0,width,343,0xdadada);
    const Byte *bmp=keypad();
    for(int y=0;y<262;y++) {
        const Byte *row=bmp+118+(261-y)*96;
        for(int x=0;x<185;x++) {
            int index=(row[x/2]>>(x%2?0:4))&15;
            const Byte *p=bmp+54+4*index;
            pixels[(75+y)*width+2+x]=p[0]|p[1]<<8|p[2]<<16;
        }
    }
    box(13,24,122,20,0xffffff);
    value(20,30,X,0x0000ff);
    text(13,8,running?"RUN":program?"PRG":"AUTO",0x00459a);
    if(shift) text(54,8,shift==1?"F":"K",0xcc0000);
    if(pending) code(71,8,pending,0x00459a);
    if(notice) text(13,51,notice,0xaa0000);
    box(137,48,32,12,0x888888);
    for(int i=0;i<3;i++) box(140+9*i,50,8,8,i==angle?0xffffff:0);
    text(133,63,"Р ГРД Г",0);
    box(176,61,12,11,0xffffff);
    text(179,62,compact?">":"<",0);
    if(!compact) {
        text(240,4,"Регистры",0);
        text(240,220,"Стек",0);
        for(int i=0;i<20;i++) {
            int y=i<15?20+12*i:240+12*(i-15);
            char name[3]={i<15?hex[i]:"TZYXX"[i-15],i==19?'1':':',0};
            text(210,y,name,0);
            value(230,y,i<15?reg[i]:stack[19-i],0);
        }
        text(403,4,"Программа",0);
        text(403,12,"Шаг  Код",0);
        for(int i=0;i<26;i++) {
            int n=pc/26*26+i;
            if(n>=256) break;
            code(400,24+11*i,n,n==pc?0xcc0000:0x00459a);
            code(430,24+11*i,pmem[n],0x00459a);
        }
        text(380,323,address?"SK:":"СК:",0);
        code(400,323,pc,0);
        box(427,320,20,16,0xffffff);
        char input[2]={hexpos==16?'s':hexpos<0?' ':hex[hexpos],0};
        text(430,323,input,0);
        text(210,323,"Ctrl+L Load   Ctrl+S Save",0);
    }
    if(dialog) {
        box(0,4,195,25,0xaabbcc);
        box(3,8,140,18,selected?0x00459a:0xffffff);
        int n=len(path);
        text(5,12,path+(n>22?n-22:0),selected?0xffffff:0);
        text(150,12,dialog==1?"Load":"Save",0);
    }
    present(width,343);
}
void prmk_main(const char *arg) {
    pixels=get_canvas();
    seed=clock_ticks();
    reset_entry();
    if(*arg && len(arg)<PATH) {
        copy(path,arg);
        if(!transfer(0)) notice="File error";
    } else copy(path,"/PRMK.MKP");
    unsigned long next=0;
    for(;;) {
        unsigned long now=clock_ticks();
        if(running && now>=next) { step(); next=now+10; }
        draw();
        long events=OS(15,1|2|2048,running?10:-1,0,0);
        if(events<0) return;
        if((events&1) && !key(key_event())) return;
        if(events&2) {
            int p=click_event();
            if(p>=0) click(p&65535,p>>16);
        }
    }
}
