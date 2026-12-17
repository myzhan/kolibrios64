/* Native port of KolibriOS exif.asm and examples/viev_exif.asm (11.03.16).
 * Original tag dictionaries, colors, toolbar and view order are retained.
 * Every IFD offset is relative to a bounded TIFF view, never a machine address.
 */
#include "raster-image.h"
typedef unsigned char byte;
typedef unsigned uint;
enum { ROOT, EXIF, INTEROP, GPS, NIKON, PANASONIC, CANON, SAMSUNG };
enum { W=590, H=516, LIMIT=80, ROWS=47 };
typedef struct { const byte *p; uint n; int big; } Span;
typedef struct { Span bytes; uint offset, count, next, group; } Directory;
typedef struct { Span value; uint id, type, count; } Tag;
typedef struct { Directory main, exif, gps, interop, maker, preview; Span jpg; } Metadata;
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
static Directory maker_note(const Metadata *m) {
    Span make=find(&m->main,0x10f).value, note=find(&m->exif,0x927c).value;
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
        Span s=m->main.bytes;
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
static int parse(Metadata *m, Span image) {
    *m=(Metadata){0};
    if (!starts(image,"\xff\xd8",2)) return 0;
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
            m->main=tiff(slice(image,i+8,n-8),ROOT);
            if (m->main.bytes.p) break;
        }
        i+=n;
    }
    if (!m->main.bytes.p) return 1;
    m->exif=child(&m->main,0x8769,EXIF);
    m->gps=child(&m->main,0x8825,GPS);
    m->interop=child(&m->exif,0xa005,INTEROP);
    m->maker=maker_note(m);
    m->preview=child(&m->maker,0x11,ROOT);
    m->jpg=thumbnail(&m->preview);
    if (!m->jpg.p && m->main.next) {
        m->preview=directory(m->main.bytes,m->main.next,ROOT);
        m->jpg=thumbnail(&m->preview);
    }
    return 1;
}

