/* Notes 1.1 notebook, English layout and FAT32 text interchange. */
typedef unsigned char Byte;
typedef unsigned long Size;
extern long native_call(long,long,long,long,long);
extern long load_bounded(const char *,void *,Size);
extern int key_event(void),notes_modifiers(void);
extern unsigned long notes_pointer(void);
extern void present(int,int);
extern const Byte *glyphs(void);
__attribute__((visibility("hidden"))) extern const Byte edge[],checkbox[];
#define OS(n,a,b,c,d) native_call(n,(long)(a),(long)(b),(long)(c),(long)(d))
enum {W=270,H=320,ROWS=13,CAP=128,TOP=30,STEP=22};
static unsigned *const frame=(unsigned *)0x100600000UL;
static struct Note {char text[CAP];int checked;} notes[ROWS];
static char contents[4097],settings[8193],updated[8300];
static const char *const config="/SETTINGS/APP.INI";
static const char *path;
static int active,cursor,confirm,locked,save_failed,left,top;

static unsigned length(const char *p) {unsigned n=0;while(p[n]) ++n;return n;}
static int equals(const char *p,unsigned n,const char *word) {
    unsigned i=0;
    while(i<n && word[i] && ((p[i]|32)==(word[i]|32))) ++i;
    return i==n && !word[i];
}
static long replace(const char *name,const char *p,unsigned n) {
    long r=OS(11,6,name,0,0);
    if(r<0)return r;
    r=OS(11,7,p,n,0);
    if(r>=0)r=OS(11,8,0,0,0);
    if(r<0)OS(11,9,0,0,0);
    return r;
}
static void load_notes(void) {
    long n=load_bounded(path,contents,sizeof(contents)-1);
    if(n==-3)return;
    if(n<5 || !equals(contents,5,"notes")) {locked=1;return;}
    unsigned pos=5;
    for(int i=0;i<ROWS && pos<(unsigned)n;++i) {
        if(contents[pos]=='\r')++pos;
        if(contents[pos++]!='\n') {locked=1;return;}
        if(pos==(unsigned)n)break;
        char state=contents[pos++];
        if((state!='+' && state!='-') || contents[pos++]!=' ') {locked=1;return;}
        notes[i].checked=state=='+';
        int size=0;
        while(pos<(unsigned)n && contents[pos]!='\n' && contents[pos]!='\r') {
            if(size>=CAP-1 || !contents[pos]) {locked=1;return;}
            notes[i].text[size++]=contents[pos++];
        }
    }
    while(pos<(unsigned)n && (contents[pos]=='\n'||contents[pos]=='\r'))++pos;
    /* Some upstream versions emitted a fourteenth empty item on exit. */
    if(pos<(unsigned)n && !((unsigned)n-pos==2 && contents[pos]=='-' && contents[pos+1]==' '))locked=1;
}
static void save_notes(void) {
    if(locked)return;
    unsigned n=0;
    for(const char *s="notes";*s;)contents[n++]=*s++;
    for(int i=0;i<ROWS;++i) {
        contents[n++]='\n';contents[n++]=notes[i].checked?'+':'-';contents[n++]=' ';
        for(const char *s=notes[i].text;*s;) contents[n++]=*s++;
    }
    save_failed=replace(path,contents,n)<0;
}
static unsigned decimal(char *p,unsigned v) {
    unsigned n=0;
    if(v>=10)n=decimal(p,v/10);
    p[n++]=(char)('0'+v%10);return n;
}
static int number(const char *p,unsigned n,int fallback) {
    int v=0;
    if(!n)return fallback;
    for(unsigned i=0;i<n;++i) {
        if(p[i]<'0'||p[i]>'9'||v>3276)return fallback;
        v=10*v+p[i]-'0';
    }
    return v<=32767?v:fallback;
}
/* Keep other applications' sections and all unrelated Notes keys verbatim. */
static void geometry(int write) {
    long size=load_bounded(config,settings,sizeof(settings)-1);
    if(size<0 && size!=-3)return;
    unsigned n=size<0?0:(unsigned)size,pos=0,out=0;
    int in_notes=0,seen=0;
    while(pos<n) {
        unsigned from=pos;
        while(pos<n && settings[pos]!='\r' && settings[pos]!='\n')++pos;
        unsigned end=pos;
        if(pos<n && settings[pos]=='\r')++pos;
        if(pos<n && settings[pos]=='\n')++pos;
        if(settings[from]=='[') in_notes=equals(settings+from,end-from,"[Notes]");
        unsigned key=from;
        while(key<end && settings[key]!='=')++key;
        if(in_notes && key<end && (equals(settings+from,key-from,"WinX")||equals(settings+from,key-from,"WinY"))) {
            if(!write) {
                int *v=(settings[key-1]|32)=='x'?&left:&top;
                *v=number(settings+key+1,end-key-1,*v);
            }
            continue;
        }
        if(!write)continue;
        for(unsigned j=from;j<pos;++j)updated[out++]=settings[j];
        if(in_notes && !seen) {
            seen=1;
            if(out && updated[out-1]!='\n')updated[out++]='\n';
            for(const char *s="WinX=";*s;)updated[out++]=*s++;
            out+=decimal(updated+out,left);updated[out++]='\n';
            for(const char *s="WinY=";*s;)updated[out++]=*s++;
            out+=decimal(updated+out,top);updated[out++]='\n';
        }
    }
    if(!write)return;
    if(!seen) {
        if(out && updated[out-1]!='\n')updated[out++]='\n';
        for(const char *s="[Notes]\nWinX=";*s;)updated[out++]=*s++;
        out+=decimal(updated+out,left);
        for(const char *s="\nWinY=";*s;)updated[out++]=*s++;
        out+=decimal(updated+out,top);updated[out++]='\n';
    }
    replace(config,updated,out);
}
static void box(int x,int y,int w,int h,unsigned c) {
    for(int j=0;j<h;++j)for(int i=0;i<w;++i)frame[(j+y)*W+x+i]=c;
}
static void text(int x,int y,const char *s,int count,unsigned c) {
    const Byte *table=glyphs();
    while(count-- && *s && x+5<W) {
        const Byte *g=table+(Byte)*s++*9;
        for(int j=0;j<9;++j)for(int i=0;i<6;++i)
            if(g[j]&(1<<i)) frame[(j+y)*W+x+i]=c;
        x+=6;
    }
}
static void blit(int x,int y,int w,int h,int stride,const Byte *p) {
    for(int j=0;j<h;++j)for(int i=0;i<w;++i) {
        const Byte *s=p+3*(j*stride+i);
        frame[(y+j)*W+x+i]=s[0]|(s[1]<<8)|(s[2]<<16);
    }
}
static void draw(void) {
    box(0,0,W,H,0xbbbbbb);box(1,1,268,22,0xe08c5e);
    text(8,8,locked?"Invalid notes file":save_failed?"Could not save notes":"Notes and reminders",32,0xffffff);
    box(247,4,16,16,0xc96832);text(252,8,"x",1,0xffffff);
    blit(1,24,W-2,6,292,edge);
    for(int i=0;i<ROWS;++i) {
        int y=TOP+STEP*i;
        box(1,y,268,21,0xffffff);box(23,y,246,21,i==active?0xfff0a9:0xffffff);
        box(1,y+21,268,1,0xe8eff4);box(22,y,1,22,0xf3c9c9);
        blit(17,y+5,12,12,12,checkbox+432*notes[i].checked);
        int off=i==active && cursor>38?cursor-38:0;
        const char *s=notes[i].text+off;
        text(30,y+7,s,39,notes[i].checked?0x777777:0);
        if(notes[i].checked) {int n=length(s);box(30,y+11,6*(n>39?39:n),1,0x444444);}
        if(i==active && !confirm)box(30+6*(cursor-off),y+5,1,13,0x444444);
        if(i==active && confirm) {box(218,y,51,21,0xff0000);text(224,y+7,"Delete",6,0xffffff);}
    }
    present(W,H);
}
static void select_row(int row) {
    if(row<0||row>=ROWS)return;
    active=row;confirm=0;
    int n=length(notes[row].text);
    if(cursor>n)cursor=n;
}
void notes_main(const char *arg) {
    path=(arg && *arg)?arg:"/SYS/NOTES.TXT";load_notes();
    left=150;top=50;geometry(0);
    const char *title="Notes and reminders";
    OS(13,35,title,length(title),0);OS(13,31,W|(H<<16),left|(top<<16),0);
    draw();
    for(;;) {
        long ev=OS(15,7,25,0,0);
        long position=OS(13,40,0,0,0);
        if(position>=0) {
            int x=position&65535,y=(position>>16)-24;
            if(y>=0 && (left!=x||top!=y)) {left=x;top=y;geometry(1);}
        }
        if(ev&6) {
            unsigned long pos=notes_pointer();
            unsigned buttons=pos>>32;
            int x=pos&65535,y=(pos>>16)&65535;
            if((buttons&256) && y<22 && x>=247 && x<263)break;
            if((buttons&768) && y>=TOP && y<TOP+STEP*ROWS) {
                int row=(y-TOP)/STEP;
                if(!locked && confirm && row==active && x>=218 && (buttons&256)) {
                    notes[row].text[0]=0;notes[row].checked=0;cursor=0;confirm=0;save_notes();
                } else {
                    int oldoff=active==row && cursor>38?cursor-38:0;
                    select_row(row);
                    if(buttons&512)confirm=1;
                    else if(!locked && x>=17 && x<29) {notes[row].checked^=1;save_notes();}
                    else {cursor=(x<30?0:(x-30)/6)+oldoff;select_row(row);}
                }
                draw();
            }
        }
        if(!(ev&1))continue;
        int key=key_event(),scan=key>>8,ch=key&255;
        if(scan&128)continue;
        if(scan==1)break;
        char *s=notes[active].text;
        int n=length(s),edited=0;
        confirm=0;
        if(scan==0x148)select_row(active-1);
        else if(scan==0x150)select_row(active+1);
        else if(scan==0x147)cursor=0;
        else if(scan==0x14f)cursor=n;
        else if(scan==0x14b && cursor) --cursor;
        else if(scan==0x14d && cursor<n) ++cursor;
        else if(!locked) {
            if(scan==57 && (notes_modifiers()&12)) {notes[active].checked^=1;edited=1;}
            else if(scan==14 && cursor) {
                --cursor;for(int i=cursor;i<n;++i)s[i]=s[i+1];edited=1;
            } else if(scan==0x153 && cursor<n) {
                for(int i=cursor;i<n;++i)s[i]=s[i+1];edited=1;
            } else if(ch>=32 && ch!=127 && n<CAP-1) {
                for(int i=n;i>=cursor;--i)s[i+1]=s[i];
                s[cursor++]=(char)ch;edited=1;
            }
            if(edited)save_notes();
        }
        draw();
    }
    if(save_failed)save_notes();
}
