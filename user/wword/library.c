/* Native port of develop/libraries/wword, Aleksandr Bogomaz (Albom),
 * after Ivan Roshchin's doc2txt. The two original zSea RAW manuals both
 * have a FAT at 0x600, so follow the live directory and piece table.
 * All state belongs to this call. The library never resizes the app heap.
 */
#include "codecs.h"
typedef unsigned char Byte;
typedef unsigned U;
typedef unsigned long Size;
extern long native_call(long,long,long,long,long);
#define OS(n,a,b,c,d) native_call(n,(long)(a),(long)(b),(long)(c),(long)(d))
enum { SECTOR=512, MINI=64, MAX_FAT=1024, MAX_FILE=SECTOR*128*MAX_FAT };
typedef struct {
    U start,size,unit,index,id;
    Byte data[SECTOR];
} Stream;
typedef struct {
    int fd;
    U blocks,budget,nfat,fat[MAX_FAT],cache;
    Byte entries[SECTOR];
    Stream root,minifat,word,table;
} Document;
typedef struct {
    Byte *p;
    Size used,limit;
    int utf8,high;
} Output;

static U get16(const Byte *p) { return p[0] | (p[1]<<8); }
static U get32(const Byte *p) { return get16(p) | (get16(p+2)<<16); }
static int read_at(Document *d,U pos,Byte *p,U n) {
    if(!d->budget || OS(7,d->fd,pos,0,0)!=pos) return 0;
    --d->budget;
    while(n) {
        long r=OS(5,d->fd,p,n,0);
        if(r<=0) return 0;
        n-=r; p+=r;
    }
    return 1;
}
static int sector(Document *d,U id,Byte *p) {
    return id<d->blocks && read_at(d,(id+1)*SECTOR,p,SECTOR);
}
static U next_sector(Document *d,U id) {
    if(id>=d->blocks || id/128>=d->nfat) return ~0u;
    if(d->cache!=id/128) {
        if(!sector(d,d->fat[id/128],d->entries)) return ~0u;
        d->cache=id/128;
    }
    return get32(d->entries+4*(id%128));
}
static void init(Stream *s,U first,U size,U unit) {
    s->start=first; s->size=size; s->unit=unit; s->index=~0u;
}
static int span(Document *d,Stream *s,U pos,Byte *out,U n) {
    if(pos>s->size || n>s->size-pos) return 0;
    while(n) {
        U target=pos/s->unit,off=pos%s->unit;
        if(target!=s->index) {
            if(target<s->index) { s->id=s->start; s->index=0; }
            while(s->index<target) {
                if(!d->budget) return 0;
                --d->budget;
                if(s->unit==SECTOR) s->id=next_sector(d,s->id);
                else {
                    Byte b[4];
                    if(s->id>=d->root.size/MINI || !span(d,&d->minifat,s->id*4,b,4)) return 0;
                    s->id=get32(b);
                }
                ++s->index;
            }
            if(s->unit==SECTOR) {
                if(!sector(d,s->id,s->data)) return 0;
            } else if(s->id>=d->root.size/MINI || !span(d,&d->root,s->id*MINI,s->data,MINI)) return 0;
        }
        U amount=s->unit-off;
        if(amount>n) amount=n;
        for(U i=0;i<amount;i++) out[i]=s->data[off+i];
        pos+=amount; out+=amount; n-=amount;
    }
    return 1;
}
static int named(const Byte *entry,const char *name) {
    U i=0;
    for(;name[i];i++) if(get16(entry+2*i)!=(Byte)name[i]) return 0;
    return get16(entry+64)==2*i+2 && !get16(entry+2*i);
}
static int directory(Document *d,Byte *h) {
    if(get32(h)!=0xe011cfd0 || get32(h+4)!=0xe11ab1a1 ||
       get16(h+26)!=3 || get16(h+28)!=0xfffe || get16(h+30)!=9 ||
       get16(h+32)!=6 || get32(h+56)!=4096) return 0;
    d->cache=~0u;
    d->nfat=get32(h+44);
    if(!d->nfat || d->nfat>MAX_FAT || d->nfat*128<d->blocks) return 0;
    U id=get32(h+68),dir=get32(h+48),mini=get32(h+60),nmini=get32(h+64);
    if(nmini>d->blocks) return 0;
    init(&d->minifat,mini,nmini*SECTOR,SECTOR);
    U count=0;
    while(count<d->nfat) {
        U offset=count?0:76,entries=count?127:109;
        if(count) {
            if(!sector(d,id,h)) return 0;
            id=get32(h+508);
        }
        for(U i=0;i<entries && count<d->nfat;i++) d->fat[count++]=get32(h+offset+4*i);
    }
    U tstart[2]={0},tsize[2]={0};
    // Only walk the root's sibling tree. Embedded objects may have
    // their own WordDocument and Table streams in earlier slots.
    Stream listing;
    init(&listing,dir,d->blocks*SECTOR,SECTOR);
    if(!span(d,&listing,0,h,128) || h[66]!=5 || get32(h+120)>listing.size) return 0;
    init(&d->root,get32(h+116),get32(h+120),SECTOR);
    d->word.size=0;
    U pending[64],used=0,visited=0;
    pending[used++]=get32(h+76);
    while(used) {
        U entry=pending[--used];
        if(entry==~0u) continue;
        if(!entry || entry>=listing.size/128 || ++visited>listing.size/128 ||
           !span(d,&listing,entry*128,h,128) || used>62) return 0;
        pending[used++]=get32(h+68);
        pending[used++]=get32(h+72);
        if(h[66]!=2) continue;
        U first=get32(h+116),size=get32(h+120);
        if(size>listing.size) return 0;
        if(named(h,"WordDocument")) {
            if(d->word.size) return 0;
            init(&d->word,first,size,size<4096?MINI:SECTOR);
        }
        if(named(h,"0Table") || named(h,"1Table")) {
            int which=h[0]-'0';
            if(tsize[which]) return 0;
            tstart[which]=first; tsize[which]=size;
        }
    }
    if(!d->word.size || !span(d,&d->word,0,h,SECTOR)) return 0;
    if(get16(h)!=0xa5ec || get16(h+2)<0xc1 || (get16(h+10)&0x8100)) return 0;
    U which=(get16(h+10)>>9)&1;
    init(&d->table,tstart[which],tsize[which],tsize[which]<4096?MINI:SECTOR);
    return 1;
}

