/* Native port of cmm_apps/drvinst. The external package list and
 * the live kernel inventory are independent sources of information. */
typedef unsigned U;
extern long native_call(long,long,long,long,long);
#define OS(n,a,b,c,d) native_call(n,(long)(a),(long)(b),(long)(c),(long)(d))
extern long load_bounded(const char *,char *,long);
extern int get_setting(const char *,const char *,char *,int,char *,int);
extern U click_event(void),key_event(void);
extern void draw_text(int,int,U,const char *),draw_button(U *,int,int,U,int);
extern void present(int,int),read_button_style(void);
extern U pixels[] __attribute__((visibility("hidden")));
extern const U icons[] __attribute__((visibility("hidden")));
enum {W=600,H=400,BG=0xf0f0f0,INK=0x121212,BLUE=0x326684,WHITE=0xffffff,LIMIT=128,ROWS=15};
struct Driver {U category,instances;char name[32];};
static struct Driver snapshot[32];
static const char *const classes[]={"Platform","Display","Input","Storage","Network","Audio","USB","Serial"};
static int accepted,live,packages,selected,first,focus,bytes,count,icon,ready;
static char ini[65536],names[LIMIT][64],version[33],description[1024],readme[4096],installer[4096];
static const char *notice;

static void field(const char *key,char *value,int size) {
    if (!get_setting(names[selected],key,ini,bytes,value,size)) *value=0;
}
static void catalog(void) {
    bytes=load_bounded("/KOLIBRIOS/DRIVERS/DRVINF.INI",ini,sizeof ini);
    packages=0;
    int pos=bytes>=3 && (unsigned char)ini[0]==239 && (unsigned char)ini[1]==187 &&
            (unsigned char)ini[2]==191?3:0;
    while (pos<bytes && packages<LIMIT) {
        int start=pos;
        while (pos<bytes && ini[pos]!='\r' && ini[pos]!='\n') pos++;
        int end=pos++;
        while (start<end && (ini[start]==' '||ini[start]=='\t')) start++;
        while (end>start && (ini[end-1]==' '||ini[end-1]=='\t')) end--;
        if (end-start<3 || ini[start]!='[' || ini[end-1]!=']') continue;
        start++;end--;
        while (start<end && (ini[start]==' '||ini[start]=='\t')) start++;
        while (end>start && (ini[end-1]==' '||ini[end-1]=='\t')) end--;
        if (end==start || end-start>=64) continue;
        int i=0;
        while (start<end) names[packages][i++]=ini[start++];
        names[packages++][i]=0;
    }
}
static int native_package(void) {
    if (installer[0]!='/') return 0;
    long fd=OS(4,installer,0,0,0);
    if (fd<0) return 0;
    unsigned long magic=0;
    long n=OS(5,fd,&magic,8,0);
    OS(6,fd,0,0,0);
    return n==8 && magic==0x313050504134364bUL?1:-1;
}
static void select_driver(int i) {
    notice="";
    if (!count) {notice=live?"No bound drivers.":"Driver catalog unavailable.";return;}
    selected=i<0?0:i>=count?count-1:i;
    if (selected<first) first=selected;
    if (selected>=first+ROWS) first=selected-ROWS+1;
    if (live) return;
    char digits[8];
    field("icon",digits,sizeof digits);
    int id=0;
    for (int j=0;digits[j]>='0' && digits[j]<='9';j++) id=id*10+digits[j]-'0';
    icon=id==37?0:id==61?2:id==64?3:1;
    field("ver",version,sizeof version);
    field("description_en",description,sizeof description);
    field("readme",readme,sizeof readme);
    field("install",installer,sizeof installer);
    ready=native_package();
    focus=ready==1 || !*readme;
    notice=ready==1?"Native installer available.":ready<0?"Unsupported executable format.":"Native installer not packaged.";
}
static void refresh(int mode) {
    live=mode;
    first=selected=0;
    if (live) {
        long n=OS(13,104,snapshot,sizeof snapshot,0);
        count=n>=0 && n<=32?n:0;
    } else {
        catalog();
        count=packages;
    }
    select_driver(0);
}
static void activate(int install) {
    if (live || !count) return;
    if (!install) {
        if (*readme=='/' && OS(10,26,"/PROGRAMS/OPEN.BIN",readme,0)<0) notice="Cannot open Readme.";
    } else if (ready==1) {
        if (native_package()!=1 || OS(10,26,installer,0,0)<=0) notice="Installer could not start.";
        else {
            notice="Installer started.";
            OS(13,63,notice,18,0);
        }
    }
}
static void box(int x,int y,int w,int h,U color) {
    for (int j=y;j<y+h;j++) for (int i=x;i<x+w;i++) pixels[j*W+i]=color;
}
static void button(int x,int y,int w,const char *text,int active) {
    draw_button(pixels+y*W+x,0,w,active>0?BLUE:0xdce0e7,28);
    draw_text(x+10,y+6,active>0?WHITE:active<0?0x777777:INK,text);
}
static void wrap(int x,int y,int width,int bottom,const char *p) {
    while (*p && y+16<=bottom) {
        char chunk[72];
        int n=0,space=0;
        while (n<width && p[n]) {
            if (p[n]==' ') space=n;
            chunk[n]=p[n];n++;
        }
        if (p[n] && space) n=space;
        chunk[n]=0;
        draw_text(x,y,INK,chunk);
        p+=n;
        while (*p==' ') p++;
        y+=18;
    }
}
static void paint(void) {
    read_button_style();
    box(0,0,W,H,BG);
    if (!accepted) {
        draw_text(30,120,0xb92234,"CAUTION");
        wrap(30,150,66,226,"Installing additional drivers can affect operating system stability and may damage hardware. Only run packages you trust.");
        button(30,226,160,"I accept the risk",1);
    } else {
        button(12,10,124,"Packages",!live);
        button(140,10,124,"In use",live);
        box(12,48,252,338,WHITE);
        for (int i=first;i<count && i<first+ROWS;i++) {
            int y=52+(i-first)*22;
            const char *name=live?snapshot[i].name:names[i];
            char label[30];
            int n=0;
            while (n<29 && name[n]) {label[n]=name[n];n++;}
            label[n]=0;
            if (i==selected) box(14,y-2,248,21,BLUE);
            draw_text(20,y,i==selected?WHITE:INK,label);
        }
        if (count && !live) {
            for (int i=0;i<1024;i++) pixels[(12+i/32)*W+276+i%32]=icons[icon*1024+i];
            draw_text(320,12,INK,names[selected]);
            draw_text(320,32,INK,version);
            if (*readme) button(276,58,90,"Readme",!focus);
            button(*readme?374:276,58,90,"Install",ready==1?focus:-1);
            wrap(276,102,38,316,description);
            wrap(276,320,38,358,installer);
        } else if (count) {
            struct Driver *d=&snapshot[selected];
            draw_text(276,16,INK,d->name);
            if (d->category<8) draw_text(276,46,INK,classes[d->category]);
            char number[12];
            int i=11;
            number[i]=0;
            U v=d->instances;
            do {number[--i]='0'+v%10;v/=10;} while (v);
            draw_text(276,76,INK,"Bound instances");
            draw_text(420,76,INK,number+i);
            draw_text(276,118,INK,"F5 refreshes the kernel snapshot.");
        }
        draw_text(276,366,INK,notice);
    }
    present(W,H);
}
static void click(int x,int y) {
    if (!accepted) {
        if (x>=30 && x<190 && y>=226 && y<254) {accepted=1;refresh(0);}
    } else if (y>=10 && y<38 && x>=12 && x<264) refresh(x>=140);
    else if (x>=12 && x<264 && y>=50 && y<380) {
        int i=first+(y-50)/22;
        if (i<count) select_driver(i);
    } else if (!live && y>=58 && y<86 && x>=276) {
        int base=*readme?374:276;
        if (x>=base && x<base+90) activate(1);
        else if (*readme && x<366) activate(0);
    }
}
void driver_main(void) {
    for (;;) {
        paint();
        long e=OS(15,1|2|8|2048,-1,0,0);
        if (e<0) return;
        if (e&1) {
            U k=key_event()>>8;
            if (k==1) return;
            if (!accepted) {
                if (k==28) {accepted=1;refresh(0);}
                continue;
            }
            if (k==63) refresh(live);
            if (k==0x14b || k==0x14d) refresh(k==0x14d);
            if (k==0x148 || k==0x150) select_driver(selected+(k==0x148?-1:1));
            if (k==0x149 || k==0x151) select_driver(selected+(k==0x149?-ROWS:ROWS));
            if (k==0x147 || k==0x14f) select_driver(k==0x147?0:count-1);
            if (k==15 && !live && *readme && ready==1) focus=!focus;
            if (k==28) activate(focus);
        }
        if (e&2) {
            U pos=click_event();
            if (pos!=~0u) click(pos&65535,pos>>16);
        }
        if (e&8) {
            long wheel=OS(13,50,0,0,0);
            if (wheel && accepted) select_driver(selected+(wheel<0?1:-1));
        }
    }
}
