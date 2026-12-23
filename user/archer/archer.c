/* Native @RCHER. Like the original, always extract to one fixed file.
 * Never interpret an archive member name as a destination path. */
typedef unsigned char byte;
typedef unsigned long size;
typedef struct { const byte *p; size n; } Bytes;
extern long native_call(long,long,long,long,long);
extern long unpack(const byte *,const byte *,byte *,size,size *);
extern unsigned show_png(const byte *,size);
extern long key_event(void),click_event(void),clock_ticks(void),open_file_dialog(void);
extern const char *picked_file(void);
extern const byte *glyphs(void);
extern void present(int,int);
extern size dialog_pid __attribute__((visibility("hidden")));
extern unsigned frame[] __attribute__((visibility("hidden")));
#define OS(n,a,b,c,d) native_call(n,(long)(a),(long)(b),(long)(c),(long)(d))
#define DEST "/OUT.TXT"
enum { LIMIT=16*1024*1024 };
static unsigned member,offset,stay,raw_mode,picture;
static byte *scratch;
static unsigned u16(const byte *p) { return p[0]+256u*p[1]; }
static unsigned u32(const byte *p) { return u16(p)+(u16(p+2)<<16); }
static void log_line(const char *s) {
    size n=0;
    while(s[n]) ++n;
    OS(13,39,s,n,0);
}
static unsigned crc(const byte *p,size n) {
    unsigned c=~0u;
    while(n--) {
        c^=*p++;
        for(int i=0;i<8;i++) c=(c>>1)^(0xedb88320u & -(c&1));
    }
    return ~c;
}
static int expand(Bytes *b,size *used) {
    scratch=(byte *)OS(10,48,LIMIT,0,0);
    if((long)scratch<=0) { scratch=0; return 0; }
    long n=unpack(b->p,b->p+b->n,scratch,LIMIT,used);
    if(n<0) return 0;
    b->p=scratch;
    b->n=n;
    return 1;
}

/* Resolve relative offsets from the end record, including SFX stubs.
 * Use the central sizes for members written with a data descriptor. */
static int zip(Bytes *b) {
    const byte *p=b->p;
    size end=b->n;
    if(end<22) return 0;
    size i=end-22;
    for(;;i--) {
        if(u32(p+i)==0x06054b50 && i+22+u16(p+i+20)==end) break;
        if(!i || end-i>=65557) return 0;
    }
    size bytes=u32(p+i+12), ref=u32(p+i+16);
    if(u32(p+i+4) || u16(p+i+8)!=u16(p+i+10) || member>=u16(p+i+10)
       || bytes+ref>i) return -1;
    size dir=i-bytes, base=dir-ref, c=dir;
    for(unsigned k=0;;k++) {
        if(i-c<46 || u32(p+c)!=0x02014b50) return -1;
        const byte *h=p+c;
        size len=u16(h+28);
        c+=46+len+u16(h+30)+u16(h+32);
        if(c>i) return -1;
        if(k!=member) continue;
        size pos=base+u32(h+42), packed=u32(h+20), expected=u32(h+24);
        unsigned method=u16(h+10);
        if(!len || h[45+len]=='/' || u16(h+34) || (u16(h+8)&1)
           || pos+30>dir || u32(p+pos)!=0x04034b50 || u16(p+pos+8)!=method
           || (u16(p+pos+6)&1) || expected>LIMIT) return -1;
        pos+=30+u16(p+pos+26)+u16(p+pos+28);
        if(pos+packed>dir) return -1;
        b->p=p+pos;
        b->n=packed;
        size used;
        if(method==8) {
            if(!expand(b,&used) || used!=packed) return -1;
        } else if(method) return -1;
        return b->n==expected && crc(b->p,b->n)==u32(h+16) ? 1 : -1;
    }
}

static int gzip(Bytes *b) {
    const byte *p=b->p;
    if(b->n<18 || p[2]!=8 || (p[3]&224)) return 0;
    size i=10, end=b->n-8;
    if(p[3]&4) {
        if(i+2>end) return 0;
        i+=2+u16(p+i);
        if(i>end) return 0;
    }
    for(unsigned bit=8;bit<=16;bit*=2) if(p[3]&bit) {
        while(i<end && p[i]) ++i;
        if(i==end) return 0;
        ++i;
    }
    if(p[3]&2) {
        if(i+2>end || (crc(p,i)&65535)!=u16(p+i)) return 0;
        i+=2;
    }
    b->p=p+i;
    b->n=end-i;
    size used;
    return expand(b,&used) && used==end-i && b->n==u32(p+end+4)
           && crc(b->p,b->n)==u32(p+end);
}
static long octal(const byte *p,unsigned len) {
    long n=0;
    unsigned i=0;
    while(i<len && p[i]==' ') ++i;
    if(i==len || !p[i]) return -1;
    for(;i<len && p[i] && p[i]!=' ';i++) {
        if(p[i]<'0' || p[i]>'7') return -1;
        n=n*8+p[i]-'0';
    }
    return n;
}
static int tar(Bytes *b) {
    size pos=0;
    unsigned index=0;
    while(pos+512<=b->n) {
        const byte *p=b->p+pos;
        if(!*p) break;
        long sum=8*32;
        for(int i=0;i<512;i++) if(i<148 || i>=156) sum+=p[i];
        if(octal(p+148,8)!=sum)
            return pos || u32(p+257)==0x61747375 ? -1 : 0;
        long n=octal(p+124,12);
        pos+=512;
        if(n<0 || (size)n>b->n-pos) return -1;
        if(p[156]!='x' && p[156]!='g' && p[156]!='L' && p[156]!='K' && index++==member) {
            if(p[156] && p[156]!='0') return -1;
            b->p=p+512;
            b->n=n;
            return 1;
        }
        pos+=(n+511)&~511UL;
    }
    return pos ? -1 : 0;
}