static int put(Output *o,Byte b) {
    if(o->used>=o->limit) return 0;
    if(o->p) o->p[o->used]=b;
    o->used++;
    return 1;
}
static int translate(Output *o,U u) {
    if(o->high) {
        if(u<0xdc00 || u>0xdfff) return 0;
        u=0x10000+((o->high-0xd800)<<10)+(u-0xdc00);
        o->high=0;
    } else if(u>=0xd800 && u<=0xdbff) { o->high=u; return 1; }
    else if(u>=0xdc00 && u<=0xdfff) return 0;

    // Original _translate_loop paragraph expansion and control filtering.
    if(u==13) {
        if(!put(o,13) || !put(o,10)) return 0;
        for(int i=0;i<4;i++) if(!put(o,32)) return 0;
        return 1;
    }
    if(u<32) return 1;
    if(u<128) return put(o,u);
    if(!o->utf8) {
        if(u>=0x410 && u<0x440) return put(o,u-0x410+0x80);
        if(u>=0x440 && u<0x450) return put(o,u-0x440+0xe0);
        for(int i=0;i<128;i++) if(cp866[i]==u) return put(o,128+i);
        return put(o,'?');
    }
    if(u<0x800) {
        if(!put(o,0xc0|(u>>6))) return 0;
    } else {
        if(u<0x10000) {
            if(!put(o,0xe0|(u>>12))) return 0;
        } else if(!put(o,0xf0|(u>>18)) || !put(o,0x80|((u>>12)&63))) return 0;
        if(!put(o,0x80|((u>>6)&63))) return 0;
    }
    return put(o,0x80|(u&63));
}
static int piece(Document *d,Output *o,U pos,U count,U width,int russian) {
    if(pos>d->word.size || count>(d->word.size-pos)/width) return 0;
    Byte text[SECTOR];
    while(count) {
        U n=count>SECTOR/width?SECTOR/width:count;
        if(!span(d,&d->word,pos,text,n*width)) return 0;
        for(U i=0;i<n;i++) {
            U u=width==2?get16(text+2*i):text[i];
            if(width==1 && u>=128) u=russian?cp1251[u-128]:cp1252[u-128];
            if(!translate(o,u)) return 0;
        }
        count-=n; pos+=n*width;
    }
    return 1;
}
static int word_text(Document *d,Output *o,Byte *fib) {
    U chars=get32(fib+0x4c),pos=get32(fib+0x1a2),size=get32(fib+0x1a6);
    int russian=(get16(fib+6)&1023)==25;
    if(chars>d->word.size) return 0;
    if(!size) {
        U first=get32(fib+24),last=get32(fib+28);
        if(last<first || last>d->word.size) return 0;
        U width=last-first==chars?1:2;
        return last-first==chars*width && piece(d,o,first,chars,width,russian);
    }
    if(pos>d->table.size || size>d->table.size-pos) return 0;
    Byte b[8];
    while(size>=5) {
        if(!span(d,&d->table,pos,b,5)) return 0;
        if(b[0]==2) break;
        if(b[0]!=1) return 0;
        U skip=3+get16(b+1);
        if(skip>size) return 0;
        pos+=skip; size-=skip;
    }
    if(size<9 || b[0]!=2 || get32(b+1)!=size-5 || (size-9)%12) return 0;
    U n=(size-9)/12;
    // PLC PCD contains n+1 character positions, then n descriptors.
    // Independent cursors avoid rereading fragmented table sectors.
    Stream cp;
    init(&cp,d->table.start,d->table.size,d->table.unit);
    U positions=pos+5,descriptors=positions+4*(n+1),done=0;
    for(U i=0;i<n && done<chars;i++) {
        if(!span(d,&cp,positions+i*4,b,8) || get32(b)!=done) return 0;
        U end=get32(b+4);
        if(end<done) return 0;
        if(end>chars) end=chars; // main story only
        if(!span(d,&d->table,descriptors+8*i,b,8)) return 0;
        U fc=get32(b+2),width=(fc&0x40000000)?1:2;
        if(fc&0x80000000) return 0;
        if(width==1) fc=(fc&0x3fffffff)/2;
        if(!piece(d,o,fc,end-done,width,russian)) return 0;
        done=end;
    }
    return done==chars;
}

