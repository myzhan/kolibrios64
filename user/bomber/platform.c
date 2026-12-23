/* Native BGRX canvas for Soft landing. All draw coordinates are signed,
   as circles may extend beyond a window edge. */
enum { W=800,H=600, SKY=0x9bcdfa };
typedef unsigned char Byte;
extern const Byte *glyphs(void);
extern long native_call(long,long,long,long,long);
extern const short samples[] __attribute__((visibility("hidden")));
unsigned frame[W*H];

static void rect(int x,int y,int w,int h,unsigned color) {
    if(x<0) { w+=x; x=0; }
    if(y<0) { h+=y; y=0; }
    if(x+w>W) w=W-x;
    if(y+h>H) h=H-y;
    for(int j=0;j<h;j++) for(int i=0;i<w;i++) frame[(y+j)*W+x+i]=color;
}

static void text(int x,int y,const Byte *s,unsigned ink) {
    const Byte *font=glyphs();
    for(;*s;s++,x+=6) {
        const Byte *p=font+9*(*s);
        for(int j=0;j<9;j++) for(int i=0;i<6;i++)
            if((p[j]&(1<<i)) && (unsigned)(x+i)<W && (unsigned)(y+j)<H)
                frame[W*(y+j)+x+i]=ink&0xffffff;
    }
}

void draw(int op,unsigned a,unsigned b,unsigned c,const Byte *base) {
    int x=(short)(a>>16),y=(short)(b>>16);
    if(op==13) rect(x,y,a&65535,b&65535,c);
    // All original line calls are horizontal or vertical.
    if(op==38) rect(x,y,(short)a-x+1,(short)b-y+1,c);
    if(op==4) text(x,(short)a,base+c,b);
    if(op==47) {
        Byte value[3]={0,0,0};
        if(b>=10) { value[0]='0'+b/10; value[1]='0'+b%10; }
        else value[0]='0'+b;
        text(c>>16,(short)c,value,0);
    }
    if(op==7) {
        x=(short)(c>>16);
        y=(short)c;
        const Byte *data=base+a;
        for(int j=0;j<(int)(b&65535);j++) for(int i=0;i<(int)(b>>16);i++,data+=3) {
            unsigned color=data[0]|data[1]<<8|data[2]<<16;
            if((unsigned)(x+i)<W && (unsigned)(y+j)<H)
                frame[W*(y+j)+x+i]=color==0xffffff?SKY:color;
        }
    }
}

/* SSMIX has 32 stereo channels. Tracks 4 and 5 repeat, and a falling
   bomb keeps its slot until stopped, even after its sample ends. */
typedef struct { const short *data; int n,pos,phase,gain,id; } Voice;
static Voice voices[32];
int play_sound(int id,int gain,int volume) {
    const short *p=samples;
    for(int i=1;i<id;i++) p+=lengths[i-1]*2;
    for(int i=0;i<32;i++) if(!voices[i].id) {
        voices[i]=(Voice){p,lengths[id-1],0,0,gain*volume/8,id};
        return i;
    }
    return -1;
}
void stop_sound(unsigned i) {
    if(i<32) voices[i].id=0;
}
void stop_all(void) {
    for(int i=0;i<32;i++) voices[i].id=0;
    native_call(13,81,0,0,0);
}
static short clamp(int n) {
    n>>=7;
    return n<-32768?-32768:n>32767?32767:n;
}
void mix(void) {
    // Advance at 11025/48000 without losing the fractional sample across blocks.
    long pending=native_call(13,62,0,0,0);
    if(pending<0) pending=0;
    for(;pending<3;pending++) {
        int tmp[1920]={0};
        short out[1920];
        int active=0;
        for(int i=0;i<32;i++) {
            Voice *v=&voices[i];
            if(!v->id || v->pos>=v->n) continue;
            active=1;
            for(int j=0;j<1920;j+=2) {
                tmp[j]+=v->gain*v->data[2*v->pos];
                tmp[j+1]+=v->gain*v->data[2*v->pos+1];
                v->phase+=147;
                if(v->phase>=640) {
                    v->phase-=640;
                    if(++v->pos==v->n) {
                        if(v->id>=4) v->pos=0;
                        else {
                            if(v->id!=1) v->id=0;
                            break;
                        }
                    }
                }
            }
        }
        if(!active) break;
        for(int i=0;i<1920;i++) out[i]=clamp(tmp[i]);
        if(native_call(13,61,(long)out,sizeof out,2)<0) break;
    }
}