static int decode(Bytes *b) {
    size used;
    if(raw_mode) return expand(b,&used);
    if(b->n>=8 && u32(b->p)==0x474e5089 && u32(b->p+4)==0x0a1a0a0d) {
        picture=show_png(b->p,b->n);
        return picture!=0;
    }
    int gz=b->n>=2 && u16(b->p)==0x8b1f;
    if(gz) {
        if(!gzip(b)) return 0;
    } else {
        int z=zip(b);
        if(z) return z>0;
    }
    int t=tar(b);
    return t ? t>0 : gz && !member;
}

static int extract(const char *path) {
    long fd=OS(4,path,0,0,0);
    if(fd<0) return 0;
    long end=OS(7,fd,0,2,0);
    long n=end-offset;
    byte *buf=0;
    if(n>0 && n<=LIMIT && OS(7,fd,offset,0,0)==offset)
        buf=(byte *)OS(10,48,n,0,0);
    int ok=(long)buf>0 && OS(5,fd,buf,n,0)==n;
    OS(6,fd,0,0,0);
    Bytes b={buf,n};
    if(ok) ok=decode(&b);
    if(ok && !picture) ok=OS(11,0,DEST,b.p,b.n)==0;
    if(scratch) OS(10,49,scratch,0,0);
    scratch=0;
    if((long)buf>0) OS(10,49,buf,0,0);
    if(ok && !picture) {
        log_line("@RCHER saved " DEST "\n");
        OS(10,26,"/PROGRAMS/TINYPAD.BIN",DEST,0);
    }
    return ok;
}

static const char *options(const char *arg) {
    static char name[4096];
    while(*arg) {
        char c=*arg;
        if(c=='s') stay=1;
        else if(c=='R') raw_mode=1;
        else if(c=='N' || c=='Q' || c=='n' || c=='q') {
            unsigned v=0;
            if(c<'a') {
                for(int i=1;i<=6;i++) {
                    if(arg[i]<'0' || arg[i]>'9') return arg;
                    v=v*10+arg[i]-'0';
                }
                arg+=6;
            } else {
                for(int i=1;i<=4;i++) if(!arg[i]) return arg;
                v=u32((const byte *)arg+1);
                arg+=4;
            }
            if(c=='N' || c=='n') member=v;
            else offset=v;
        } else if(c!=' ') break;
        ++arg;
    }
    if(*arg!='"') return arg;
    ++arg;
    int i=0;
    while(arg[i] && arg[i]!='"' && i<4095) { name[i]=arg[i]; ++i; }
    name[i]=0;
    return name;
}
static void draw(int failed) {
    unsigned w=picture&65535,h=picture>>16;
    if(!picture) {
        w=48; h=24;
        for(unsigned i=0;i<w*h;i++) frame[i]=failed?0x993333:0x334e78;
        const byte *g=glyphs()+'@'*9;
        for(unsigned y=0;y<9;y++) for(unsigned x=0;x<6;x++)
            if(g[y]&(1<<x)) frame[(y+7)*w+x+21]=0xffffff;
    }
    OS(13,31,w|(h<<16),0,0);
    present(w,h);
}
int archer_main(const char *arg) {
    const char *path=arg?options(arg):"";
    long pending=-1;
    int failed=0;
    for(;;) {
        if(path && *path) {
            picture=0;
            failed=!extract(path);
            if(failed) log_line("@RCHER cannot unpack file or member\n");
            if(!stay && !picture) return failed;
            path=0;
        }
        draw(failed);
        for(;;) {
            if(dialog_pid && (path=picked_file())) break;
            long ev=OS(15,3|(dialog_pid?256:0),pending>=0?1:-1,0,dialog_pid);
            if(ev<0) return 0;
            if(ev&1) {
                int key=key_event()&255;
                if(key==27) return 0;
                if(key==13 || key==' ') open_file_dialog();
            }
            if((ev&2) && (unsigned)click_event()!=~0u) {
                if(pending>=0) return 0;
                pending=clock_ticks();
            }
            if(pending>=0 && clock_ticks()-pending>=30) {
                pending=-1;
                open_file_dialog();
            }
        }
    }
}