// Explicit legacy path for the original fixed 0x600 UTF-16LE layout.
static int legacy(Document *d,Output *o,U size,Byte *b) {
    if(size<0x602) return 0;
    for(U pos=0x600;pos<size;) {
        U n=size-pos<SECTOR?size-pos:SECTOR;
        if(!read_at(d,pos,b,n)) return 0;
        for(U i=0;i+1<n;i+=2) {
            U u=get16(b+i);
            if(!u) return 1;
            if(!translate(o,u)) return 0;
        }
        pos+=n;
    }
    return !(size&1);
}

// A NULL destination asks for the byte count. Mode bit 0 selects UTF-8,
// bit 1 forces the old flat layout. No implicit NUL is included.
long convert_ex(const char *path,Byte *buf,Size capacity,int mode) {
    if(mode<0 || mode>3) return -1;
    Document d;
    Byte b[SECTOR];
    d.fd=OS(4,path,0,0,0);
    if(d.fd<0) return -1;
    long bytes=OS(7,d.fd,0,2,0);
    d.budget=1024+((U)bytes/SECTOR)*32;
    int compatibility=capacity==~0ul;
    if(compatibility) capacity=bytes;
    Output out={buf,0,buf?capacity:MAX_FILE,mode&1,0};
    int ok=0;
    if(bytes>=SECTOR && bytes<=MAX_FILE) {
        d.blocks=bytes/SECTOR-1;
        if(mode&2) ok=legacy(&d,&out,bytes,b);
        else if(read_at(&d,0,b,SECTOR)) {
            if(compatibility && get32(b)!=0xe011cfd0)
                ok=legacy(&d,&out,bytes,b);
            else if(!(bytes%SECTOR) && directory(&d,b))
                ok=word_text(&d,&out,b);
        }
    }
    OS(6,d.fd,0,0,0);
    return ok && !out.high?(long)out.used:-1;
}
// The original wword.h contract requires a buffer at least as large as
// the document. Refuse to overrun it when many paragraphs expand to CRLF.
int convert(const char *path,Byte *buf,int mode) {
    return (int)convert_ex(path,buf,~0ul,mode);
}
