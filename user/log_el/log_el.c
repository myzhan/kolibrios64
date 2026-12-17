// Native LogEl circuit editor and simulator, programs/media/log_el.
#include "circuit.h"
#include "../common/media.h"
extern const Byte *toolbar_pixels(void);
extern const char *choose_model(int);
extern void tool_cursor(int);
extern long load_bounded(const char *,void *,long);
enum {W=580,H=390,X=170,Y=35,VW=395,VH=340};
typedef struct {
    Circuit model[2];
    int node[CELLS];
    unsigned canvas[W*H];
    char file[FILE_CAP+1];
} Memory;
static Memory *mem;
unsigned *frame;
static Circuit *c,*other;
static int zoom=3,ox,oy,mode,running,fast,interval=4,drag;
static int nodes,rebuild=1;
static int kind,first,selected,scroll,collapsed,focus;
static Pos start,prev;
static unsigned colors[]={0,0x0080ff,0xff0000,0x0000c0,0x808080,0xffffff,0x800000};
static unsigned body[TYPES];
static const char *notice="";
static const char *groups[]={"elements","captions","points"};
extern int get_setting(const char *,const char *,char *,int,char *,int);
static int option(int n,const char *section,const char *key,int fallback,int rgb) {
    char text[64];
    if(n<=0 || !get_setting(section,key,mem->file,n,text,sizeof text)) return fallback;
    int result=0;
    const char *p=text;
    for(int i=0;i<(rgb?3:1);i++) {
        while(*p==' ' || *p=='\t') p++;
        if(*p<'0' || *p>'9') return fallback;
        int c=0;
        while(*p>='0' && *p<='9') {
            c=10*c+*p++-'0';
            if(c>(rgb?255:65535)) return fallback;
        }
        result=result*256+c;
        while(*p==' ' || *p=='\t') p++;
        if(rgb && i!=2 && *p++!=',') return fallback;
    }
    return *p && *p!=';' && *p!='#'?fallback:result;
}
static int clamp(int i,int hi) {return i<0?0:i>hi?hi:i;}
static int bounded(int i,int lo,int hi) {return lo+clamp(i-lo,hi-lo);}
static void settings(void) {
    int n=load_bounded("/KOLIBRIOS/MEDIA/LOG_EL/LOG_EL.INI",mem->file,8192);
    const char *keys[]={"","s0","s1","s2","captions","background","border"};
    for(int i=1;i<=6;i++) colors[i]=option(n,"Colors",keys[i],colors[i],1);
    for(int i=0;i<TYPES;i++) body[i]=option(n,"Colors",specs[i].name,0x8080ff,1);
    interval=bounded(option(n,"Options","signal_moves",4,0),1,64);
    fast=option(n,"Options","fast_mode",0,0)!=0;
}
static void center(void) {ox=(VW-c->w*zoom)/(2*zoom);oy=(VH-c->h*zoom)/(2*zoom);}
static void select_tool(int i) {
    mode=i;drag=0;
    tool_cursor((int[]){-1,0,1,3,-1,2}[i]);
}
static void filename(const char *path) {
    int n=0;
    while(path[n]) n++;
    if(n>63) {path+=n-63;n=63;}
    native_call(13,35,(long)path,n,0);
}
static void open_doc(const char *path) {
    if(!path || !*path) return;
    long len=load_bounded(path,mem->file,FILE_CAP);
    if(len<=0) {notice="Cannot read";return;}
    mem->file[len]=0;
    if(!parse(other,mem->file)) {notice="Invalid file";return;}
    Circuit *tmp=c;c=other;other=tmp;
    selected=scroll=running=collapsed=0;
    select_tool(0);center();notice="";rebuild=1;filename(path);
}
static void save_doc(void) {
    const char *path=choose_model(1);
    if(!path) return;
    int n=serialize(c,mem->file);
    if(n && !native_call(11,0,(long)path,(long)mem->file,n)) {notice="Saved";filename(path);}
    else notice="Save failed";
}
static int text(int x,int y,const char *s,unsigned color,int right) {
    for(;*s && x+6<=right;s++,x+=6) {
        const Byte *p=glyphs()+9*(Byte)*s;
        for(int j=0;j<9;j++) for(int i=0;i<6;i++)
            if(p[j]&(1<<i)) frame[(y+j)*W+x+i]=color;
    }
    return x;
}
static int num(int x,int y,int v,unsigned ink) {
    char s[12];int k=11;s[k]=0;
    do {s[--k]='0'+v%10;v/=10;} while(v);
    return text(x,y,s+k,ink,W);
}
static void icon(int x,int y,int id) {
    const Byte *p=toolbar_pixels()+id*768;
    for(int j=0;j<16;j++) for(int i=0;i<16;i++,p+=3)
        frame[(y+j)*W+x+i]=(p[0]<<16)|(p[1]<<8)|p[2];
}
static int tx(int row,int i) {
    if(row==0) return 5+25*i+5*(i>=3)+5*(i>=10);
    return 5+25*i+5*(i>=(row==1?2:1));
}
static int ty(int row) {return row==0?5:row==1?35:60;}
static int group_count(int group) {return (collapsed&(1<<group))?0:group==2?nodes:group?c->nl:c->ng;}
static int total(void) {return 3+group_count(0)+group_count(1)+group_count(2);}
static int group_row(int group) {return group==2?group_count(0)+group_count(1)+2:group?group_count(0)+1:0;}
static int selected_label(void) {return selected<group_row(2)?selected-group_row(1)-1:-1;}
static void select_row(int n) {
    selected=clamp(n,total()-1);
    scroll=bounded(scroll,selected>9?selected-9:0,selected);
    focus=1;
}
static void list(int bottom) {
    int y=bottom?170:85,h=bottom?170:80,n=bottom?total():TYPES;
    int pos=bottom?scroll:first;
    rect(W,5,y,145,h,0x8080ff);
    for(int i=0;i<h/16 && i+pos<n;i++) {
        int k=i+pos,j=y+i*16;
        if(k==(bottom?selected:kind)) icon(5,j,30);
        if(!bottom) {
            icon(21,j,28);
            text(38,j+4,specs[k].name,0xffffff,150);
            continue;
        }
        int group=k>=group_row(2)?2:k>=group_row(1),idx=k-group_row(group)-1;
        if(idx<0) {
            text(22,j+4,(collapsed&(1<<group))?"+":"-",0,36);
            icon(37,j,25);
            text(55,j+4,groups[group],0xffffff,150);
        } else {
            if(group==2) {
                int key=mem->node[idx];
                icon(53,j,26);
                int x=num(71,j+4,key%SIDE,0xffffff);
                x=num(x+6,j+4,key/SIDE,0xffffff);
                num(x+6,j+4,c->mask[key]&15,0xffffff);
                continue;
            }
            icon(53,j,28+group);
            Pos p=group?c->label[idx].at:c->gate[idx].at;
            int x=num(71,j+4,p.x,0xffffff);
            x=num(x+6,j+4,p.y,0xffffff);
            if(group) {
                Label *l=c->label+idx;
                x=text(x+6,j+4,(char[]){l->state,0},0xffffff,150);
                text(x+6,j+4,l->name,0xffffff,150);
            } else text(x+6,j+4,specs[c->gate[idx].type].name,0xffffff,150);
        }
    }
    rect(W,150,y,16,h,0xbbddff);
    button(W,150,y,16,16,0x0000ff);button(W,150,y+h-16,16,16,0x0000ff);
    text(155,y+4,"^",0xffffff,166);text(155,y+h-12,"v",0xffffff,166);
    int extra=n-h/16;
    button(W,150,y+16+(extra>0?(h-48)*clamp(pos,extra)/extra:0),16,16,0x0000ff);
}
static void box(int x,int y,int w,int h,unsigned ink) {
    int x1=clamp(x+w,VW),y1=clamp(y+h,VH);
    x=clamp(x,VW);y=clamp(y,VH);
    if(x1>x && y1>y) rect(W,X+x,Y+y,x1-x,y1-y,ink);
}
static void block(Pos p,unsigned ink) {box((ox+p.x)*zoom,(oy+p.y)*zoom,zoom,zoom,ink);}
static void draw(void) {
    rect(W,0,0,W,H,0xc8c8c8);
    for(int row=0;row<3;row++) for(int i=0;i<(row?6:15);i++) {
        int x=tx(row,i),y=ty(row);
        int down=(row==2 && mode==i) || (!row && i==3 && running);
        button(W,x,y,20,20,down?0x607f96:0xbcd7ea);
        if(row==1 && i<2) num(x+7,y+6,i,0);
        else icon(x+2,y+2,!row?i:row==1?13+i:19+i);
    }
    if(rebuild) {
        int insulated;
        map_points(c,&insulated);
        nodes=0;
        for(int i=0;i<CELLS;i++) if(c->mask[i]) mem->node[nodes++]=i;
        selected=clamp(selected,total()-1);
        scroll=clamp(scroll,total()>10?total()-10:0);
        rebuild=0;
    }
    list(0);list(1);
    rect(W,X,Y,VW,VH,colors[5]);
    int x=ox*zoom,y=oy*zoom,w=c->w*zoom,h=c->h*zoom;
    box(x-1,y-1,w+2,1,colors[6]);box(x-1,y+h,w+2,1,colors[6]);
    box(x-1,y,1,h,colors[6]);box(x+w,y,1,h,colors[6]);
    int count=0;
    for(int j=0;j<c->h;j++) for(int i=0;i<c->w;i++) {
        int v=c->cell[j*SIDE+i];
        if(v) {count++;block((Pos){i,j},colors[v]);}
    }
    for(int i=0;i<c->ng;i++) {
        Gate *g=c->gate+i;
        const Spec *s=specs+g->type;
        for(int j=0;j<s->h;j++) for(int k=0;k<s->w;k++)
            block(shift_pos(g->at,g->angle,k,j),body[g->type]);
        for(int out=0;out<2;out++) for(int j=0;j<pin_count(g,out);j++) {
            Pos p=pin(g,j,out);
            for(int k=1;k<=1+out;k++) block(shift_pos(p,g->angle,out?-k:k,0),body[g->type]);
        }
    }
    for(int i=0;i<c->nl;i++) {
        Label *l=c->label+i;
        int a=(l->at.x+ox)*zoom+zoom+1,b=(l->at.y+oy)*zoom;
        if(a>=0 && b>=0 && b+9<=VH) text(X+a,Y+b,l->name,colors[4],X+VW);
    }
    num(text(400,4,"Zoom: ",0,W),4,zoom,0);
    num(text(400,13,"Points: ",0,W),13,count,0);
    x=num(text(400,22,"Size: ",0,W),22,c->w,0);
    num(text(x,22,"x",0,W),22,c->h,0);
    text(490,4,running?"Running":notice,0,W);
    present(W,H);
}
static void move_objects(int all,int dx,int dy) {
    int idx=selected_label();
    rebuild=1;
    if(!all && selected>group_row(2)) {
        int key=mem->node[selected-group_row(2)-1];
        Pos p={key%SIDE+dx,key/SIDE+dy};
        if(!inside(c,p) || cell(c,p)) return;
        c->cell[index_of(p)]=c->cell[key];c->cell[key]=0;
    } else if(!all) {
        Pos *p=selected>0 && selected<=group_count(0)?&c->gate[selected-1].at:
            idx>=0 && idx<c->nl?&c->label[idx].at:0;
        if(p) {
            Pos q=shift_pos(*p,0,dx,dy);
            if(inside(c,q)) *p=q;
        }
    } else {
        for(int i=0;i<c->ng;i++) if(!inside(c,shift_pos(c->gate[i].at,0,dx,dy))) return;
        for(int i=0;i<c->nl;i++) if(!inside(c,shift_pos(c->label[i].at,0,dx,dy))) return;
        for(int y=0;y<c->h;y++) for(int x=0;x<c->w;x++)
            if(c->cell[y*SIDE+x] && !inside(c,(Pos){x+dx,y+dy})) return;
        for(int i=0;i<c->ng;i++) c->gate[i].at=shift_pos(c->gate[i].at,0,dx,dy);
        for(int i=0;i<c->nl;i++) c->label[i].at=shift_pos(c->label[i].at,0,dx,dy);
        for(int i=0;i<CELLS;i++) {
            int k=dx+dy>0?CELLS-1-i:i;
            c->cell[k]=cell(c,(Pos){k%SIDE-dx,k/SIDE-dy});
        }
    }
    terminals(c);
}
static void action(int row,int i) {
    notice="";
    if(row==1 && i<2) {
        int j=selected_label();
        if(j>=0 && j<c->nl && c->label[j].state!='n') c->label[j].state=i?'o':'z';
        return;
    }
    if(!row && i==3) {
        running=!running;stop(c);select_tool(0);terminals(c);return;
    }
    if(!row && i>=4 && i<=10) {
        if(i<=5) zoom=bounded(zoom+(i==4?1:-1),1,16);
        if(i==6 || i==7) ox=bounded(ox+(i==6?5:-5),-c->w,VW/zoom);
        else if(i==8 || i==9) oy=bounded(oy+(i==8?5:-5),-c->h,VH/zoom);
        else center();
        return;
    }
    if(running) return;
    if(row==2) {select_tool(i);return;}
    if(row==1 || i>=11) {
        int d=i-(row==1?2:11);
        move_objects(!row,(d==1)-(d==0),(d==3)-(d==2));return;
    }
    if(i==0) {filename("Logic elements 13.02.16");rebuild=1;parse(c,"size 192 128");selected=scroll=collapsed=0;select_tool(0);center();}
    if(i==1) open_doc(choose_model(0));
    if(i==2) save_doc();
}
static void select_type(int n) {
    kind=clamp(n,TYPES-1);
    first=bounded(first,kind>4?kind-4:0,kind);
    focus=0;
}
static void pick_list(int x,int y,int group) {
    int top=group?170:85,h=group?170:80;
    if(y<top || y>=top+h) return;
    if(x>=150) {
        int max=(group?total():TYPES)-h/16;
        int *v=group?&scroll:&first;
        *v=max<=0?0:clamp(y<top+16?*v-1:y>=top+h-16?*v+1:(y-top-16)*max/(h-32),max);
    } else if(!group) select_type(first+(y-top)/16);
    else {
        int n=scroll+(y-top)/16;
        if(n>=total()) return;
        int g=n>=group_row(2)?2:n>=group_row(1);
        if(n==group_row(g)) collapsed^=1<<g;
        select_row(n);
    }
}
static int hit(Pos p) {
    for(int i=c->ng-1;i>=0;i--) {
        Gate *g=c->gate+i;
        Pos q=shift_pos((Pos){0,0},-g->angle,p.x-g->at.x,p.y-g->at.y);
        if((unsigned)q.x<(unsigned)specs[g->type].w && (unsigned)q.y<(unsigned)specs[g->type].h) return i;
    }
    return -1;
}
static void edit(Pos p,int right) {
    int i=hit(p);
    if(mode && !running) rebuild=1;
    if(!mode || running) {
        for(int j=0;j<c->nl;j++) {
            Pos q=c->label[j].at;
            if(q.x==p.x && q.y==p.y) {
                collapsed&=~2;select_row(group_row(1)+1+j);return;
            }
        }
        if(i>=0) {collapsed&=~1;select_row(i+1);}
    } else if(mode==3) {
        if(right) {
            if(i<0) return;
            c->gate[i].angle=(c->gate[i].angle+1)&3;
        } else {
            if(c->ng==OBJECTS) return;
            i=c->ng++;c->gate[i]=(Gate){p,0,kind};
        }
        collapsed&=~1;select_row(i+1);terminals(c);
    } else if(mode==4) {
        if(c->nl==OBJECTS) return;
        int j=c->nl++;
        Label *l=c->label+j;
        l->at=p;l->state=right?'n':'z';
        l->name[0]=right?'Y':'X';
        l->name[1]='0'+j/1000;l->name[2]='0'+j/100%10;
        l->name[3]='0'+j/10%10;l->name[4]='0'+j%10;l->name[5]=0;
        collapsed&=~2;select_row(group_row(1)+1+j);terminals(c);
    } else if(mode==2) {
        if(!right) c->cell[index_of(p)]=CROSS;
        else if(cell(c,p)==CROSS) c->cell[index_of(p)]=LOW;
    } else {
        if(__builtin_abs(p.x-start.x)>=__builtin_abs(p.y-start.y)) p.y=start.y;
        else p.x=start.x;
        Pos q=prev;
        for(;;) {
            int k=index_of(q);
            if(mode==5 || right) c->cell[k]=EMPTY;
            else if(!c->cell[k]) c->cell[k]=LOW;
            if(q.x==p.x && q.y==p.y) break;
            if(q.x!=p.x) q.x+=q.x<p.x?1:-1;
            else q.y+=q.y<p.y?1:-1;
        }
        prev=p;
    }
}
static int pointer(void) {
    unsigned long event=block_pointer();
    int x=event&65535,y=event>>16&65535,f=event>>32;
    if(f&768) {
        drag=0;
        for(int row=0;row<3;row++) if(y>=ty(row) && y<ty(row)+20)
            for(int i=0;i<(row?6:15);i++) if(x>=tx(row,i) && x<tx(row,i)+20) {
                action(row,i);return 1;
            }
        if(x>=5 && x<166 && y>=85) {pick_list(x,y,y>=170);return 1;}
    } else if(!drag) return 0;
    if(x<X || y<Y || x>=X+VW || y>=Y+VH) {drag=0;return 0;}
    Pos p={(x-X)/zoom-ox,(y-Y)/zoom-oy};
    if(!inside(c,p)) {drag=0;return 0;}
    if(f&768) {
        start=prev=p;
        if(mode==1 || mode==5 || mode==2) drag=(f&512)?2:1;
    }
    edit(p,(f&512) || drag==2);
    if(!(drag&f)) drag=0;
    return 1;
}
void log_el_main(const char *arg) {
    long base=native_call(13,57,sizeof(Memory),0,0);
    if(base<0) return;
    mem=(Memory *)base;frame=mem->canvas;c=mem->model;other=c+1;
    c->w=192;c->h=128;
    settings();center();open_doc(arg);
    int redraw=1;
    for(;;) {
        if(redraw) draw();
        long e=native_call(15,15,drag||running?1:-1,0,0);
        if(e<0) return;
        redraw=e!=0;
        if(e&1) {
            int key=key_event(),scan=key>>8&255;
            if(scan==1) return;
            if(scan==72 || scan==80) {
                int d=scan==72?-1:1;
                if(focus) select_row(selected+d);else select_type(kind+d);
            }
            if(scan==57) action(0,3);
            if(scan==60 || scan==61) action(0,scan==60?2:1);
            if(scan==11 || scan==2) action(1,scan==2);
        }
        if(e&8) {
            int step=(int)native_call(13,50,0,0,0)<0?-1:1;
            unsigned long p=block_pointer();
            if((p&65535)>=X) action(0,step<0?4:5);
            else if(((p>>16)&65535)<170) select_type(kind+step);
            else select_row(selected+step);
        }
        if((e&6)||drag) redraw|=pointer();
        if(running) {
            for(int i=0;i<(fast?interval:1);i++) tick(c,interval);
            redraw=1;
        }
    }
}
