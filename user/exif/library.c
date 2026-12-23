/* Native port of KolibriOS exif.asm and examples/viev_exif.asm (11.03.16).
 * Original tag dictionaries, colors, toolbar and view order are retained.
 * Every IFD offset is relative to a bounded TIFF view, never a machine address.
 */
#include "exif.h"
typedef unsigned char byte;
typedef unsigned uint;
enum { ROOT, EXIF, INTEROP, GPS, NIKON, PANASONIC, CANON, SAMSUNG };
typedef ExifDirectory Directory;
typedef ExifSpan Span;
typedef struct { Span value; uint id, type, count; } Tag;
extern __attribute__((visibility("hidden"))) const byte tags[];
static uint u16(const byte *p, int big) {
    return big ? p[0]*256u+p[1] : p[1]*256u+p[0];
}
static uint u32(const byte *p, int big) {
    uint a=u16(p,big), b=u16(p+2,big);
    return big ? (a<<16)|b : (b<<16)|a;
}
static Span slice(Span s, uint offset, uint count) {
    if (!s.p || offset>s.n || count>s.n-offset) return (Span){0};
    return (Span){s.p+offset,count,s.big};
}
static int starts(Span s, const char *prefix, uint n) {
    if (s.n<n) return 0;
    for (uint i=0;i<n;i++) if (s.p[i]!=(byte)prefix[i]) return 0;
    return 1;
}
static Directory directory(Span s, uint off, uint group) {
    Span header=slice(s,off,2);
    if (!header.p) return (Directory){0};
    uint n=u16(header.p,s.big);
    if (n>(s.n-off-2)/12) return (Directory){0};
    Span next=slice(s,off+2+12*n,4);
    return (Directory){s,off+2,n,next.p ? u32(next.p,s.big) : 0,group};
}
static Directory tiff(Span s, uint group) {
    if (s.n<8 || !(starts(s,"II",2) || starts(s,"MM",2))) return (Directory){0};
    s.big=s.p[0]=='M';
    uint off=u32(s.p+4,s.big);
    if (u16(s.p+2,s.big)!=42 || off<8) return (Directory){0};
    return directory(s,off,group);
}
static Tag entry(const Directory *d, uint i) {
    static const byte size[]={0,1,1,2,4,8,1,1,2,4,8,4,8,4};
    if (i>=d->count) return (Tag){0};
    uint pos=d->offset+12*i;
    const byte *p=d->bytes.p+pos;
    int b=d->bytes.big;
    uint type=u16(p+2,b), count=u32(p+4,b);
    Tag t={{0},u16(p,b),type,count};
    if (!type || type>=sizeof size || !count || count>d->bytes.n/size[type]) return t;
    uint n=count*size[type];
    t.value=slice(d->bytes,n>4 ? u32(p+8,b) : pos+8,n);
    return t;
}
static Tag find(const Directory *d, uint id) {
    for (uint i=0;i<d->count;i++) {
        Tag t=entry(d,i);
        if (t.id==id) return t;
    }
    return (Tag){0};
}
static uint number(const Directory *d, uint id) {
    Tag t=find(d,id);
    if (!t.value.p || t.count!=1) return 0;
    if (t.type==3) return u16(t.value.p,t.value.big);
    return (t.type==4 || t.type==13) ? u32(t.value.p,t.value.big) : 0;
}
static Directory child(const Directory *d, uint id, uint group) {
    uint off=number(d,id);
    return off ? directory(d->bytes,off,group) : (Directory){0};
}
static Directory maker_note(const Directory *main) {
    Directory exif=child(main,0x8769,EXIF);
    Span make=find(main,0x10f).value, note=find(&exif,0x927c).value;
    if (!note.p) return (Directory){0};
    if (starts(make,"NIK",3) || starts(make,"Nik",3)) {
        if (starts(note,"Nikon\0\2",7) && note.n>=10)
            return tiff(slice(note,10,note.n-10),NIKON);
        if (starts(note,"Nikon\0",6)) return directory(note,8,NIKON);
        return directory(note,0,NIKON);
    }
    if (starts(make,"Pana",4)) return directory(note,starts(note,"Panasonic",9)?12:0,PANASONIC);
    if (starts(make,"SAMS",4) || starts(make,"sams",4)) return directory(note,0,SAMSUNG);
    if (starts(make,"Cano",4)) {
        Span s=main->bytes;
        uint off=(uint)(note.p-s.p);
        s.n=off+note.n;
        return directory(s,off,CANON);
    }
    return (Directory){0};
}
static Span thumbnail(const Directory *d) {
    uint off=number(d,0x201), length=number(d,0x202);
    Span jpg=slice(d->bytes,off,length);
    return starts(jpg,"\xff\xd8",2) ? jpg : (Span){0};
}
/* Scan marker segments up to SOS, including JPEGs with XMP before EXIF. */
int exif_get_app1(const byte *p, Directory *out, unsigned long size) {
    if (!out) return -1;
    *out=(Directory){0};
    Span image={p,(uint)size,0};
    if (!p || size>0xffffffffUL || !starts(image,"\xff\xd8",2)) return -1;
    uint i=2;
    while (i<image.n && image.p[i]==255) {
        while (i<image.n && image.p[i]==255) ++i;
        if (i==image.n) break;
        byte marker=image.p[i++];
        if (marker==0xda || marker==0xd9) break;
        if (marker==1 || (marker>=0xd0 && marker<=0xd7)) continue;
        if (image.n-i<2) break;
        uint n=u16(image.p+i,1);
        if (n<2 || n>image.n-i) break;
        if (marker==0xe1 && n>=16 && starts(slice(image,i+2,n-2),"Exif\0\0",6)) {
            *out=tiff(slice(image,i+8,n-8),ROOT);
            if (out->bytes.p) return 1;
        }
        i+=n;
    }
    return 0;
}
int exif_get_child(const Directory *parent, Directory *out, uint id) {
    if (!out) return 0;
    uint group=id==0x8769 ? EXIF : id==0x8825 ? GPS : id==0xa005 ? INTEROP : ROOT;
    *out=parent ? child(parent,id,group) : (Directory){0};
    return out->bytes.p!=0;
}
int exif_get_app2(const Directory *main, Directory *out) {
    if (!out) return 0;
    *out=main ? maker_note(main) : (Directory){0};
    return out->bytes.p!=0;
}
int exif_get_thumbnail(const Directory *main, Span *out) {
    if (!out) return 0;
    *out=(Span){0};
    if (!main) return 0;
    Directory maker=maker_note(main);
    Directory preview=child(&maker,0x11,ROOT);
    *out=thumbnail(&preview);
    if (!out->p && main->next) {
        preview=directory(main->bytes,main->next,ROOT);
        *out=thumbnail(&preview);
    }
    return out->p!=0;
}

