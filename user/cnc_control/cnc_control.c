// CNC Control 18.12.20, native x86-64 preview. No device I/O.
#include "../cnc_editor/document.h"
typedef unsigned U;
extern long native_call(long,long,long,long,long),load_bounded(const char *,void *,long);
extern long open_file_dialog(void),poll_file_dialog(void),dialog_pid;
extern char dialog_path[];
extern unsigned long pointer(void),scroll_sample(void);
extern int key_event(void),modifiers(void),latest_text(char *);
extern void present(int,int);
extern const unsigned char *glyphs(void);
extern const U *toolbar_pixels(void);
enum { W=775,H=420,L=15,T=50,PW=384,PH=350 };
U frame[W*H];
typedef struct { NcDocument doc; char source[NC_MAX_BYTES]; } Memory;
static Memory *mem;
static struct Field { char value[4096]; int cursor,first; } fields[2];
static int menu,focus,port,dragging,dx,dy,total,printed,selected,port_choice;
static char paste[4096];
static double low[2],span[2],scale,zoom,panx,pany;
static const char *message;

static int length(const char *s) {
    int n=0;
    while(s[n]) n++;
    return n;
}
static void rect(int x,int y,int w,int h,U color) {
    for(int j=y;j<y+h;j++) for(int i=x;i<x+w;i++) frame[j*W+i]=color;
}
static void text(int x,int y,const char *s,int limit,U ink) {
    const unsigned char *font=glyphs();
    for(;*s && limit--;s++,x+=6) {
        const unsigned char *g=font+9*(unsigned char)*s;
        for(int j=0;j<9;j++) for(int i=0;i<6;i++)
            if(g[j]&(1<<i)) frame[(y+j)*W+x+i]=ink;
    }
}
static void button(int x,int y,int w,int icon,const char *label) {
    rect(x,y,w,20,0x677681);
    rect(x+1,y+1,w-2,18,0xc8d0d4);
    if(label) text(x+4,y+6,label,14,0);
    if(icon<0) return;
    const U *data=toolbar_pixels()+icon*256;
    for(int j=0;j<16;j++) for(int i=0;i<16;i++)
        frame[(y+j+2)*W+x+w-18+i]=data[j*16+i];
}
static int inside(int x,int y) {
    return x>=L && x<L+PW && y>=T && y<T+PH;
}
static int clip(double a,double b,double *start,double *end) {
    if(!a) return b>=0;
    double t=b/a;
    if(a<0) {if(t>*end) return 0; if(t>*start) *start=t;}
    else {if(t<*start) return 0; if(t<*end) *end=t;}
    return 1;
}
static void segment(double x,double y,double u,double v,U ink) {
    double a=0,b=1,d=u-x,e=v-y;
    if(!clip(-d,x,&a,&b)||!clip(d,PW-1-x,&a,&b)||
       !clip(-e,y,&a,&b)||!clip(e,PH-1-y,&a,&b)) return;
    int i=(int)(x+d*a+.5),j=(int)(y+e*a+.5);
    int k=(int)(x+d*b+.5),m=(int)(y+e*b+.5);
    int w=k>i?k-i:i-k,h=m>j?m-j:j-m,err=w-h;
    for(;;) {
        frame[(T+j)*W+L+i]=ink;
        if(i==k && j==m) return;
        int twice=err*2;
        if(twice>-h) {err-=h;i+=i<k?1:-1;}
        if(twice<w) {err+=w;j+=j<m?1:-1;}
    }
}
static void restore(void) {zoom=1;panx=pany=0;}
static void fit(void) {
    double high[2]={0,0};
    total=printed=0;
    for(int i=0;i<mem->doc.count;i++) {
        NcRow *r=&mem->doc.row[i];
        if(!r->point) continue;
        for(int j=0;j<2;j++) {
            double n=r->xy[j];
            if(!total||n<low[j]) low[j]=n;
            if(!total||n>high[j]) high[j]=n;
        }
        total++;
    }
    restore();
    if(!total) return;
    span[0]=high[0]-low[0];span[1]=high[1]-low[1];
    scale=span[0]?(PW-12)/span[0]:1;
    if(span[1] && (!span[0] || (PH-24)/span[1]<scale)) scale=(PH-24)/span[1];
    if(scale>1e12) scale=1e12;
    // A command with no following points counts as one step.
    total=0;
    for(int i=0;i<mem->doc.count;i++)
        if(mem->doc.row[i].point || i+1==mem->doc.count || !mem->doc.row[i+1].point) total++;
    printed=total/4;
}
static void preview(void) {
    rect(L,T,PW,PH,0xffffd0);
    if(!total) return;
    double x=0,y=0;
    int last=0,index=0;
    for(int i=0;i<mem->doc.count;i++) {
        NcRow *r=&mem->doc.row[i];
        if(!r->point) {
            last=0;
            if(i+1==mem->doc.count || !r[1].point) index++;
            continue;
        }
        double u=PW/2-3+panx+(r->xy[0]-low[0]-span[0]/2)*scale*zoom;
        double v=PH/2-1+pany-(r->xy[1]-low[1]-span[1]/2)*scale*zoom;
        segment(last?x:u,last?y:v,u,v,!last||index<printed?0xff0000:0x000080);
        x=u;y=v;last=1;index++;
    }
    for(int i=0;i<4;i++) {
        char n[32];
        n[nc_number(n,i<2?low[i]:span[i-2])]=0;
        int top=T+3+10*i;
        text(L+3,top,i==0?"min x: ":i==1?"min y: ":i==2?"size x: ":"size y: ",8,0);
        text(L+3+(i<2?42:48),top,n,24,0);
    }
}
static void cnc_load_file(const char *name) {
    struct Field *f=&fields[0];
    int n=length(name);
    if(n>=4096) {message="Path too long";return;}
    for(int i=0;i<=n;i++) f->value[i]=name[i];
    f->cursor=n;
    selected=0;
    long size=load_bounded(name,mem->source,NC_MAX_BYTES);
    if(size<0 || !nc_parse(&mem->doc,mem->source,size)) {
        message="Cannot read NC file";
        return;
    }
    fit();
    native_call(13,35,(long)name,n<63?n:63,0);
    message=total?"Preview only. No machine connected.":"No X/Y contours in file";
}
static void field(int i,int y,int w,const char *label) {
    struct Field *f=&fields[i];
    int chars=(w-8)/6;
    if(f->cursor<f->first) f->first=f->cursor;
    if(f->cursor>f->first+chars) f->first=f->cursor-chars;
    rect(433,y-14,11,11,0x647480);
    rect(434,y-13,9,9,0xffffff);
    if(focus==i) rect(436,y-11,5,5,0x004999);
    text(450,y-13,label,40,0);
    rect(450,y,w,18,focus==i?0x406175:0xaabbcc);
    rect(451,y+1,w-2,16,0xffffff);
    if(focus==i && selected) rect(454,y+3,(f->cursor-f->first)*6,12,0xb3d3ff);
    text(454,y+5,f->value+f->first,chars,0);
    if(focus==i) rect(454+(f->cursor-f->first)*6,y+3,1,12,0x004999);
}
static void draw(void) {
    rect(0,0,W,H,0xeaeaea);
    text(15,13,"Preview:",20,0);
    text(424,13,"Port:",20,0);
    preview();
    button(15,27,20,1,0);
    rect(50,30,350,17,0x406175);
    rect(51,31,348,15,0xc8d0d4);
    if(total) rect(51,31,348*printed/total,15,0x72b7eb);
    button(433,27,95,-1,port?"USB port":"COM 12");
    button(538,27,20,2,0);
    button(563,27,20,3,0);
    field(0,78,270,"Full file name (path):");
    field(1,121,150,"Command:");
    button(731,75,20,0,0);
    button(437,378,86,-1,"Cancel");
    button(616,378,136,4,"Run");
    text(433,354,message,54,0x406175);
    if(menu) {
        rect(433,47,95,39,0x677681);
        for(int i=0;i<2;i++) {
            rect(434,48+18*i,93,18,port_choice==i?0xd3e6f1:0xffffff);
            text(438,53+18*i,i?"USB port":"COM port 12",14,0);
        }
    }
    present(W,H);
}
static void choose_file(void) {
    selected=menu=focus=0;
    if(open_file_dialog()<0) message="Cannot open Files";
}
static void click(int x,int y) {
    if(menu) {
        menu=0;
        if(x>=433 && x<528 && y>=48 && y<84) port=(y-48)/18;
        return;
    }
    if(inside(x,y)) {dragging=1;dx=x;dy=y;return;}
    if(y>=27 && y<47) {
        if(x>=15 && x<35) restore();
        if(x>=433 && x<528) {menu=1;port_choice=port;}
        if(x>=538 && x<583) message="Preview only. No machine connected.";
    }
    if(x>=731 && x<751 && y>=75 && y<95) {choose_file();return;}
    for(int i=0;i<2;i++) {
        int top=78+i*43;
        if(x>=433 && x<(i?600:720) && y>=top-14 && y<top+18) {
            selected=0;
            focus=i;
            if(y>=top && x>=454) {
                struct Field *f=&fields[i];
                int n=length(f->value),p=f->first+(x-454+3)/6;
                f->cursor=p<n?p:n;
            }
        }
    }
    if(y>=378 && y<398) {
        if(x>=437 && x<523) message="";
        if(x>=616 && x<752) message="Preview only. No machine connected.";
    }
}
static void wheel(void) {
    unsigned long s=scroll_sample();
    int n=(int)s,x=(s>>32)&65535,y=s>>48;
    if(!inside(x,y) || !total) return;
    for(int i=0;i<32 && n;i++,n+=n>0?-1:1) {
        double z=n<0?zoom*1.25992105:zoom/1.25992105;
        if(z<=1) {restore();continue;}
        if(z>4096) break;
        double factor=z/zoom;
        panx=panx*factor+(x-L-PW/2+3)*(1-factor);
        pany=pany*factor+(y-T-PH/2+1)*(1-factor);
        zoom=z;
    }
}
static void insert_text(struct Field *f,const char *data,int size) {
    int n=selected?0:length(f->value),p=selected?0:f->cursor;
    if(size>(focus?511:4095)-n) {message="Text too long";return;}
    if(selected) f->value[0]=0;
    for(int i=n;i>=p;i--) f->value[i+size]=f->value[i];
    for(int i=0;i<size;i++) f->value[p+i]=data[i];
    f->cursor=p+size;
    selected=0;
}
static int keyboard(void) {
    int k=key_event(),scan=(k>>8)&255,ch=k&255;
    if(scan&128) return 1;
    if(scan==1) {if(!menu)return 0;menu=0;return 1;}
    if(menu) {
        if(scan==72 || scan==80) port_choice=!port_choice;
        if(scan==28) {port=port_choice;menu=0;}
        return 1;
    }
    struct Field *f=&fields[focus];
    int n=length(f->value),p=f->cursor;
    if(modifiers()&4) {
        if(scan==24) choose_file();
        if(scan==30) {selected=n!=0;f->cursor=n;}
        if((scan==46 || scan==45) && selected) {
            if(native_call(13,6,(long)f->value,n,0)<0) message="Copy failed";
            else if(scan==45) insert_text(f,"",0);
        }
        if(scan==47) {
            int size=latest_text(paste);
            if(size<=0 || size>4096) {message="Cannot paste text";return 1;}
            if(!paste[size-1]) size--;
            for(int i=0;i<size;i++) if(paste[i]<32 || paste[i]>=127) {
                message="Expected single-line ASCII text";return 1;
            }
            if(size) insert_text(f,paste,size);
        }
        return 1;
    }
    if(selected && (scan==14 || scan==83)) {insert_text(f,"",0);return 1;}
    if(ch>=32 && ch<127) {
        char letter=ch;
        insert_text(f,&letter,1);
        return 1;
    }
    if(scan!=29 && scan!=42 && scan!=54) selected=0;
    if(scan==15) focus=!focus;
    else if(scan==28 && !focus && n) cnc_load_file(f->value);
    else if(scan==71) f->cursor=0;
    else if(scan==79) f->cursor=n;
    else if(scan==75 && p) f->cursor--;
    else if(scan==77 && p<n) f->cursor++;
    else if((scan==14 && p)||(scan==83 && p<n)) {
        if(scan==14) p=--f->cursor;
        for(int i=p;i<n;i++) f->value[i]=f->value[i+1];
    }
    return 1;
}
int control_main(const char *arg) {
    long base=native_call(13,57,sizeof(Memory),0,0);
    if(base<=0) return 1;
    mem=(Memory *)base;
    if(native_call(13,31,W|(H<<16),20|(20<<16),0)<0) return 1;
    native_call(13,72,1,0,0);
    native_call(13,35,(long)"CNC Control 18.12.20",20,0);
    message="";
    if(arg && *arg) cnc_load_file(arg);
    for(;;) {
        draw();
        long event=native_call(15,27|2048,dragging?1:dialog_pid?5:-1,0,0);
        if(event<0 || (event&16)) break;
        if(dialog_pid && poll_file_dialog()==1) cnc_load_file(dialog_path);
        if((event&1) && !keyboard()) break;
        if(event&8) wheel();
        if((event&2)||dragging) {
            unsigned long p=pointer();
            int x=p&65535,y=(p>>16)&65535,flags=p>>32;
            if(flags&256) click(x,y);
            if(dragging) {
                if(inside(x,y)) {panx+=x-dx;pany+=y-dy;dx=x;dy=y;}
                if(!(flags&1)) dragging=0;
            }
        }
    }
    return 0;
}
