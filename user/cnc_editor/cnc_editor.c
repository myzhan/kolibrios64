// Native CNC_editor. The tree indexes command rows, not copies of their points.
#include "document.h"
typedef unsigned U;
typedef unsigned char Byte;
enum { L=209,T=35,MAX_IMAGE=4096 };
#define W client_width
#define H client_height
#define PW (W-L-5)
#define PH (H-T-6)
#define ROWS ((PH-32)/16)
extern long native_call(long,long,long,long,long),load_bounded(const char *,void *,long);
extern unsigned long block_pointer(void),scroll_sample(void);
extern int latest_text(char *);
extern int key_event(void),modifiers(void),encode_png(U *,int,int);
extern void present(int,int);
extern const Byte *glyphs(void);
extern const U *toolbar_pixels(void);
extern const char *choose_model(int);
extern double sine(double);
typedef struct {
    NcDocument doc; NcRow clipboard[1024];
    int index[NC_MAX_ROWS+1];
    char source[NC_MAX_BYTES],scratch[NC_MAX_BYTES],clip[4097];
} Memory;
static Memory *m;
static NcDocument *doc;
#include "../common/resize.h"
static int pending=-1,quit_requested;
static int overview,groups,cnc_group,top,used,numbers=1,active=-1,dirty;
static double cnc_scale,cnc_cx,cnc_cy,lo[2],hi[2],density=11.81102362204724;
static const char *notice="";
static int clamp(int n,int max) {return n<0?0:n>max?max:n;}
static double absval(double v) {return v<0?-v:v;}
static int begin(void) {return m->index[cnc_group];}
static int cnc_end(void) {return m->index[cnc_group+1];}
static int first(void) {return begin()+(begin()<doc->count && !doc->row[begin()].point);}
static int bounds(int whole) {
    int found=0;
    lo[0]=lo[1]=hi[0]=hi[1]=0;
    int last=whole?doc->count:cnc_end();
    for(int i=whole?0:first();i<last;i++) if(doc->row[i].point) {
        for(int a=0;a<2;a++) {
            double v=doc->row[i].xy[a];
            if(!found || v<lo[a]) lo[a]=v;
            if(!found || v>hi[a]) hi[a]=v;
        }
        found=1;
    }
    return found;
}
static void fit(void) {
    bounds(overview);
    cnc_cx=(lo[0]+hi[0])/2; cnc_cy=(lo[1]+hi[1])/2;
    double w=(hi[0]-lo[0])/(PW-20),h=(hi[1]-lo[1])/(PH-20);
    cnc_scale=1/(w>h?w:h>0?h:1);
    if(cnc_scale>10000) cnc_scale=10000;
}
static void focus(int g) {
    overview=g<0;
    cnc_group=clamp(g,groups-1);
    if(top>cnc_group) top=cnc_group;
    if(cnc_group>=top+ROWS) top=cnc_group-ROWS+1;
    active=-1;
    fit();
}
static void rebuild(int target) {
    groups=0;
    int best=0,longest=0;
    for(int i=0;i<doc->count;) {
        int start=i;
        m->index[groups]=i;
        if(!doc->row[i].point) i++;
        while(i<doc->count && doc->row[i].point) i++;
        if(i-start>longest) {best=groups;longest=i-start;}
        groups++;
    }
    if(!groups) m->index[groups++]=0;
    m->index[groups]=doc->count;
    top=0;
    focus(target<0?best:target);
}
static void title(const char *s) {
    int n=0;
    while(s[n]) n++;
    if(n>62) {s+=n-62;n=62;}
    native_call(13,35,(long)s,n,0);
}
static void cnc_load(const char *path) {
    if(!path || !*path) return;
    long n=load_bounded(path,m->scratch,NC_MAX_BYTES);
    if(n<0 || !nc_parse(doc,m->scratch,n)) {notice="Invalid or oversized NC file";return;}
    for(int i=0;i<n;i++) m->source[i]=m->scratch[i];
    doc->source=m->source;
    used=n;dirty=0;
    rebuild(-1);focus(-1);
    title(path);
}
static void save(void) {
    int n=nc_write(doc,m->scratch,NC_MAX_BYTES);
    if(n<0) {notice="Document too large";return;}
    const char *path=choose_model(1);
    if(!path) return;
    if(native_call(11,0,(long)path,(long)m->scratch,n)) notice="Unable to save";
    else {dirty=0;title(path);notice="Saved";}
}
static void box(int x,int y,int w,int h,U c) {
    for(int j=y;j<y+h;j++) for(int i=x;i<x+w;i++) frame[j*W+i]=c;
}
static void text(int x,int y,const char *s,U ink) {
    for(;*s && x+6<W;x+=6,s++) {
        const Byte *p=glyphs()+9*(Byte)*s;
        for(int j=0;j<9;j++) for(int i=0;i<6;i++)
            if(p[j]&(1<<i)) frame[(y+j)*W+x+i]=ink;
    }
}
static void number(int x,int y,double v,U ink) {
    char buf[32];
    buf[nc_number(buf,v)]=0;
    text(x,y,buf,ink);
}
static void icon(int x,int y,int id) {
    const U *pixels=toolbar_pixels()+id*256;
    for(int j=0;j<16;j++) for(int i=0;i<16;i++)
        frame[(y+j)*W+x+i]=pixels[16*j+i]&0xffffff;
}
static int tool_start;
static int tool_count(void) {return W>=519?20:(W-35)/25;}
static int toolx(int id) {
    if(tool_count()<20) return 6+25*(id-tool_start);
    return 9+25*id+(id>=3?5:0)+(id>=16?5:0);
}
static int selected(void) {
    int count=0;
    for(int i=first();i<cnc_end();i++) count+=doc->row[i].selected;
    return count;
}
static void tree(void) {
    box(9,T,196,PH,0xffffff);
    box(9,T,196,16,0xbad4ff);
    text(13,T+3,"Row",0);number(40,T+3,overview?1:cnc_group+2,0);
    text(93,T+3,"Selected",0);number(149,T+3,selected(),0);
    if(overview) text(11,T+19,"->",0);
    icon(41,T+16,20);text(59,T+19,"CNC",0);
    box(45,T+32,2,clamp(groups-top,ROWS)*16-7,0xffac00);
    for(int i=0;i<ROWS && top+i<groups;i++) {
        int g=top+i,y=T+32+16*i,id=m->index[g];
        if(!overview && g==cnc_group) {box(10,y,177,16,0xd3e6ff);text(11,y+3,"->",0);}
        box(46,y+7,10,2,0xffac00);
        icon(57,y,m->index[g+1]>id+1 || (id<doc->count && doc->row[id].point)?22:21);
        if(id>=doc->count) continue;
        NcRow *r=doc->row+id;
        char buf[19];
        int n=clamp(r->end-r->start,18);
        for(int j=0;j<n;j++) buf[j]=m->source[r->start+j];
        buf[n]=0;
        text(76,y+3,buf,0x23084d);
    }
    box(189,T,16,PH,0xbad4ff);
    box(190,T+16+(PH-48)*top/(groups>ROWS?groups-ROWS:1),14,16,0x5476aa);
    text(194,T+3,"^",0);text(194,T+PH-13,"v",0);
}
// Clip in floating point before rasterization, including deeply zoomed paths.
static void line(U *dst,int stride,int w,int h,double x,double y,double u,double v,U ink) {
    double dx=u-x,dy=v-y,low=0,high=1;
    for(int a=0;a<2;a++) {
        double p=a?y:x,d=a?dy:dx,max=(a?h:w)-1;
        if(!d) {if(p<0 || p>max) return;continue;}
        double l=-p/d,r=(max-p)/d;
        if(l>r) {double t=l;l=r;r=t;}
        if(l>low) low=l;
        if(r<high) high=r;
        if(high<low) return;
    }
    int x0=clamp(x+dx*low+0.5,w-1),y0=clamp(y+dy*low+0.5,h-1);
    int x1=clamp(x+dx*high+0.5,w-1),y1=clamp(y+dy*high+0.5,h-1);
    int ax=absval(x1-x0),ay=-absval(y1-y0),error=ax+ay;
    for(;;) {
        dst[y0*stride+x0]=ink;
        if(x0==x1 && y0==y1) break;
        int twice=2*error;
        if(twice>=ay) {error+=ay;x0+=x0<x1?1:-1;}
        if(twice<=ax) {error+=ax;y0+=y0<y1?1:-1;}
    }
}
static double px(int i) {return PW/2+(doc->row[i].xy[0]-cnc_cx)*cnc_scale;}
static double py(int i) {return PH/2-(doc->row[i].xy[1]-cnc_cy)*cnc_scale;}
static void view(void) {
    box(L,T,PW,PH,0xffffcf);
    if(overview) {
        for(int i=1;i<doc->count;i++) if(doc->row[i-1].point && doc->row[i].point)
            line(frame+T*W+L,W,PW,PH,px(i-1),py(i-1),px(i),py(i),0x80);
    } else {
        for(int i=first()+1;i<cnc_end();i++)
            line(frame+T*W+L,W,PW,PH,px(i-1),py(i-1),px(i),py(i),0x0000bb);
        // Closed contours may have identical endpoints. Keep the selected one visible.
        for(U pass=0;pass<2;pass++) for(int i=first();i<cnc_end();i++) {
            if(doc->row[i].selected!=pass) continue;
            double x=px(i),y=py(i);
            if(x<3 || x>=PW-3 || y<3 || y>=PH-3) continue;
            int a=L+(int)(x+0.5),b=T+(int)(y+0.5),sel=doc->row[i].selected;
            box(a-1-sel,b-1-sel,3+2*sel,3+2*sel,sel?0xff2200:0x0000bb);
            if(numbers && x<PW-35 && y<PH-10) number(a+2,b,i-first()+1,sel?0xe00000:0);
        }
    }
    bounds(overview);
    if(numbers) for(int i=0;i<4;i++) {
        text(L+4,T+2+i*10,((const char *[]){"min x","min y","size x","size y"})[i],0);
        number(L+50,T+2+i*10,i<2?lo[i]:hi[i-2]-lo[i-2],0);
    }
}
static void export_png(void) {
    // The original PNG exporter fits the entire object, including other groups.
    if(!bounds(1)) {notice="No path";return;}
    double minx=lo[0],maxx=hi[0],miny=lo[1],maxy=hi[1];
    double width=(maxx-minx)*density+12,height=(maxy-miny)*density+24;
    if(width>MAX_IMAGE || height>MAX_IMAGE) {notice="Reduce pixels per mm";return;}
    int w=(int)(width+0.5),h=(int)(height+0.5);
    long canvas_end=client_prefix+4L*W*H;
    long image=native_call(13,57,canvas_end+w*h*4L,0,0);
    if(image<0) {notice="No memory";return;}
    U *dst=(U *)(image+canvas_end);
    for(int k=0;k<w*h;k++) dst[k]=0xffffff;
    double x=0,y=0;
    for(int i=0;i<doc->count;i++) if(doc->row[i].point) {
        double u=3+(doc->row[i].xy[0]-minx)*density,v=h-13-(doc->row[i].xy[1]-miny)*density;
        if(i && doc->row[i-1].point) line(dst,w,w,h,x,y,u,v,0x80);
        else dst[(int)(v+0.5)*w+(int)(u+0.5)]=0xff0000;
        x=u;y=v;
    }
    const char *path=choose_model(1);
    if(path) {
        notice="PNG save failed";
        if(native_call(11,6,(long)path,0,0)>=0) {
            if(!encode_png(dst,w,h) && !native_call(11,8,0,0,0)) notice="PNG saved";
            else native_call(11,9,0,0,0);
        }
    }
    native_call(13,57,canvas_end,0,0);
}
static void select_all(int value) {
    for(int i=first();i<cnc_end();i++) doc->row[i].selected=value;
    active=-1;
}
static void select_one(int i) {
    if(first()==cnc_end()) return;
    select_all(0);
    active=i<first()?cnc_end()-1:i>=cnc_end()?first():i;
    doc->row[active].selected=1;
}
static void shift_group(int direction) {
    int dest=cnc_group+direction;
    if(dest<0 || dest>=groups || doc->row[0].point) return;
    // Rotate adjacent command blocks by reversing their rows three times.
    int a=direction<0?dest:cnc_group;
    for(int k=0;k<3;k++) {
        int i=m->index[a+(k==1)],j=m->index[a+1+(k!=0)]-1;
        for(;i<j;i++,j--) {
            NcRow tmp=doc->row[i];
            doc->row[i]=doc->row[j];
            doc->row[j]=tmp;
        }
    }
    dirty=1;rebuild(dest);
}
static void align_points(int id) {
    int axis=(id-9)/2;
    double v=0;
    int found=0;
    for(int i=first();i<cnc_end();i++) if(doc->row[i].selected) {
        double n=doc->row[i].xy[axis];
        if(!found || ((id==9 || id==12)?n<v:n>v)) v=n;
        found=1;
    }
    for(int i=first();i<cnc_end();i++) if(doc->row[i].selected) nc_set(doc->row+i,axis,v);
    dirty|=found;
}
static void optimize(void) {
    select_all(0);
    for(int i=first()+1;i+1<cnc_end();i++) {
        double *a=doc->row[i-1].xy,*b=doc->row[i].xy,*c=doc->row[i+1].xy;
        double x=c[0]-a[0],y=c[1]-a[1],u=b[0]-a[0],v=b[1]-a[1];
        double cross=x*v-y*u,len=x*x+y*y,dot=x*u+y*v;
        if(len>0 && dot>=0 && dot<=len && cross*cross<=0.0001*len) doc->row[i].selected=1;
    }
}
static void erase(void) {
    if(selected()==cnc_end()-first()) {notice="Keep at least one point";return;}
    int n=first(),last=cnc_end();
    for(int i=n;i<doc->count;i++)
        if(i>=last || !doc->row[i].selected) doc->row[n++]=doc->row[i];
    if(n!=doc->count) {dirty=1;doc->count=n;rebuild(cnc_group);}
}
static int pair(char *p,double x,double y) {
    *p='X';
    int n=1+nc_number(p+1,x);
    p[n++]=' ';p[n++]='Y';
    n+=nc_number(p+n,y);
    p[n++]='\r';p[n++]='\n';
    return n;
}
static void copy(void) {
    int n=0;
    for(int i=first();i<cnc_end();i++) if(doc->row[i].selected) {
        char buf[48];
        int len=pair(buf,doc->row[i].xy[0],doc->row[i].xy[1]);
        if(n+len>4096) {notice="Selection exceeds clipboard";return;}
        for(int j=0;j<len;j++) m->clip[n++]=buf[j];
    }
    if(n) notice=native_call(13,6,(long)m->clip,n,0)<0?"Copy failed":"Copied";
}
static void insert(const char *p,int len) {
    if(len<=0) {notice="No clipboard text";return;}
    if(len>4096) {notice="Clipboard text too large";return;}
    if(!p[len-1]) len--;
    // Validate the entire clipboard before moving any existing points.
    NcRow *rows=m->clipboard;
    int count=0;
    for(int i=0;i<len;) {
        int start=i;
        while(i<len && p[i]!='\r' && p[i]!='\n') i++;
        if(i>start) {
            if(count==1024) return;
            NcRow *r=rows+count++;
            *r=(NcRow){.start=start,.end=i};
            if(!nc_point(p,r) || r->stop[1]!=i) {notice="Expected X and Y pairs";return;}
        }
        while(i<len && (p[i]=='\r' || p[i]=='\n')) i++;
    }
    if(!count || doc->count+count>NC_MAX_ROWS || used+count*40>NC_MAX_BYTES) {
        notice="No room for points";return;
    }
    int at=cnc_end();
    select_all(0);
    for(int i=doc->count;i>at;i--) doc->row[i+count-1]=doc->row[i-1];
    for(int i=0;i<count;i++) {
        int start=used;
        used+=pair(m->source+used,rows[i].xy[0],rows[i].xy[1]);
        NcRow *r=doc->row+at+i;
        *r=(NcRow){.start=start,.end=used-2,.after=used,.selected=1,.point=1};
        nc_point(m->source,r);
    }
    doc->count+=count;dirty=1;rebuild(cnc_group);
}
static int dialog,field,replace,fields;
static char cnc_input[6][24];
static void fill(int id,double value) {
    int n=nc_number(cnc_input[id],value);
    cnc_input[id][n]=0;
}
static void prompt(int kind) {
    dialog=kind;field=0;replace=1;
    fields=kind==3?2:kind==4?1:6;
    if(kind==3) {
        int id=-1;
        for(int i=first();i<cnc_end();i++) if(doc->row[i].selected) id=i;
        fill(0,id<0?0:doc->row[id].xy[0]);fill(1,id<0?0:doc->row[id].xy[1]);
    } else if(kind==4) fill(0,density);
    else {
        fill(0,0);fill(1,0);fill(2,10);fill(3,kind==1?36:10);fill(4,0);fill(5,5);
    }
}
static void create(double *v) {
    int steps=dialog==1?(int)v[3]:4;
    if(dialog==1 && (steps<3 || steps>4096 || v[3]!=steps || v[2]<=0 ||
       absval(v[0])+v[2]>1000000 || absval(v[1])+v[2]>1000000)) {
        notice="Check radius and sides (3-4096)";return;
    }
    char *p=m->scratch;
    int n=0;
    const char *header="G0 M3 Z";
    while(*header) p[n++]=*header++;
    n+=nc_number(p+n,v[5]);p[n++]='\r';p[n++]='\n';
    for(int i=0;i<=steps;i++) {
        double x,y;
        if(dialog==1) {
            double t=6.283185307179586*(i%steps)/steps;
            x=v[0]+v[2]*sine(t+1.5707963267948966);
            y=v[1]+v[2]*sine(t);
        } else {
            x=v[i==1 || i==2?2:0];y=v[i==2 || i==3?3:1];
        }
        if(!i) {
            p[n++]='G';p[n++]='0';p[n++]=' ';
            n+=pair(p+n,x,y);
            header="G1 F100 Z";
            while(*header) p[n++]=*header++;
            n+=nc_number(p+n,v[4]);p[n++]='\r';p[n++]='\n';
        }
        n+=pair(p+n,x,y);
    }
    header="G0 M5 Z";
    while(*header) p[n++]=*header++;
    n+=nc_number(p+n,v[5]);p[n++]='\r';p[n++]='\n';
    for(int i=0;i<n;i++) m->source[i]=p[i];
    nc_parse(doc,m->source,n);used=n;
    rebuild(-1);dirty=1;dialog=0;title("CNC editor");
}
static void accept(void) {
    double v[6]={0};
    for(int i=0;i<fields;i++) {
        int n=0;
        while(cnc_input[i][n]) n++;
        if(nc_decimal(cnc_input[i],0,n,v+i)!=n) {
            field=i;replace=1;notice="Invalid number";return;
        }
    }
    if(dialog<=2) {create(v);return;}
    if(dialog==4) {
        if(v[0]<=0) {notice="Positive scale required";return;}
        density=v[0];
    } else if(selected()==1) {
        for(int i=first();i<cnc_end();i++) if(doc->row[i].selected) {
            nc_set(doc->row+i,0,v[0]);nc_set(doc->row+i,1,v[1]);
        }
        dirty=1;
    } else {
        char buf[48];
        int n=pair(buf,v[0],v[1]);
        insert(buf,n);
    }
    dialog=0;
}
static void button(int x,int y,int w,const char *s,int on) {
    box(x,y,w,21,0x4c6075);
    box(x+1,y+1,w-2,19,on?0xb3d3ff:0xeeeeee);
    text(x+7,y+6,s,0);
}
// Keep the active field accessible even when only one row fits.
static int form_rows(void) {return 1+clamp((H-96)/23,5);}
static int form_start(void) {return field<form_rows()?0:field-form_rows()+1;}
static int form_x(void) {return (W-248)/2;}
static int form_y(void) {
    int margin=(H-(91+23*(form_rows()-1)))/2;
    return margin-clamp(margin-2,18);
}
static void draw(void) {
    box(0,0,W,H,0xddd8d0);
    if(tool_count()==20) tool_start=0;
    else button(W-27,5,21,tool_start+tool_count()>=20?"<":">",0);
    for(int i=tool_start;i<20 && i<tool_start+tool_count();i++) {
        int x=toolx(i);
        button(x,5,21,"",i==3 && numbers);
        icon(x+2,7,i);
    }
    if(dirty && W>=580) text(W-68,11,"Modified",0x882211);
    tree();view();
    if(pending>=0) {
        int x=form_x(),y=(H-74)/2;
        box(x-5,y,258,74,0x34455e);
        box(x-4,y+1,256,72,0xeeeeee);
        text(x+8,y+12,"Save changes before continuing?",0);
        button(x,y+37,72,"Save",1);
        button(x+80,y+37,78,"Discard",0);
        button(x+166,y+37,82,"Cancel",0);
    } else if(dialog) {
        int x=form_x(),y=form_y(),rows=form_rows(),first_row=form_start();
        int bottom=y+30+23*rows+6;
        box(x-8,y-2,264,bottom-y+26,0x34455e);
        box(x-7,y-1,262,bottom-y+24,0xeeeeee);
        if(dialog<=2) {
            button(x,y,110,"Circle",dialog==1);
            button(x+126,y,122,"Rectangle",dialog==2);
        } else text(x,y+6,dialog==4?"PNG resolution":selected()==1?"Edit point":"New point",0);
        for(int i=first_row;i<fields && i<first_row+rows;i++) {
            const char *s=dialog==4?"Pixels/mm":dialog==3?(i?"Y":"X"):
                i==0?"X0":i==1?"Y0":i==2?(dialog==1?"Radius":"X1"):
                i==3?(dialog==1?"Sides":"Y1"):i==4?"Z0":"Z1";
            int row=y+30+23*(i-first_row);
            text(x,row+5,s,0);
            box(x+80,row,165,20,i==field?0x2058ad:0xffffff);
            text(x+84,row+5,cnc_input[i],i==field?0xffffff:0);
        }
        button(x,bottom,105,"OK",0);button(x+126,bottom,120,"Cancel",0);
    }
    if(*notice) {box(9,H-18,W-24,16,0xf8f8f8);text(14,H-15,notice,0x602000);}
    draw_grip();
    present(W,H);
}
static void perform(int id) {
    notice="";
    if(overview && id>=4 && id<=16) {notice="Choose a command in the tree";return;}
    switch(id) {
    case 0: prompt(1);break;
    case 1: cnc_load(choose_model(0));break;
    case 2: save();break;
    case 3: numbers=!numbers;break;
    case 4: case 5: shift_group(id==4?-1:1);break;
    case 6: prompt(3);break;
    case 7: case 8: dirty|=!!nc_shift(doc,first(),cnc_end(),id==7?-1:1);active=-1;break;
    case 9: case 10: case 11: case 12: align_points(id);break;
    case 13: optimize();break;
    case 14: copy();break;
    case 15: insert(m->clip,latest_text(m->clip));break;
    case 16: erase();break;
    case 17: fit();break;
    case 18: export_png();break;
    case 19: prompt(4);break;
    case 20: quit_requested=1;break;
    }
}
static void tool(int id) {
    if(dirty && (id==0 || id==1 || id==20)) {
        pending=id;
        notice="";
    } else perform(id);
}
static void confirm(int choice) {
    int id=pending;
    pending=-1;
    if(choice==2) return;
    if(!choice) {
        save();
        if(dirty) return;
    }
    // Opening/creating may still be cancelled. Only a successful replacement
    // should discard the existing document or change its dirty flag.
    perform(id);
}
static void zoom(int in,int x,int y) {
    double old=cnc_scale;
    if(in && cnc_scale<10000) cnc_scale*=1.25992105;
    if(!in && cnc_scale>0.00001) cnc_scale/=1.25992105;
    double delta=1/old-1/cnc_scale;
    cnc_cx+=(x-PW/2)*delta;
    cnc_cy-=(y-PH/2)*delta;
}
static void wheel(void) {
    unsigned long sample=scroll_sample();
    int n=(int)sample,x=(sample>>32)&65535,y=sample>>48;
    if(dialog || pending>=0 || !n) return;
    if(x>=9 && x<205 && y>=T && y<T+PH) {
        top=clamp(top+n,groups>ROWS?groups-ROWS:0);
    } else if(x>=L && x<L+PW && y>=T && y<T+PH) {
        for(int i=0;i<32 && n;i++,n+=n<0?1:-1) zoom(n<0,x-L,y-T);
    }
}
static int keyboard(void) {
    int key=key_event(),scan=(key>>8)&255,ch=key&255;
    notice="";
    if(pending>=0) {
        if(scan==1) confirm(2);
        else if(scan==28 || scan==31) confirm(0);
        else if(scan==32) confirm(1);
        return 1;
    }
    if(dialog) {
        char *s=cnc_input[field];
        int n=0;
        while(s[n]) n++;
        if(scan==1) dialog=0;
        else if(scan==28) accept();
        else if(scan==15 || scan==80 || scan==72) {field=(field+(scan==72?fields-1:1))%fields;replace=1;}
        else if(scan==14 && n) {s[n-1]=0;replace=0;}
        else if(nc_digit(ch) || ch=='.' || ch=='-') {
            if(replace) {n=0;replace=0;}
            if(n<22) {s[n]=ch;s[n+1]=0;}
        }
        return 1;
    }
    if((modifiers()&4) || (ch>0 && ch<=26 && scan!=28 && scan!=14 && scan!=15)) {
        if(scan==49) tool(0);
        if(scan==24) tool(1);
        if(scan==31) tool(2);
        if(scan==30 && !overview) select_all(1);
        if(scan==46) tool(14);
        if(scan==47) tool(15);
    } else if(scan==1) tool(20);
    else if(scan==60) tool(2);
    else if(scan==61) tool(1);
    else if(scan==28) tool(6);
    else if(scan==83) tool(16);
    else if(scan==71) fit();
    else if(scan==73 || scan==81) focus((overview?-1:cnc_group)+(scan==73?-1:1));
    else if(!overview && (scan==72 || scan==75)) select_one(active<0?cnc_end()-1:active-1);
    else if(!overview && (scan==77 || scan==80)) select_one(active<0?first():active+1);
    else if(scan==12 || scan==13) zoom(scan==13,PW/2,PH/2);
    return 1;
}
static int dragging,sx,sy;
static int pointer(void) {
    unsigned long e=block_pointer();
    U flags=e>>32;
    int x=e&65535,y=e>>16&65535;
    if((U)e==~0u) {dragging=0;return 0;}
    if(dragging && !(flags&768)) {
        if(dragging==2) {
            cnc_cx-=(x-sx)/cnc_scale;cnc_cy+=(y-sy)/cnc_scale;sx=x;sy=y;
        } else if(dragging==1) {
            if(flags&1) return 0;
            for(int i=first();i<cnc_end();i++) {
                double a=px(i)+L,b=py(i)+T;
                if(a>=(sx<x?sx:x)-3 && a<=(sx>x?sx:x)+3 &&
                   b>=(sy<y?sy:y)-3 && b<=(sy>y?sy:y)+3) {
                    doc->row[i].selected^=1;active=i;
                }
            }
        } else if(groups>ROWS) {
            top=clamp((y-T-24)*(groups-ROWS)/(PH-48),groups-ROWS);
        }
        if(!(flags&1)) dragging=0;
        return 1;
    }
    if(!(flags&768)) return 0;
    notice="";dragging=0;
    if((flags&512) && (pending>=0 || dialog || x<L || y<T)) return 0;
    if(pending>=0) {
        x-=form_x();y-=(H-74)/2;
        if(y>=37 && y<58 && x>=0 && x<248) {
            if(x<72) confirm(0);
            else if(x>=80 && x<158) confirm(1);
            else if(x>=166) confirm(2);
        }
    } else if(dialog) {
        x-=form_x();y-=form_y();
        int bottom=36+23*form_rows();
        if(dialog<=2 && y>=0 && y<21 && x>=0 && x<248) prompt(x<121?1:2);
        else if(y>=30 && y<bottom-6 && x>=80 && x<245) {
            int i=form_start()+(y-30)/23;
            if(i<fields) {field=i;replace=1;}
        } else if(y>=bottom && y<bottom+21 && x>=0 && x<246) {
            if(x<111) accept();else dialog=0;
        }
    } else if(y>=5 && y<26) {
        if(tool_count()<20 && x>=W-27) tool_start=tool_start+tool_count()>=20?0:tool_start+tool_count();
        else for(int i=tool_start;i<20 && i<tool_start+tool_count();i++)
            if(x>=toolx(i) && x<toolx(i)+21) {tool(i);break;}
    } else if(x>=189 && x<205 && y>=T && groups>ROWS) {
        int n=groups-ROWS;
        if(y<T+16 || y>=T+PH-16) top=clamp(top+(y<T+16?-1:1),n);
        else {top=clamp((y-T-24)*n/(PH-48),n);dragging=3;}
    } else if(x>=9 && x<189 && y>=T+16 && y<T+32) {
        focus(-1);
    } else if(x>=9 && x<189 && y>=T+32 && y<T+PH) {
        int g=top+(y-T-32)/16;
        if(g<groups && g<top+ROWS) focus(g);
    } else if(x>=L && x<L+PW && y>=T && y<T+PH) {
        if(flags&256) {
            sx=x;sy=y;
            int keys=modifiers();
            dragging=!overview && (keys&4)?1:2;
            if(dragging==1 && !(keys&3)) select_all(0);
        }
        else if(!overview) {
            if(!(modifiers()&3)) select_all(0);
            for(int i=first();i<cnc_end();i++) {
                if(absval(px(i)+L-x)+absval(py(i)+T-y)<=7) {
                    doc->row[i].selected^=1;
                    active=i;
                }
            }
        }
    }
    return 1;
}
void cnc_main(const char *arg) {
    long base=create_canvas(sizeof(Memory),598,386,269,96);
    if(base<0) return;
    m=(Memory *)base;doc=&m->doc;
    nc_parse(doc,m->source,0);
    rebuild(-1);cnc_load(arg);
    native_call(13,72,1,0,0);
    int refresh=1;
    while(!quit_requested) {
        if(refresh) draw();
        long event=native_call(15,31|(retry_resize?0:RESIZE_EVENT),dragging?1:retry_resize?25:-1,0,0);
        if(event<0) break;
        refresh=event&9;
        if(((event&RESIZE_EVENT) || retry_resize) && resize_canvas()) {
            dragging=0;
            top=clamp(top,groups>ROWS?groups-ROWS:0);
            if(!overview && cnc_group>=top+ROWS) top=cnc_group-ROWS+1;
            fit();
            refresh=1;
        }
        if((event&1) && !keyboard()) break;
        if(event&16) {
            dragging=dialog=0;
            tool(20);
            refresh=1;
            continue;
        }
        if(event&8) wheel();
        if((event&6) || dragging) refresh|=pointer();
    }
}