typedef struct { char text[LIMIT+1]; uint length; } Line;
static void put(Line *l, uint c) {
    if (l->length<LIMIT) l->text[l->length++]=(char)c;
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
    for (uint i=0;i<t.count && l->length<LIMIT;i++) {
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

#ifndef EXIF_HOST
extern long native_call(long,long,long,long,long);
extern __attribute__((visibility("hidden"))) uint frame[];
extern __attribute__((visibility("hidden"))) const uint toolbar[];
extern const byte *glyphs(void);
extern const byte *load_photo(const char *,unsigned long *);
extern const char *choose_photo(int);
extern void present(int,int);
extern int key_event(void), click_event(void);
#define OS(n,a,b,c,d) native_call(n,(long)(a),(long)(b),(long)(c),(long)(d))
static Span photo;
static Metadata data;
static struct k64_jpeg_thumbnail thumb;
static int page,top;
static const char *status;
static const byte button_x[]={5,30,55,85,110,135,160};
static void box(int x,int y,int w,int h,uint color) {
    for (int j=0;j<h;j++) for (int i=0;i<w;i++) frame[(y+j)*W+x+i]=color;
}
static void text(int x,int y,uint ink,const char *s) {
    const byte *font=glyphs();
    for (;*s && x<=W-6;s++,x+=6) {
        const byte *c=font+9*(byte)*s;
        for (int j=0;j<9;j++) for (int i=0;i<6;i++)
            if (c[j]&(1<<i)) frame[(y+j)*W+x+i]=ink;
    }
}
static void caption(const char *s) {
    int n=0;
    for (const char *p=s;*p;p++) if (*p=='/') s=p+1;
    while (s[n] && n<40) ++n;
    OS(13,35,s,n,0);
}
static void clear(void) {
    if (photo.p) OS(10,49,photo.p,0,0);
    if (thumb.image.pixels) k64_image_resize(0);
    thumb=(struct k64_jpeg_thumbnail){0};
    photo=(Span){0};
    data=(Metadata){0};
    top=page=0;
    status=0;
    caption("Exif viewer");
}
static void open_photo(const char *path) {
    unsigned long bytes=0;
    const byte *p=load_photo(path,&bytes);
    if (!p) { status="Cannot read this file."; return; }
    Span next={p,(uint)bytes,0};
    Metadata parsed;
    if (bytes>0xffffffffUL || !parse(&parsed,next)) {
        OS(10,49,p,0,0); status="Not a JPEG file."; return;
    }
    clear();
    photo=next;
    data=parsed;
    caption(path);
    if (data.jpg.p && k64_jpeg_preview(-1,data.jpg.n,data.jpg.p,&thumb,4096,560*418)) {
        thumb=(struct k64_jpeg_thumbnail){0};
        k64_image_resize(0);
    }
}
static const Directory *second(void) {
    return page==1 ? &data.gps : page==2 ? &data.maker : &data.exif;
}
static void draw_directory(const Directory *d, uint ink, int *row) {
    Line line;
    for (uint i=0;i<d->count && *row<ROWS;i++,(*row)++) {
        if (*row<0) continue;
        describe(&line,d->group,entry(d,i));
        text(8,34+*row*10,ink,line.text);
    }
}
static void preview(void) {
    static const uint ids[]={0x10f,0x110,0x132};
    Line line;
    for (int i=0;i<3;i++) {
        Tag t=find(&data.main,ids[i]);
        if (t.value.p) { describe(&line,ROOT,t); text(8,34+10*i,0xb0,line.text); }
    }
    if (!thumb.image.pixels) { text(8,74,0xb000,"No usable embedded thumbnail."); return; }
    text(8,74,0xb000,"Embedded JPEG thumbnail");
    uint w=thumb.image.width,h=thumb.image.height,step=1;
    while (w>560*step || h>418*step) step++;
    for (uint j=0;j<h;j+=step) for (uint i=0;i<w;i+=step)
        frame[(86+j/step)*W+8+i/step]=thumb.image.pixels[j*w+i];
}
static void draw(void) {
    uint colors[10];
    if (OS(13,120,colors,sizeof colors,0)!=sizeof colors) return;
    box(0,0,W,H,colors[5]);
    for (int i=0;i<7;i++) {
        int x=button_x[i];
        box(x,5,20,20,i==page+3 ? colors[8] : colors[6]);
        for (int j=0;j<16;j++) for (int k=0;k<16;k++)
            frame[(7+j)*W+x+2+k]=toolbar[i*256+j*16+k];
    }
    box(5,31,570,480,0xffffd0);
    text(188,11,colors[8],status ? status :
         "New  Open  Save as     1 EXIF   2 GPS   3 MakerNotes   4 Preview");
    if (!photo.p) text(8,34,0xb000,"Open a JPEG image.");
    else if (!data.main.bytes.p) text(8,34,0xb000,"This JPEG has no valid Exif directory.");
    else if (page==3) preview();
    else {
        int row=-top;
        draw_directory(&data.main,0xb0,&row);
        draw_directory(second(),0xb00000,&row);
        if (!page) draw_directory(&data.interop,0xb00000,&row);
        if (!second()->count && row>=0 && row<ROWS)
            text(8,34+row*10,0xb000,"No information for this group.");
    }
    present(W,H);
}
static void action(int button) {
    status=0;
    if (!button) clear();
    else if (button==1 || button==2) {
        if (button==2 && !photo.p) { status="Open a JPEG image before saving."; return; }
        const char *path=choose_photo(button==2);
        if (!path) return;
        if (button==1) open_photo(path);
        else status=OS(11,0,path,photo.p,photo.n) ? "Cannot save image." : "Image saved.";
    } else if (button>=3 && button<=6) { top=0; page=button-3; }
}
void exif_main(const char *arg) {
    clear();
    if (*arg) open_photo(arg);
    for (;;) {
        draw();
        long events=OS(15,1|2|8|2048,-1,0,0);
        if (events<0) return;
        if (events&1) {
            int scan=key_event()>>8;
            if (scan==1) return;
            if (scan>=2 && scan<=5) action(scan+1);
            if (scan==0x31) action(0);
            if (scan==0x18) action(1);
            if (scan==0x1f) action(2);
            if (scan==0x150) top++;
            if (scan==0x148) top--;
            if (scan==0x151) top+=ROWS;
            if (scan==0x149) top-=ROWS;
            if (scan==0x147) top=0;
            if (scan==0x14f) top=65536;
        }
        if (events&2) {
            int p=click_event();
            int x=p&65535,y=(uint)p>>16;
            if (y>=5 && y<25) for (int i=0;i<7;i++)
                if (x>=button_x[i] && x<button_x[i]+20) action(i);
        }
        if (events&8) top-=(int)OS(13,50,0,0,0)*3;
        int maximum=(int)data.main.count+(int)second()->count+
            (page==0?(int)data.interop.count:0)+(!second()->count)-ROWS;
        if (top>maximum) top=maximum;
        if (top<0) top=0;
    }
}
#endif
