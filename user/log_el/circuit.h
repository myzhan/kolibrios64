// IgorA's LogEl 13.02.16 text format and discrete signal model.
typedef unsigned char Byte;
enum { SIDE=512, CELLS=SIDE*SIDE, OBJECTS=1024, PULSES=3000, TYPES=12,
       EMPTY=0, LOW=1, HIGH=2, CROSS=3, FILE_CAP=4*1024*1024 };
typedef struct {int x,y;} Pos;
typedef struct {Pos at; int angle,type;} Gate;
typedef struct {Pos at; char state,name[48];} Label;
typedef struct {Pos at; int dir,value;} Pulse;
typedef struct {
    int w,h,ng,nl,np,ticks;
    Gate gate[OBJECTS];
    Label label[OBJECTS];
    Pulse pulse[PULSES];
    Byte cell[CELLS],mask[CELLS];
} Circuit;
typedef struct {const char *name; int w,h,count,out;} Spec;
static const Spec specs[TYPES]={
    {"or[2]",5,5,2,2},{"or[3]",5,7,3,3},{"or[4]",5,9,4,4},
    {"and[2]",5,5,2,2},{"and[3]",5,7,3,3},{"and[4]",5,9,4,4},{"and[5]",5,11,5,5},
    {"not",3,3,1,1},{"xor",5,5,2,2},{"sm[1]",7,7,3,1},
    {"ms[2]",7,14,6,6},{"ms[2]e",7,17,7,8}
};
static int logic(int type,int bits) {
    switch(type) {
    case 0:case 1:case 2:return bits!=0;
    case 3:case 4:case 5:case 6:return bits==(1<<specs[type].count)-1;
    case 7:return !bits;
    case 8:return bits==1 || bits==2;
    case 9:return (int[]){0,2,2,1,2,1,1,3}[bits];
    case 11:if(!(bits&64)) return 0;
    }
    return (bits>>((bits>>4)&3))&1;
}
static int inside(Circuit *c,Pos p) {
    return (unsigned)p.x<(unsigned)c->w && (unsigned)p.y<(unsigned)c->h;
}
static int index_of(Pos p) {return p.y*SIDE+p.x;}
static Byte cell(Circuit *c,Pos p) {return inside(c,p)?c->cell[index_of(p)]:0;}
static Pos shift_pos(Pos p,int a,int x,int y) {
    switch(a&3) {
    case 0:return (Pos){p.x+x,p.y+y};
    case 1:return (Pos){p.x+y,p.y-x};
    case 2:return (Pos){p.x-x,p.y-y};
    default:return (Pos){p.x-y,p.y+x};
    }
}
static Pos pin(Gate *g,int n,int output) {
    const Spec *s=specs+g->type;
    int y=n*2+1;
    if(g->type>=10) y=(int[]){1,3,5,7,10,12,15}[n];
    return shift_pos(g->at,g->angle,output?s->w+2:-2,output?s->out+4*n:y);
}
static int pin_count(Gate *g,int output) {return output?1+(g->type==9):specs[g->type].count;}
static void terminals(Circuit *c) {
    for(int i=0;i<c->ng;i++) for(int out=0;out<2;out++)
        for(int j=0;j<pin_count(c->gate+i,out);j++) {
            Pos p=pin(c->gate+i,j,out);
            if(inside(c,p) && !cell(c,p)) c->cell[index_of(p)]=LOW;
        }
    for(int i=0;i<c->nl;i++) {
        Label *l=c->label+i;
        if(l->state!='n' && !cell(c,l->at)) c->cell[index_of(l->at)]=LOW;
    }
}
static void stop(Circuit *c) {
    c->np=c->ticks=0;
    for(int i=0;i<CELLS;i++) if(c->cell[i]==HIGH) c->cell[i]=LOW;
}
static int admit(Circuit *c,Pos *p,int direction,int value) {
    while(cell(c,*p)==CROSS) *p=shift_pos(*p,direction,1,0);
    if(!cell(c,*p) || cell(c,*p)==value) return 0;
    c->cell[index_of(*p)]=value;
    return 1;
}
static void send_pulse(Circuit *c,Pos p,int direction,int value) {
    if(c->np<PULSES && admit(c,&p,direction,value))
        c->pulse[c->np++]=(Pulse){p,direction&3,value};
}
static void tick(Circuit *c,int interval) {
    // Work backwards. Branches created in this pass move on the next tick.
    for(int i=c->np-1;i>=0;i--) {
        Pulse *p=c->pulse+i;
        for(int a=1;a<=3;a+=2) send_pulse(c,shift_pos(p->at,p->dir+a,1,0),p->dir+a,p->value);
        p->at=shift_pos(p->at,p->dir,1,0);
        if(!admit(c,&p->at,p->dir,p->value)) *p=c->pulse[--c->np];
    }
    if(++c->ticks%interval) return;
    for(int i=0;i<c->ng;i++) {
        Gate *g=c->gate+i;
        int bits=0;
        for(int j=0;j<pin_count(g,0);j++)
            if(cell(c,pin(g,j,0))==HIGH) bits|=1<<j;
        int out=logic(g->type,bits);
        for(int j=0;j<pin_count(g,1);j++)
            send_pulse(c,pin(g,j,1),g->angle,LOW+((out>>j)&1));
    }
    for(int i=0;i<c->nl;i++) {
        Label *l=c->label+i;
        if(l->state!='n') send_pulse(c,l->at,cell(c,shift_pos(l->at,0,-1,0))?2:0,l->state=='o'?HIGH:LOW);
    }
}
typedef struct {const char *s;int error;} Reader;
static void skip(Reader *r) {while(*r->s && (Byte)*r->s<=32) r->s++;}
static int token_is(Reader *r,const char *name) {
    skip(r);
    const char *p=r->s;
    while(*name && *p==*name) {p++;name++;}
    if(*name || (Byte)*p>32) return 0;
    r->s=p;return 1;
}
static int read_int(Reader *r,int limit) {
    skip(r);
    int v=0;
    if(*r->s<'0' || *r->s>'9') r->error=1;
    while(*r->s>='0' && *r->s<='9') {
        v=v*10+*r->s++-'0';
        if(v>limit) {r->error=1;return 0;}
    }
    return v;
}
static int parse(Circuit *c,const char *s) {
    Reader in={s,0},*r=&in;
    if(!token_is(r,"size")) return 0;
    c->w=read_int(r,SIDE);c->h=read_int(r,SIDE);
    if(!c->w || !c->h) return 0;
    c->ng=c->nl=c->np=c->ticks=0;
    for(int i=0;i<CELLS;i++) c->cell[i]=c->mask[i]=0;
    int seen=0;
    for(;;) {
        skip(r);
        if(!*r->s) break;
        int kind=token_is(r,"elements")?1:token_is(r,"captions")?2:token_is(r,"points")?4:token_is(r,"subpoints")?8:0;
        if(!kind || (seen&kind)) return 0;
        seen|=kind;
        int count=read_int(r,kind<=2?OBJECTS:CELLS);
        for(int i=0;i<count;i++) {
            Pos p;
            p.x=read_int(r,c->w-1);p.y=read_int(r,c->h-1);
            if(r->error) return 0;
            if(kind==1) {
                int a=read_int(r,3),t=0;
                while(t<TYPES && !token_is(r,specs[t].name)) t++;
                if(t==TYPES) return 0;
                c->gate[c->ng++]=(Gate){p,a,t};
            } else if(kind==2) {
                Label *l=c->label+c->nl++;
                l->at=p;skip(r);l->state=*r->s;
                if(!token_is(r,"o") && !token_is(r,"z") && !token_is(r,"n")) return 0;
                skip(r);int n=0;
                while((Byte)*r->s>32 && n<47) l->name[n++]=*r->s++;
                l->name[n]=0;
                if(!n || (Byte)*r->s>32) return 0;
            } else {
                int k=index_of(p);
                if(kind==4) c->cell[k]=LOW;
                c->mask[k]|=kind==4?read_int(r,15):16;
            }
        }
        if(r->error) return 0;
    }
    terminals(c);
    // Key points, pins and input labels stop rays. Already expanded
    // wire cells allow a second ray through, including at crossings.
    for(int y=0;y<c->h;y++) for(int x=0;x<c->w;x++) {
        Pos p={x,y};
        for(int d=0;d<4;d++) if(c->mask[index_of(p)]&(1<<d)) {
            Pos q=shift_pos(p,-d,1,0);
            while(inside(c,q) && cell(c,q)!=LOW) {
                c->cell[index_of(q)]=HIGH;
                q=shift_pos(q,-d,1,0);
            }
        }
    }
    stop(c);
    for(int i=0;i<CELLS;i++) if(c->mask[i]&16) c->cell[i]=CROSS;
    return 1;
}
typedef struct {char *buf;int used;} Writer;
static void append(Writer *w,const char *s) {
    while(*s && w->used<FILE_CAP) w->buf[w->used++]=*s++;
}
static void put_num(Writer *w,int v) {
    char s[12];int i=11;s[i]=0;
    do {s[--i]='0'+v%10;v/=10;} while(v);
    append(w," ");append(w,s+i);
}
static void pair(Writer *w,Pos p) {put_num(w,p.x);put_num(w,p.y);}
static void write_section(Writer *w,const char *name,int count) {
    append(w,name);put_num(w,count);append(w,"\r\n");
}
static int map_points(Circuit *c,int *insulated) {
    // Only endpoints, corners, junctions and terminals need explicit rays.
    int n=0,cross=0;
    for(int i=0;i<CELLS;i++) c->mask[i]=0;
    for(int i=0;i<c->ng;i++) for(int out=0;out<2;out++)
        for(int j=0;j<pin_count(c->gate+i,out);j++) {
            Pos p=pin(c->gate+i,j,out);
            if(inside(c,p)) c->mask[index_of(p)]=16;
        }
    for(int i=0;i<c->nl;i++) c->mask[index_of(c->label[i].at)]=16;
    for(int y=0;y<c->h;y++) for(int x=0;x<c->w;x++) {
        Pos p={x,y};int k=index_of(p),bits=0;
        if(!cell(c,p)) {c->mask[k]=0;continue;}
        if(cell(c,p)==CROSS) cross++;
        for(int d=0;d<4;d++) if(cell(c,shift_pos(p,-d,1,0))) bits|=1<<d;
        if(c->mask[k] || (bits!=5 && bits!=10)) {c->mask[k]=16|bits;n++;}
    }
    *insulated=cross;
    return n;
}
static int serialize(Circuit *c,char *buf) {
    Writer o={buf,0},*w=&o;
    append(w,"size");pair(w,(Pos){c->w,c->h});append(w,"\r\n");
    write_section(w,"elements",c->ng);
    for(int i=0;i<c->ng;i++) {
        Gate *g=c->gate+i;
        pair(w,g->at);put_num(w,g->angle);append(w," ");append(w,specs[g->type].name);append(w,"\r\n");
    }
    write_section(w,"captions",c->nl);
    for(int i=0;i<c->nl;i++) {
        Label *l=c->label+i;
        pair(w,l->at);append(w,(char[]){' ',l->state,' ',0});append(w,l->name);append(w,"\r\n");
    }
    int cross,n=map_points(c,&cross);
    for(int pass=0;pass<2;pass++) {
        write_section(w,pass?"subpoints":"points",pass?cross:n);
        for(int y=0;y<c->h;y++) for(int x=0;x<c->w;x++) {
            Pos p={x,y};int k=index_of(p);
            if(pass?c->cell[k]==CROSS:c->mask[k]!=0) {
                pair(w,p);
                if(!pass) put_num(w,c->mask[k]&15);
                append(w,"\r\n");
            }
        }
    }
    if(w->used>=FILE_CAP) return 0;
    buf[w->used]=0;
    return w->used;
}