typedef struct { char *text; uint length, limit; } Line;
static void put(Line *l, uint c) {
    if (l->length<l->limit) l->text[l->length++]=(char)c;
    l->text[l->length]=0;
}
static void append(Line *l, const char *s) { while (*s) put(l,*s++); }
static void hex(Line *l,uint v,uint digits) {
    while (digits) put(l,"0123456789ABCDEF"[(v>>(4*--digits))&15]);
}
static void decimal(Line *l, long v) {
    char digits[20];
    int n=0;
    if (v<0) { put(l,'-'); v=-v; }
    do { digits[n++]='0'+v%10; v/=10; } while(v);
    while(n) put(l,digits[--n]);
}
static void real(Line *l,double x) {
    if (__builtin_isnan(x)) { append(l,"NaN"); return; }
    if (x<0) { put(l,'-'); x=-x; }
    if (__builtin_isinf(x)) { append(l,"Inf"); return; }
    int e=0;
    if (x>0) {
        while (x>=1000000) { x/=10; e++; }
        while (x<0.001) { x*=10; e--; }
    }
    long a=(long)(x*1000000+0.5);
    decimal(l,a/1000000);
    a%=1000000;
    if (a) put(l,'.');
    for (int p=100000;a && p;p/=10) { put(l,'0'+a/p); a%=p; }
    if (e) { put(l,'e'); decimal(l,e); }
}
static const char *name_of(uint group,uint id) {
    for (const byte *p=tags; *p!=255;) {
        if (*p==group && u16(p+1,1)==id) return (const char *)p+3;
        p+=3;
        while (*p++) {}
    }
    return 0;
}
static void describe(Line *l,uint group,Tag t) {
    l->length=0;
    const char *name=name_of(group,t.id);
    if (name) append(l,name);
    else { append(l,"Tag 0x"); hex(l,t.id,4); }
    append(l,": ");
    if (!t.value.p) { append(l,"[invalid]"); return; }
    const byte *p=t.value.p;
    int b=t.value.big;
    for (uint i=0;i<t.count && l->length<l->limit;i++) {
        if (i && t.type!=2) append(l,t.type==7 ? " " : ", ");
        switch(t.type) {
        case 1: decimal(l,*p++); break;
        case 2: if (!*p) return; put(l,*p<32?' ':*p); ++p; break;
        case 3: decimal(l,u16(p,b)); p+=2; break;
        case 4: case 13: decimal(l,u32(p,b)); p+=4; break;
        case 5: case 10:
            for (int k=0;k<2;k++) {
                if (k) put(l,'/');
                uint v=u32(p,b);
                decimal(l,t.type==10 ? (long)(int)v : (long)v);
                p+=4;
            }
            break;
        case 6: decimal(l,(signed char)*p++); break;
        case 7: hex(l,*p++,2); break;
        case 8: decimal(l,(short)u16(p,b)); p+=2; break;
        case 9: decimal(l,(int)u32(p,b)); p+=4; break;
        case 11: {
            union {uint u; float f;} n={u32(p,b)};
            real(l,n.f); p+=4; break;
        }
        case 12: {
            union {unsigned long u; double f;} n;
            n.u=((unsigned long)u32(p+(b?0:4),b)<<32)|u32(p+(b?4:0),b);
            real(l,n.f); p+=8; break;
        }
        }
    }
}

int exif_get_tag(const Directory *d,uint index,char *text,uint capacity) {
    if (!text || !capacity) return 0;
    *text=0;
    if (!d || !index || index>d->count) return 0;
    Line line={text,0,capacity-1};
    describe(&line,d->group,entry(d,index-1));
    return line.length;
}
int exif_get_tag_id(const Directory *d,uint id,char *text,uint capacity) {
    if (d) for (uint i=0;i<d->count;i++)
        if (entry(d,i).id==id) return exif_get_tag(d,i+1,text,capacity);
    return exif_get_tag(d,0,text,capacity);
}
