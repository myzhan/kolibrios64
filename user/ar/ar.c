// SPDX-License-Identifier: GPL-3.0-or-later
/* Native System V and BSD archive manager for KolibriOS64. Commands follow the
   ar distributed with KolibriOS binutils. Object offsets are relative to
   the member's bytes, while the symbol map points to archive headers. */
#include "coff-tools.h"

extern long ar_mutate(long,const void *,long,long);
extern long process_call(long,long,long,long);
extern long ar_read(char *);
extern long ar_getcwd(char *,unsigned);
extern int ar_is_ranlib(void);
extern long ar_clock(long);

enum { LIMIT=64*1024*1024, MAX_MEMBERS=4096, HEADER=60, SYSV_NAME=15 };
typedef struct {
    const char *name;
    const byte *data;
    unsigned size, pos, longoff;
    int selected;
    unsigned origin;
    const char *container;
    uint64_t mtime;
    const byte *ownership;
} Member;
static Member members[MAX_MEMBERS];
static char names[MAX_MEMBERS][256];
static unsigned count,allocated;
static int verbose,ranlib;
static uint64_t map_time;
static int real_dates,newer_only,preserve_dates,replaced;
static const char *target;
static const byte magic[]="!<arch>\n";
static const byte thin_magic[]="!<thin>\n";
static int full_path;
static char traditional_op; /* GNU f modifier, zero for normal long names */
typedef struct {
    int bsd,darwin,wide,sorted,thin,big,indexed,windows;
    unsigned second;  /* header offset of the COFF second linker member */
} Format;
static Format ar_format;

static void copy(void *dst,const void *src,unsigned n) {
    byte *d=dst;
    const byte *s=src;
    while(n--) *d++=*s++;
}

static int equal(const byte *a,const byte *b,unsigned n) {
    while(n--) if(*a++!=*b++) return 0;
    return 1;
}

static int error(const char *why,const char *path) {
    print(ranlib?"ranlib: ":"ar: ");
    if(ranlib && target && target!=path) { print(target); print(": "); }
    print(why);
    if(path) { print(": "); print(path); }
    print("\r\n");
    return 1;
}

static unsigned aligned(unsigned n) { return n+(n&1); }

static const char *base(const char *p) {
    const char *s=p;
    for(;*p;p++) if(*p=='/' || *p=='\\') s=p+1;
    return s;
}

static int safe_name(const char *s,unsigned n) {
    if(!n || n>255 || s[n-1]=='.' || s[n-1]==' ') return 0;
    for(unsigned i=0;i<n;i++) {
        byte c=s[i];
        if(c<32 || c==127 || c=='/' || c=='\\' || c==':') return 0;
    }
    return 1;
}

static int folded(const char *s,const char *t) {
    for(;;s++,t++) {
        byte a=*s,b=*t;
        if(a>='a' && a<='z') a-=32;
        if(b>='a' && b<='z') b-=32;
        if(a!=b) return 0;
        if(!a) return 1;
    }
}

static byte *reserve(unsigned n) {
    if(!n) n=1;
    long p=process_call(48,n,0,0);
    return p>0?(byte *)p:0;
}

/* Large staging areas keep stable addresses. PROCESS_BLOCK_RESERVE
   commits only pages actually touched, including for small thin/MRI jobs. */
static byte *sparse(unsigned n) {
    long p=process_call(92,n,0,0);
    return p>0?(byte *)p:0;
}

static void release(const void *p) {
    if(p) process_call(49,(long)p,0,0);
}

/* The archive stores decimal Unix seconds. K64 exposes a broken-down
   modification time without a time zone. Use the same UTC calendar as
   the native C library, including leap days and the 2100 exception. */
static unsigned year_start(unsigned year) {
    unsigned y=year-1;
    return 365*y+y/4-y/100+y/400-719162;
}
static unsigned month_days(unsigned year,unsigned month) {
    static const byte days[]={31,28,31,30,31,30,31,31,30,31,30,31};
    return days[month-1]+(month==2 && !(year%4) && (year%100 || !(year%400)));
}
static int file_seconds(uint64_t info,uint64_t *out) {
    if(!info) { *out=0; return 1; }
    unsigned y=info>>48,m=(info>>40)&255,d=(info>>32)&255;
    unsigned hour=(info>>16)&255,min=(info>>8)&255,sec=info&255;
    if(y<1970 || m<1 || m>12 || !d || d>month_days(y,m) ||
       hour>=24 || min>=60 || sec>=60) return 0;
    uint64_t days=year_start(y)+d-1;
    for(unsigned i=1;i<m;i++) days+=month_days(y,i);
    *out=days*86400+hour*3600+min*60+sec;
    return *out<=999999999999ull;
}
static int fat_stamp(uint64_t stamp,unsigned *out) {
    if(!stamp) { *out=0; return 1; }  /* unspecified deterministic date */
    uint64_t day=stamp/86400;
    if(day<year_start(1980) || day>=year_start(2108)) return 0;
    unsigned y=1980,m=1,s=stamp%86400;
    while(day>=year_start(y+1)) y++;
    day-=year_start(y);
    while(day>=month_days(y,m)) { day-=month_days(y,m); m++; }
    *out=((y-1980)<<25)|(m<<21)|((unsigned)(day+1)<<16)|
         ((s/3600)<<11)|((s/60%60)<<5)|(s%60/2);
    return 1;
}

/* Missing and unreadable must stay distinct when creating an archive.
   A skipped update must not read or allocate the old input's contents. */
static int snapshot_date(const char *path,const byte **bytes,unsigned *size,
                         uint64_t *stamp,const Member *prior) {
    uint64_t info[5];
    long status=ar_mutate(34,path,(long)info,sizeof(info));
    if(status==-3) return prior?2:0;
    if(status || (info[0]&16)) return -1;
    if(stamp) {
        uint64_t t=0;
        if(real_dates && !file_seconds(info[3],&t)) return -1;
        if(prior && t<=prior->mtime) return 2;
        *stamp=t;
    }
    if(info[4]>LIMIT || info[4]>2*LIMIT-allocated) return -1;
    unsigned n=info[4];
    byte *buf=reserve(n);
    if(!buf) return -1;
    if(load_bounded(path,buf,n)!=n) {
        release(buf);
        return -1;
    }
    allocated+=n;
    *bytes=buf;
    *size=n;
    return 1;
}

static int snapshot(const char *path,const byte **bytes,unsigned *size) {
    return snapshot_date(path,bytes,size,0,0);
}

static int response_alias(const char *path);

static int append_bytes(const byte *data,unsigned size) {
    while(size) {
        unsigned n=size<16384?size:16384;
        if(ar_mutate(7,data,n,0)) return 0;
        data+=n;
        size-=n;
    }
    return 1;
}

static int finish_write(int complete) {
    if(complete && !ar_mutate(8,0,0,0)) return 1;
    ar_mutate(9,0,0,0);
    return 0;
}

static int publish(const char *path,const byte *data,unsigned size,int exclusive) {
    if(response_alias(path) || ar_mutate(6,path,exclusive,0)) return 0;
    return finish_write(append_bytes(data,size));
}

static unsigned decimal(byte *dst,uint64_t n) {
    byte digits[20];
    unsigned size=0;
    do { digits[size++]='0'+n%10; n/=10; } while(n);
    for(unsigned i=0;i<size;i++) dst[i]=digits[size-1-i];
    return size;
}

/* Numeric fields are left aligned and space padded. Some GNU special
   members omit the owner, timestamp and mode entirely. */
static int numeric(const byte *s,unsigned n,unsigned radix,unsigned *out) {
    unsigned i=0;
    uint64_t value=0;
    while(i<n && (unsigned)(s[i]-'0')<radix) {
        value=value*radix+(s[i++]-'0');
        if(out && value>LIMIT) return 0;
    }
    if(out && !i) return 0;
    while(i<n) if(s[i++]!=' ') return 0;
    if(out) *out=value;
    return 1;
}

static unsigned be32(const byte *s) {
    return (unsigned)s[0]<<24 | s[1]<<16 | s[2]<<8 | s[3];
}

static void put32(byte *s,unsigned v) {
    s[0]=v>>24; s[1]=v>>16; s[2]=v>>8; s[3]=v;
}

static void put_le32(byte *s,unsigned v) {
    s[0]=v; s[1]=v>>8; s[2]=v>>16; s[3]=v>>24;
}

/* GNU uses big endian. BSD follows the target's byte order. Reject
   nonzero high halves before narrowing to the bounded archive size. */
static unsigned ar_word(const byte *p,unsigned width,int little) {
    if(width==8 && u32(p+(little?4:0))) return ~0u;
    return little?u32(p):be32(p+width-4);
}

static void store_word(byte *p,unsigned width,unsigned v) {
    if(ar_format.bsd && !ar_format.big) {
        put_le32(p,v);
        if(width==8) put32(p+4,0);
    } else {
        if(width==8) put32(p,0);
        put32(p+width-4,v);
    }
}

static int ar_label(const char *name,unsigned n,const char *text) {
    return n==length(text) && equal((const byte *)name,(const byte *)text,n);
}

static const char *bsd_label(int wide,int sorted) {
    if(wide) return sorted?"__.SYMDEF_64 SORTED":"__.SYMDEF_64";
    return sorted?"__.SYMDEF SORTED":"__.SYMDEF";
}

static int bsd_index(const char *name,unsigned n,Format *f) {
    for(int wide=0;wide<=1;wide++) for(int sorted=0;sorted<=1;sorted++) {
        if(ar_label(name,n,bsd_label(wide,sorted))) {
            if(f) { f->bsd=1; f->wide=wide; f->sorted=sorted; }
            return 1;
        }
    }
    return 0;
}

static const Member *find_header(const Member *list,unsigned n,unsigned pos) {
    unsigned lo=0,hi=n;
    while(lo<hi) {
        unsigned mid=(lo+hi)/2;
        if(list[mid].pos<pos) lo=mid+1;
        else hi=mid;
    }
    return lo<n && list[lo].pos==pos?list+lo:0;
}

static int check_ranlib(const byte *data,unsigned size,const Member *list,unsigned total,
                        unsigned width,int little) {
    if(size<2*width) return 0;
    unsigned n=ar_word(data,width,little);
    if(n>size-2*width || n%(2*width)) return 0;
    unsigned len=ar_word(data+width+n,width,little);
    const byte *names=data+2*width+n;
    unsigned space=size-2*width-n;
    if(len>space || space-len>7 || (len && names[len-1])) return 0;
    for(unsigned i=len;i<space;i++) if(names[i]) return 0;
    for(unsigned i=0;i<n;i+=2*width) {
        unsigned at=ar_word(data+width+i,width,little);
        unsigned pos=ar_word(data+2*width+i,width,little);
        if(at>=len || !names[at] || (at && names[at-1]) || !find_header(list,total,pos)) return 0;
    }
    return 1;
}

static int check_index(const byte *data,unsigned size,const Member *list,unsigned total,
                       Format *f) {
    unsigned width=f->wide?8:4;
    if(f->bsd) {
        /* No endian marker. The record byte count can fit both ways.
           Check all fields in one order before trying the other, using
           native order for empty or otherwise ambiguous tables. */
        if(check_ranlib(data,size,list,total,width,1)) return 1;
        if(!check_ranlib(data,size,list,total,width,0)) return 0;
        f->big=1;
        return 1;
    }
    if(size<width) return 0;
    unsigned n=ar_word(data,width,0);
    if(n>(size-width)/width) return 0;
    unsigned at=width+width*n;
    for(unsigned i=0;i<n;i++) {
        if(!find_header(list,total,ar_word(data+width+i*width,width,0)) ||
           at>=size || !data[at]) return 0;
        while(at<size && data[at]) at++;
        if(at==size) return 0;
        at++;
    }
    /* GNU ar can include an extra NUL inside the symbol map's size. */
    return at==size || (at+1==size && !data[at]);
}

/* A stored name is metadata until extraction. Only thin references
   may go up to another directory relative to the archive itself. */
static int valid_member(const char *path,unsigned n,int thin) {
    if(!n || n>255 || path[n-1]=='/') return 0;
    unsigned i=path[0]=='/';
    while(i<n) {
        unsigned at=i;
        while(i<n && path[i]!='/') i++;
        unsigned len=i-at;
        if(!(i<n && ((len==1 && path[at]=='.') ||
           (thin && len==2 && path[at]=='.' && path[at+1]=='.'))) && !safe_name(path+at,len)) return 0;
        i++;
    }
    return 1;
}

static int append_path(char *out,unsigned n,const char *path) {
    while(*path) {
        if(*path=='/') { path++; continue; }
        const char *part=path;
        while(*path && *path!='/') path++;
        unsigned len=path-part;
        if(len==1 && part[0]=='.') continue;
        if(len==2 && part[0]=='.' && part[1]=='.') {
            if(!n) return 0;
            while(n && out[--n]!='/') {}
        } else {
            if(n+1+len>=4096 || !safe_name(part,len)) return 0;
            out[n++]='/';
            copy(out+n,part,len);
            n+=len;
        }
    }
    out[n]=0;
    return 1;
}

/* Canonicalize relative CLI arguments against the working directory. Relative references
   stored in // are instead interpreted beside the containing archive. */
static char working_dir[4096];
static int absolute_path(const char *path,const char *parent,char *out) {
    unsigned n=0;
    if(path[0]!='/') {
        if(!working_dir[0] && (ar_getcwd(working_dir,sizeof working_dir)<0 || !working_dir[0])) return 0;
        const char *dir=parent?parent:working_dir;
        n=parent?(unsigned)(base(dir)-dir):length(dir);
        if(n && dir[n-1]=='/') n--;
        copy(out,dir,n);
    }
    return append_path(out,n,path) && *out;
}

/* binutils ar calls libiberty expandargv before parsing the operation.
   Preserve response tokens until the last command (including MRI). */
enum { RSP_LIMIT=1024*1024, RSP_FILES=1999, RSP_DEPTH=32 };
static const char *responses[RSP_FILES],*active[RSP_DEPTH];
static unsigned response_count,response_bytes,arg_count;
static char *response_text;

static const char *drive_path(const char *s) {
    return s[0]=='0' && s[1]==':'?s+2:s;
}

static int same_path(const char *a,const char *b) {
    static char first[4096],second[4096];
    a=drive_path(a); b=drive_path(b);
    if(!folded(base(a),base(b))) return 0;
    return !absolute_path(a,0,first) || !absolute_path(b,0,second) || folded(first,second);
}

static int response_alias(const char *path) {
    for(unsigned i=0;i<response_count;i++)
        if(same_path(path,responses[i])) return 1;
    return 0;
}

static int space(char c) {
    return c==' ' || (c>='\t' && c<='\r');
}

static int expand_arg(char *arg,unsigned depth) {
    if(*arg=='@' && arg[1]) {
        const char *file=arg+1;
        if(depth==RSP_DEPTH || response_count==RSP_FILES)
            return error("too many response files",file);
        for(unsigned i=0;i<depth;i++)
            if(same_path(active[i],file)) return error("recursive response file",file);
        if(!response_text) response_text=(char *)sparse(RSP_LIMIT+RSP_FILES);
        if(!response_text) return error("out of memory",0);
        char *p=response_text+response_bytes+response_count;
        long n=load_bounded(file,(byte *)p,RSP_LIMIT-response_bytes);
        /* Like expandargv, an absent file leaves @name as an operand. */
        if(n==-3) goto literal;
        if(n<0) return error("unreadable or oversized response file",file);
        responses[response_count++]=active[depth]=file;
        response_bytes+=n;
        p[n]=0;
        for(long i=0;i<n;i++) if(!p[i]) return error("NUL in response file",file);
        while(*p) {
            while(space(*p)) p++;
            if(!*p) break;
            char *word=p,*out=p,quote=0;
            while(*p && (quote || !space(*p))) {
                char c=*p++;
                if(c=='\\') {
                    if(!*p) return error("dangling response escape",file);
                    *out++=*p++;
                } else if(quote==c) quote=0;
                else if(!quote && (c=='"' || c=='\'')) quote=c;
                else *out++=c;
            }
            if(quote || out==word || out-word>=4096) return error("invalid response argument",file);
            if(*p) p++;
            *out=0;
            if(expand_arg(word,depth+1)) return 1;
        }
        return 0;
    }
literal:
    if(arg_count==sizeof(paths)/sizeof(*paths)) return error("too many arguments",0);
    paths[arg_count++]=arg;
    return 0;
}

static int expand_args(int argc) {
    static char *original[sizeof(paths)/sizeof(*paths)];
    for(int i=0;i<argc;i++) original[i]=paths[i];
    for(int i=0;i<argc;i++) if(expand_arg(original[i],0)) return -1;
    return (int)arg_count;
}

static byte *thin_store;
static unsigned thin_used;
static void *thin_keep(const void *data,unsigned n) {
    if(!thin_store) thin_store=sparse(LIMIT);
    if(!thin_store || n>LIMIT-thin_used) return 0;
    void *dest=thin_store+thin_used;
    copy(dest,data,n);
    thin_used+=n;
    return dest;
}

static const char *ref_name(const Member *m) {
    return m->container?m->container:m->name;
}

/* Rebase references when adding files or flattening another thin archive.
   Keep explicitly absolute names absolute. */
static const char *new_ref(const char *path,const char *source) {
    static char dest[4096],file[4096],parent[4096];
    char name[256];
    if(!absolute_path(target,0,dest) ||
       (source && !absolute_path(source,0,parent)) ||
       !absolute_path(path,source?parent:0,file) || folded(dest,file)) return 0;
    const char *start=file;
    unsigned n=0;
    if(*path!='/') {
        unsigned common=1;
        for(unsigned i=1;file[i] && file[i]==dest[i];i++)
            if(file[i]=='/') common=i+1;
        for(unsigned i=common;dest[i];i++) if(dest[i]=='/') {
            if(n>252) return 0;
            copy(name+n,"../",3);
            n+=3;
        }
        start+=common;
    }
    unsigned len=length(start);
    if(n+len>255) return 0;
    copy(name+n,start,len+1);
    return thin_keep(name,n+len+1);
}

static int windows_map(const byte *first,const Member *list,unsigned num,
                       const byte *data,byte *out,unsigned size);

static int parse(const byte *file,unsigned size,Member *list,char (*pool)[256],unsigned *total,
                 Format *result) {
    if(size<8) return 0;
    Format f={.darwin=1,.thin=equal(file,thin_magic,8)};
    if(!f.thin && !equal(file,magic,8)) return 0;
    unsigned used=0;
    const byte *index=0,*strings=0;
    unsigned index_size=0,strings_size=0,second_size=0;
    byte terminator='\n';
    for(unsigned pos=8;pos<size;) {
        const byte *h=file+pos;
        unsigned n;
        if(size-pos<HEADER || h[58]!='\x60' || h[59]!='\n' ||
           !numeric(h+16,12,10,0) || !numeric(h+28,6,10,0) ||
           !numeric(h+34,6,10,0) || !numeric(h+40,8,8,0) ||
           !numeric(h+48,10,10,&n)) return 0;
        int proxy=f.thin && h[0]=='/' && h[1]>='0' && h[1]<='9';
        if(!proxy && aligned(n)>size-pos-HEADER) return 0;
        const byte *data=h+HEADER;
        if(!proxy && (n&1) && data[n]!='\n') return 0;
        unsigned len=16;
        while(len && h[len-1]==' ') len--;
        if(!len) return 0;
        if((len==1 && h[0]=='/') || ar_label((const char *)h,len,"/SYM64/")) {
            if(pos==8) {
                f.wide=len>1;
                index=data; index_size=n;
            } else {
                if(!index || f.bsd || f.wide || f.thin || f.second || len!=1 ||
                   pos!=8+HEADER+aligned(index_size)) return 0;
                f.second=pos;
                f.windows=1;
                second_size=n;
            }
        } else if(len==2 && h[0]=='/' && h[1]=='/') {
            if(strings || used || f.bsd) return 0;
            strings=data; strings_size=n;
            /* COFF long names end in NUL. LLVM may count one final LF
               as part of the table. GNU uses slash followed by LF. */
            for(unsigned k=0;k<n && data[k]!='\n';k++) if(!data[k]) {
                if(f.thin || f.wide) return 0;
                terminator=0;
                f.windows=1;
                break;
            }
            for(unsigned k=0;k<n;) {
                if(k+1==n && (data[k]=='\n' || data[k]==terminator)) break;
                unsigned start=k;
                while(k<n && data[k]!=terminator) k++;
                if(k>=n || k==start || (terminator && data[k-1]!='/') ||
                   !valid_member((const char *)data+start,k-start-!!terminator,f.thin)) return 0;
                k++;
            }
        } else {
            const char *name=(const char *)h;
            unsigned extra=0,origin=0;
            if(f.thin && !proxy) return 0;
            if(len>=3 && h[0]=='#' && h[1]=='1' && h[2]=='/') {
                if(strings || (index && !f.bsd) || !numeric(h+3,len-3,10,&extra) ||
                   !extra || extra>n || extra>262) return 0;
                name=(const char *)data;
                len=extra;
                while(len && !name[len-1]) len--;
                f.bsd=1;
                if(((pos+HEADER+extra)|(pos+HEADER+n))&7) f.darwin=0;
            } else if(h[0]=='/') {
                unsigned at;
                unsigned colon=1;
                while(colon<len && h[colon]!=':') colon++;
                if(colon<len && (!proxy || !numeric(h+colon+1,len-colon-1,10,&origin) ||
                                 !origin)) return 0;
                if(f.bsd || !numeric(h+1,colon-1,10,&at) || at>=strings_size ||
                   (at && strings[at-1]!=terminator)) return 0;
                name=(const char *)strings+at;
                len=0;
                while(at+len<strings_size && strings[at+len]!=terminator) len++;
                if(!len || at+len==strings_size) return 0;
                if(terminator) len--;  /* validated trailing slash */
            } else {
                f.darwin=0;
                if(h[len-1]=='/') len--;
                else if(!index && !strings) f.bsd=1;  /* classic unindexed BSD */
            }
            if(!valid_member(name,len,proxy)) return 0;
            if(h[0]!='/' && bsd_index(name,len,&f)) {
                if(pos!=8) return 0;
                index=data+extra; index_size=n-extra;
                pos+=HEADER+aligned(n);
                continue;
            }
            if(used==MAX_MEMBERS) return 0;
            copy(pool[used],name,len);
            pool[used][len]=0;
            Member *m=list+used;
            m->name=pool[used++];
            m->selected=0; m->origin=origin; m->container=0;
            m->pos=pos; m->data=data+extra; m->size=n-extra;
            m->mtime=0;
            for(unsigned j=16;j<28 && h[j]!=' ';j++) m->mtime=m->mtime*10+h[j]-'0';
            m->ownership=h+28;
        }
        pos+=HEADER+(proxy?0:aligned(n));
    }
    *total=used;
    if(index && !check_index(index,index_size,list,used,&f)) return 0;
    if(f.second && !windows_map(index,list,used,file+f.second+HEADER,0,second_size)) return 0;
    f.indexed=index!=0;
    if(result) *result=f;
    return 1;
}

typedef struct {
    Member list[MAX_MEMBERS];
    char pool[MAX_MEMBERS][256];
    unsigned n;
} MriInput;

/* Resolve after checking every header and map entry. A nested origin
   must address an ordinary archive member header, never the data within
   a member. Cache consecutive references to the same containing file. */
static int read_archive(const char *path,const byte *data,unsigned size,Member *list,
                        char (*pool)[256],unsigned *total,Format *result) {
    static char parent[4096],filename[4096],last[4096];
    static MriInput *nested;
    Format f;
    if(!parse(data,size,list,pool,total,&f)) return 0;
    if(result) *result=f;
    if(!f.thin) return 1;
    if(!absolute_path(path,0,parent)) return 0;
    const byte *file=0;
    unsigned len=0;
    int parsed=0,ok=0;
    for(unsigned i=0;i<*total;i++) {
        Member *m=list+i;
        if(!absolute_path(m->name,parent,filename) || folded(filename,parent)) goto done;
        if(!file || !same(last,filename)) {
            release(file);
            allocated-=len;
            if(snapshot(filename,&file,&len)!=1) return 0;
            copy(last,filename,length(filename)+1);
            parsed=0;
        }
        const byte *body=file;
        m->size=len;
        if(m->origin) {
            if(!parsed) {
                if(!nested) nested=(MriInput *)reserve(sizeof *nested);
                if(!nested || len<8 || !equal(file,magic,8) ||
                   !parse(file,len,nested->list,nested->pool,&nested->n,0)) goto done;
                parsed=1;
            }
            const Member *inner=find_header(nested->list,nested->n,m->origin);
            if(!inner) goto done;
            m->container=m->name;
            m->name=thin_keep(inner->name,length(inner->name)+1);
            if(!m->name) goto done;
            body=inner->data;
            m->size=inner->size;
        }
        m->data=thin_keep(body,m->size);
        if(!m->data) goto done;
    }
    ok=1;
done:
    release(file);
    allocated-=len;
    return ok;
}

/* Members need only two-byte alignment. Packed views avoid relying on
   naturally aligned ELF headers or symbols inside an existing archive. */
typedef struct __attribute__((packed)) {
    byte ident[16];
    uint16_t type,machine;
    uint32_t version;
    uint64_t entry,phoff,shoff;
    uint32_t flags;
    uint16_t ehsize,phentsize,phnum,shentsize,shnum,names;
} Ehdr;
typedef struct __attribute__((packed)) {
    uint32_t name,type;
    uint64_t flags,addr,off,size;
    uint32_t link,info;
    uint64_t align,entsize;
} Section;
typedef struct __attribute__((packed)) {
    uint32_t name;
    byte info,other;
    uint16_t section;
    uint64_t value,size;
} Symbol;

/* The KolibriOS binutils i386 backend uses Elf32_External_* layouts.
   Keep the archive directory word size independent of the object class. */
typedef struct __attribute__((packed)) {
    byte ident[16];
    uint16_t type,machine;
    uint32_t version,entry,phoff,shoff,flags;
    uint16_t ehsize,phentsize,phnum,shentsize,shnum,names;
} Ehdr32;
typedef struct __attribute__((packed)) {
    uint32_t name,type,flags,addr,off,size,link,info,align,entsize;
} Section32;
typedef struct __attribute__((packed)) {
    uint32_t name,value,size;
    byte info,other;
    uint16_t section;
} Symbol32;
_Static_assert(sizeof(Ehdr32)==52 && sizeof(Section32)==40 && sizeof(Symbol32)==16,"ELF32");
_Static_assert(sizeof(Ehdr)==64 && sizeof(Section)==64 && sizeof(Symbol)==24,"ELF64");

/* Normalize one record at a time. A large ELF32 section table need
   not be expanded in memory, even for a 64-bit ranlib directory. */
static Section elf_section(const byte *table,unsigned i,int small) {
    if(!small) return ((const Section *)table)[i];
    const Section32 *s=(const Section32 *)table+i;
    return (Section){s->name,s->type,s->flags,s->addr,s->off,s->size,
                     s->link,s->info,s->align,s->entsize};
}

typedef struct {
    unsigned symbols,name_bytes;
    byte *offsets,*strings;
} Index;

static unsigned record_size(void) {
    return (ar_format.wide?8:4)*(ar_format.bsd?2:1);
}

static unsigned index_bytes(const Index *idx) {
    return (idx->symbols+1)*record_size()+idx->name_bytes;
}

static int add_symbol(Index *idx,const Member *m,const byte *name,unsigned n,int import) {
    static const byte prefix[]="__imp_";
    unsigned extra=import?sizeof prefix-1:0;
    unsigned stride=record_size(),width=ar_format.wide?8:4;
    if(!n || n+extra+1+stride>LIMIT-index_bytes(idx)) return 0;
    if(idx->offsets) {
        byte *record=idx->offsets+idx->symbols*stride;
        if(ar_format.bsd) store_word(record,width,idx->name_bytes);
        store_word(record+stride-width,width,m->pos);
        byte *dest=idx->strings+idx->name_bytes;
        if(import) {
            copy(dest,prefix,extra);
            dest+=extra;
        }
        copy(dest,name,n);
        dest[n]=0;
    }
    idx->symbols++;
    idx->name_bytes+=extra+n+1;
    return 1;
}

/* Short import objects and BigObj share the anonymous COFF signature.
   Import name transformations apply to the DLL entry only. The armap
   always uses the original public spelling, even for ordinal imports. */
static int import_exports(const Member *m,Index *idx) {
    const byte *p=m->data;
    if(m->size<20 || u32(p+12)>m->size-20) return 0;
    unsigned end=20+u32(p+12);
    /* Darwin counts its trailing line feeds in the member size. */
    if(end<m->size) {
        if(m->size-end>7 || (m->size&7)) return 0;
        for(unsigned i=end;i<m->size;i++) if(p[i]!='\n') return 0;
    }
    unsigned flags=u16(p+18),type=flags&3,mode=flags>>2;
    if(type>2 || mode>4 || (!mode && !u16(p+16))) return 0;
    unsigned next=20,name_len=0;
    for(unsigned i=0;i<(mode==4?3:2);i++) {
        unsigned start=next;
        while(next<end && p[next]) next++;
        if(start==next || next==end) return 0;
        if(!i) name_len=next-start;
        next++;
    }
    if(next!=end) return 0;
    /* LLVM COFFImportFile emits an IAT symbol for every import. CODE
       and CONST also expose the original name, DATA has no thunk. */
    return add_symbol(idx,m,p+20,name_len,1) &&
           (type==1 || add_symbol(idx,m,p+20,name_len,0));
}

/* Index the same external definitions as BFD's coff_classify_symbol
   and archive.c. The System V map still points to member headers. */
enum { COFF_AUX=0, COFF_MAIN, COFF_WEAK, COFF_VISITING };
static byte *coff_marks;

/* The first word identifies ordinary COFF. Anonymous BigObj and short
   import records put Machine after the two signature words and version. */
static unsigned coff_machine(const Member *m) {
    if(m->size<2) return 0;
    if(m->size>=8 && u32(m->data)==0xffff0000u) return u16(m->data+6);
    return u16(m->data);
}

/* Each nonempty file region must fit and be disjoint from the others.
   A bit per byte bounds the work even for adversarial section order. */
static int claim(unsigned size,unsigned pos,unsigned n) {
    if(!n) return 1;
    if(pos>size || n>size-pos) return 0;
    while(n) {
        unsigned bits=8-(pos&7);
        if(bits>n) bits=n;
        byte mask=((1u<<bits)-1)<<(pos&7);
        if(coff_marks[pos/8]&mask) return 0;
        coff_marks[pos/8]|=mask;
        pos+=bits;
        n-=bits;
    }
    return 1;
}

static int coff_sections(const byte *p,unsigned size,unsigned header,unsigned sections,const byte *str,
                         unsigned len,const byte *kind,unsigned symbols,int i386) {
    for(unsigned i=0;i<sections;i++) {
        const byte *h=p+header+40*i;
        unsigned bytes=u32(h+16),raw=u32(h+20),flags=u32(h+36);
        if(!h[0] || ((flags>>20)&15)==15) return 0;
        if(h[0]=='/') {
            unsigned off=0;
            for(unsigned j=1;j<8 && h[j];j++) {
                if(h[j]<'0' || h[j]>'9') return 0;
                off=off*10+h[j]-'0';
            }
            if(off<4 || off>=len || !str[off]) return 0;
        }
        /* Uninitialized sections carry a size but no file payload. */
        if((raw || !(flags&128)) && !claim(size,raw,bytes)) return 0;
        unsigned rel,n,extra=!!(flags&RELOC_OVERFLOW);
        if(!relocation_table(p,size,h,header+40*sections,&rel,&n) ||
           (n && (flags&128)) || !claim(size,u32(h+24),10*(n+extra))) return 0;
        for(unsigned j=0;j<n;j++) {
            const byte *r=p+rel+10*j;
            unsigned off=u32(r),sym=u32(r+4),type=u16(r+8);
            if(!type) continue;  /* ABSOLUTE is padding on both machines */
            if(!i386 && type==15) {
                /* PAIR carries a displacement instead of a symbol index. */
                if(!j || u16(r-2)!=14) return 0;
                continue;
            }
            unsigned width=i386?i386_width(type):type>16?0:type==1?8:type==10?2:type==12?1:4;
            if(!width || off>bytes || width>bytes-off) return 0;
            /* BFD uses -1 for an absolute i386 R_PCRLONG (PR 17099). */
            if(i386 && type==20 && sym==0xffffffffu) continue;
            if(sym>=symbols || kind[sym]==COFF_AUX) return 0;
        }
        unsigned lines=u16(h+34),off=u32(h+28);
        if(!claim(size,off,6*lines)) return 0;
        for(unsigned j=0;j<lines;j++) {
            const byte *l=p+off+6*j;
            if(!u16(l+4) && (u32(l)>=symbols || kind[u32(l)]==COFF_AUX)) return 0;
        }
    }
    return 1;
}

static int coff_exports(Member *m,Index *idx) {
    static const byte big_uuid[]={0xc7,0xa1,0xba,0xd1,0xee,0xba,0xa9,0x4b,
                                  0xaf,0x20,0xfa,0xf6,0x6a,0xa4,0xdc,0xb8};
    const byte *p=m->data;
    unsigned size=m->size;
    if(size<20) return 0;
    unsigned machine=coff_machine(m);
    if(machine!=COFF_I386 && machine!=COFF_AMD64) return 0;
    int big=!u16(p);
    unsigned sections,off,symbols;
    if(big) {
        if(!u16(p+4)) return import_exports(m,idx);
        if(size<56 || u16(p+4)<2 || !equal(p+12,big_uuid,sizeof big_uuid)) return 0;
        /* Reject unsupported anonymous object payloads and metadata. */
        if(u32(p+28) || u32(p+32) || u32(p+36) || u32(p+40)) return 0;
        sections=u32(p+44);
        off=u32(p+48);
        symbols=u32(p+52);
    } else {
        sections=u16(p+2);
        off=u32(p+8);
        symbols=u32(p+12);
        if(u16(p+16) || (u16(p+18)&0x2002) || sections>0xfeff) return 0;
    }
    unsigned header=big?56:20,stride=big?20:18,debug=big?0xfffffffeu:0xfffe;
    if(!sections || sections>(size-header)/40 || (!off && symbols)) return 0;
    unsigned head=header+40*sections;
    const byte *str=0;
    unsigned len=0;
    if(off) {
        if(off<head || off>size-4 || symbols>(size-off-4)/stride) return 0;
        str=p+off+stride*symbols;
        len=u32(str);
        if(len<4 || len>size-off-stride*symbols || (len>4 && str[len-1])) return 0;
    }
    if(!coff_marks) coff_marks=sparse((LIMIT+7)/8+LIMIT/18);
    if(!coff_marks) return 0;
    byte *kind=coff_marks+(LIMIT+7)/8;
    for(unsigned i=0;i<(size+7)/8;i++) coff_marks[i]=0;
    if(!claim(size,0,head) || !claim(size,off,stride*symbols+len)) return 0;
    const byte *table=p+off;
    for(unsigned i=0;i<symbols;) {
        const byte *s=table+stride*i,*name=s,*a=s+stride;
        unsigned sec=big?u32(s+12):u16(s+12);
        unsigned storage=s[stride-2],aux=s[stride-1],value=u32(s+8);
        if(aux>=symbols-i || (sec>sections && sec<debug)) return 0;
        kind[i]=COFF_MAIN;
        for(unsigned j=1;j<=aux;j++) kind[i+j]=COFF_AUX;
        if(!u32(s)) {
            unsigned at=u32(s+4);
            if(at<4 || at>=len) return 0;
            name=str+at;
        }
        if(!name[0]) return 0;
        if(storage==105 && !sec && !value) {
            /* The fallback of an undefined weak external is a symbol
               table index, possibly forward, followed by search mode. */
            if(aux!=1 || u32(a)>=symbols || !u32(a+4) || u32(a+4)>4) return 0;
            kind[i]=COFF_WEAK;
        }
        if(storage==3 && sec && sec<=sections && aux==1 && a[14]==5) {
            unsigned parent=u16(a+12);  /* associative COMDAT */
            if(big) parent|=u16(a+16)<<16;
            if(!parent || parent>sections || parent==sec) return 0;
        }
        /* C_EXT, C_NT_WEAK and GNU C_WEAKEXT. Section zero with a
           nonzero value is COMMON. N_ABS is global, N_DEBUG is not. */
        if((storage==2 || storage==105 || storage==127) && sec!=debug && (sec || value)) {
            unsigned n=0;
            if(name==s) { while(n<8 && name[n]) n++; }
            else n=length((const char *)name);
            if(!add_symbol(idx,m,name,n,0)) return 0;
        }
        i+=1+aux;
    }
    /* Check forward tags after classifying every auxiliary slot. Walk
       alias chains iteratively so a cycle cannot overflow the stack. */
    for(unsigned i=0;i<symbols;i++) if(kind[i]==COFF_WEAK) {
        unsigned j=i;
        while(kind[j]==COFF_WEAK) {
            kind[j]=COFF_VISITING;
            j=u32(table+stride*(j+1));
        }
        if(kind[j]!=COFF_MAIN) return 0;
        j=i;
        while(kind[j]==COFF_VISITING) {
            kind[j]=COFF_MAIN;
            j=u32(table+stride*(j+1));
        }
    }
    return coff_sections(p,size,header,sections,str,len,kind,symbols,machine==COFF_I386);
}

static int is_coff(const Member *m) {
    return (m->size>=2 && (u16(m->data)==COFF_AMD64 || u16(m->data)==COFF_I386)) ||
           (m->size>=4 && u32(m->data)==0xffff0000u);
}

static int exports(Member *m,Index *idx) {
    enum { SHN_LORESERVE=0xff00, SHN_ABS=0xfff1, SHN_COMMON=0xfff2,
           SHN_XINDEX=0xffff, SHT_SYMTAB_SHNDX=18 };
    if(is_coff(m)) return coff_exports(m,idx);
    const byte *data=m->data;
    unsigned size=m->size;
    if(size<4 || !equal(data,(const byte *)"\177ELF",4)) return 1;  /* ordinary data */
    if(size<7 || data[5]!=1 || data[6]!=1) return 0;
    int small=data[4]==1;
    unsigned sym_size=small?sizeof(Symbol32):sizeof(Symbol);
    unsigned sec_size=small?sizeof(Section32):sizeof(Section);
    uint64_t offset,total;
    unsigned names_index;
    if(small) {
        const Ehdr32 *e=(const Ehdr32 *)data;
        if(size<sizeof(*e) || e->type!=1 || e->machine!=3 || e->version!=1 ||
           e->ehsize!=sizeof(*e) || e->shentsize!=sec_size || e->shoff<sizeof(*e)) return 0;
        offset=e->shoff;
        total=e->shnum;
        names_index=e->names;
    } else {
        const Ehdr *e=(const Ehdr *)data;
        if(data[4]!=2 || size<sizeof(*e) || e->type!=1 || e->machine!=62 || e->version!=1 ||
           e->ehsize!=sizeof(*e) || e->shentsize!=sec_size || e->shoff<sizeof(*e)) return 0;
        offset=e->shoff;
        total=e->shnum;
        names_index=e->names;
    }
    if(offset>size || sec_size>size-offset) return 0;
    const byte *sh=data+offset;
    Section zero=elf_section(sh,0,small);
    /* The null header holds the full count and/or section name index.
       Check the 64-bit count against the member before narrowing it. */
    if(!total) {
        total=zero.size;
        if(total<SHN_LORESERVE) return 0;
    } else if(total>=SHN_LORESERVE || zero.size) return 0;
    if(total>(size-offset)/sec_size) return 0;
    unsigned sections=total;
    if(names_index==SHN_XINDEX) {
        names_index=zero.link;
        if(names_index<SHN_LORESERVE) return 0;
    } else if(names_index>=SHN_LORESERVE || zero.link) return 0;
    if(zero.type || names_index>=sections) return 0;
    Section strings=elf_section(sh,names_index,small);
    if(names_index && strings.type!=3) return 0;
    unsigned table=0,extended=0;
    for(unsigned i=1;i<sections;i++) {
        Section s=elf_section(sh,i,small);
        if(s.type!=8 && (s.off>size || s.size>size-s.off)) return 0;
        if(names_index && s.name>=strings.size) return 0;
        if(s.type==3 && (!s.size || data[s.off] || data[s.off+s.size-1])) return 0;
        if(s.type==2) {
            if(table || !s.link || s.link>=sections || elf_section(sh,s.link,small).type!=3 ||
               !s.size || s.entsize!=sym_size || s.size%sym_size ||
               s.info>s.size/sym_size) return 0;
            table=i;
        } else if(s.type==SHT_SYMTAB_SHNDX) {
            if(extended || s.flags || s.info || s.entsize!=4 || (s.off&3)) return 0;
            extended=i;
        }
        if(s.type==4 || s.type==9) {
            unsigned stride=small?(s.type==4?12:8):(s.type==4?24:16);
            if(s.link>=sections || s.info>=sections || s.entsize!=stride || s.size%stride) return 0;
            Section linked=elf_section(sh,s.link,small);
            if(linked.type!=2) return 0;
            uint64_t symbols=linked.size/sym_size;
            for(unsigned j=0;j<s.size;j+=stride) {
                const byte *rel=data+s.off+j;
                /* ELF32_R_SYM uses the upper 24 bits of a 32-bit r_info. */
                unsigned index=small?u32(rel+4)>>8:u32(rel+12);
                if(index>=symbols) return 0;
            }
        }
    }
    if(!table) return !extended;
    Section tab=elf_section(sh,table,small),parallel=elf_section(sh,extended,small);
    unsigned symbols=tab.size/sym_size;
    if(extended && (parallel.link!=table || parallel.size!=4u*symbols)) return 0;
    Section str=elf_section(sh,tab.link,small);
    const byte *sym=data+tab.off;
    for(unsigned i=0;i<symbols;i++) {
        unsigned at,info,section;
        if(small) {
            const Symbol32 *s=(const Symbol32 *)sym+i;
            at=s->name; info=s->info; section=s->section;
        } else {
            const Symbol *s=(const Symbol *)sym+i;
            at=s->name; info=s->info; section=s->section;
        }
        unsigned bind=info>>4,type=info&15;
        unsigned extra=extended?u32(data+parallel.off+4u*i):0;
        if(at>=str.size || (!i && section)) return 0;
        /* A real section numbered 0xfff1 or 0xfff2 is encoded through
           XINDEX. Only a direct 16-bit value denotes ABS or COMMON.
           Check the parallel words even for non-exported symbols. */
        if(section==SHN_XINDEX) {
            if(extra<SHN_LORESERVE || extra>=sections) return 0;
        } else if(extra || (section!=SHN_ABS && section!=SHN_COMMON &&
                            (section>=SHN_LORESERVE || section>=sections))) return 0;
        if(!section || !at || (bind!=1 && bind!=2 && bind!=10) ||
           type==3 || type==4) continue;
        const char *name=(const char *)data+str.off+at;
        if(!*name) continue;
        if(!add_symbol(idx,m,(const byte *)name,length(name),0)) return 0;
    }
    return 1;
}

static void header(byte *h,const char *name,unsigned n) {
    for(unsigned i=0;i<58;i++) h[i]=' ';
    copy(h,name,length(name));
    h[16]=h[28]=h[34]='0';
    copy(h+40,"100644",6);
    decimal(h+48,n);
    h[58]='\x60'; h[59]='\n';
    if(n&1) h[HEADER+n]='\n';
}

static void member_date(byte *h,const Member *m) {
    if(!real_dates) return;
    decimal(h+16,m->mtime);
    if(m->ownership) copy(h+28,m->ownership,20);
}

/* Darwin marks the directory SORTED when it expects a binary search.
   Original string offsets break ties in physical member order. */
static int ranlib_less(const byte *a,const byte *b,const byte *names,unsigned width,int little) {
    unsigned ai=ar_word(a,width,little),bi=ar_word(b,width,little);
    const byte *p=names+ai,*q=names+bi;
    while(*p && *p==*q) { p++; q++; }
    return *p==*q?ai<bi:*p<*q;
}

static void ranlib_swap(byte *a,byte *b,unsigned stride) {
    byte saved[16];
    copy(saved,a,stride);
    copy(a,b,stride);
    copy(b,saved,stride);
}

static void ranlib_sift(byte *p,const byte *strings,unsigned root,unsigned n,unsigned stride,int little) {
    while(2*root+1<n) {
        unsigned child=2*root+1;
        if(child+1<n && ranlib_less(p+child*stride,p+(child+1)*stride,strings,stride/2,little)) child++;
        if(!ranlib_less(p+root*stride,p+child*stride,strings,stride/2,little)) return;
        ranlib_swap(p+root*stride,p+child*stride,stride);
        root=child;
    }
}

static void sort_records(byte *records,const byte *names,unsigned n,unsigned stride,int little) {
    if(n<2) return;
    for(unsigned i=n/2;i;i--) ranlib_sift(records,names,i-1,n,stride,little);
    while(--n) {
        ranlib_swap(records,records+n*stride,stride);
        ranlib_sift(records,names,0,n,stride,little);
    }
}

/* Validate or emit the second COFF linker member from the checked first
   map. Its offset vector includes even members with no symbols. Sort by
   name, retaining the first map's order for equal names. */
static int windows_map(const byte *first,const Member *list,unsigned num,
                       const byte *data,byte *out,unsigned size) {
    unsigned count=be32(first),owners=8+4*num;
    if(size<owners || count>(size-owners)/2 || count>LIMIT/8) return 0;
    if(out) {
        put_le32(out,num);
        for(unsigned i=0;i<num;i++) put_le32(out+4+4*i,list[i].pos);
        put_le32(out+4+4*num,count);
    } else {
        if(u32(data)!=num || u32(data+4+4*num)!=count) return 0;
        for(unsigned i=0;i<num;i++) if(u32(data+4+4*i)!=list[i].pos) return 0;
    }
    byte *records=reserve(count*8);
    if(!records) return 0;
    unsigned start=4+4*count,at=owners+2*count;
    int ok=0;
    for(unsigned i=0;i<count;i++) {
        const Member *m=find_header(list,num,be32(first+4+4*i));
        if(!m) goto done;
        put32(records+8*i,start);
        put32(records+8*i+4,1+(m-list));
        start+=length((const char *)first+start)+1;
    }
    sort_records(records,first,count,8,0);
    for(unsigned i=0;i<count;i++) {
        unsigned owner=be32(records+8*i+4);
        const byte *name=first+be32(records+8*i);
        unsigned len=length((const char *)name)+1;
        if(len>size-at) goto done;
        if(out) {
            out[owners+2*i]=owner;
            out[owners+2*i+1]=owner>>8;
            copy(out+at,name,len);
        } else if(u16(data+owners+2*i)!=owner || !equal(data+at,name,len)) goto done;
        at+=len;
    }
    ok=at==size || (!out && at+1==size && !data[at]);
done:
    release(records);
    return ok;
}

static int sort_ranlib(Index *idx) {
    if(idx->symbols<2) return 1;
    unsigned stride=record_size();
    sort_records(idx->offsets,idx->strings,idx->symbols,stride,!ar_format.big);
    /* Keep names contiguous in directory order too. LLVM iterates
       Darwin64 string tables sequentially in some archive readers. */
    byte *names=reserve(idx->name_bytes);
    if(!names) return 0;
    unsigned pos=0;
    for(unsigned i=0;i<idx->symbols;i++) {
        byte *record=idx->offsets+i*stride;
        const char *name=(const char *)idx->strings+ar_word(record,stride/2,!ar_format.big);
        unsigned len=length(name)+1;
        store_word(record,stride/2,pos);
        copy(names+pos,name,len);
        pos+=len;
    }
    copy(idx->strings,names,pos);
    release(names);
    return 1;
}

/* #1/len includes the padded filename in the member's declared size. */
static void bsd_header(byte *h,const char *name,unsigned extra,unsigned size) {
    header(h,"#1/",extra+size);
    decimal(h+3,extra);
    unsigned n=length(name);
    copy(h+HEADER,name,n);
    for(unsigned i=n;i<extra;i++) h[HEADER+i]=0;
}

/* A GNU inline name is followed by '/'. Escape literals that would
   otherwise resemble a BSD directory or an extended-name prefix.
   Store even short paths in // so a reader cannot split at the first '/'. */
static int gnu_long(const char *name,unsigned n) {
    return n>SYSV_NAME || base(name)!=name || (n==2 && name[0]=='#' && name[1]=='1') || bsd_index(name,n,0);
}

/* ELF64 BFD's traditional System V format leaves one byte for '/'.
   Use the same width while computing offsets and writing the headers.
   Never shorten the pathname passed to snapshot_date or a symbol name. */
static unsigned stored_length(const char *name) {
    unsigned n=length(name);
    return traditional_op && n>SYSV_NAME?SYSV_NAME:n;
}

/* The sparse layout contains only the directory, name table, headers
   and padding at their final offsets. Stream member bytes directly from
   the immutable input snapshots. A single commit covers the whole file. */
static int publish_archive(const byte *file,unsigned size,int create) {
    if(ar_format.thin) return publish(target,file,size,create);
    if(response_alias(target) || ar_mutate(6,target,create,0)) return 0;
    unsigned cursor=0;
    for(unsigned i=0;i<count;i++) {
        Member *m=members+i;
        unsigned start=m->pos+HEADER+(ar_format.bsd?m->longoff:0);
        if(start<cursor || start>size || m->size>size-start ||
           !append_bytes(file+cursor,start-cursor) || !append_bytes(m->data,m->size))
            return finish_write(0);
        cursor=start+m->size;
    }
    return finish_write(append_bytes(file+cursor,size-cursor));
}

static int rebuild(int indexed,int create) {
    Index idx={0,0,0,0};
    uint64_t bytes=8;
    unsigned names_size=0;
    for(unsigned i=0;i<count;i++) {
        Member *m=members+i;
        if(!exports(m,&idx))
            return error(coff_machine(m)==COFF_I386?"invalid i386 COFF object or oversized index":
                                    is_coff(m)?"invalid AMD64 COFF object or oversized index":
                                    m->size>4 && m->data[4]==1?"invalid ELF32 object or oversized index":
                                    "invalid ELF64 object or oversized index",m->name);
        unsigned n=stored_length(m->name);
        /* A shortened name must still round-trip through the archive
           reader and FAT extraction. Do not split a UTF-8 sequence or
           silently fall back to a // table for a reserved spelling. */
        if(traditional_op && (!safe_name(m->name,n) || ((byte)m->name[n]&0xc0)==0x80 ||
                              gnu_long(m->name,n)))
            return error("invalid traditional member name",m->name);
        if(ar_format.thin) {
            bytes+=HEADER;
            if(i && same(ref_name(m),ref_name(m-1))) m->longoff=m[-1].longoff;
            else {
                m->longoff=names_size;
                names_size+=length(ref_name(m))+2;
            }
        } else if(ar_format.bsd) {
            if(bsd_index(m->name,n,0)) return error("reserved BSD member name",m->name);
            /* The directory always ends on an 8-byte boundary. */
            m->longoff=n+((0u-bytes-HEADER-n)&7);
            unsigned pad=ar_format.darwin?(-m->size&7):0;
            bytes+=HEADER+aligned(m->longoff+m->size+pad);
        } else {
            bytes+=HEADER+aligned(m->size);
            if(gnu_long(m->name,n)) {
                m->longoff=names_size;
                names_size+=n+(ar_format.windows?1:2);
            }
        }
    }
    unsigned map=index_bytes(&idx);
    if(indexed) bytes+=HEADER+(ar_format.bsd?20+((map+7)&~7u):aligned(map));
    unsigned second=0;
    if(indexed && ar_format.windows) {
        second=8+4*count+2*idx.symbols+idx.name_bytes;
        bytes+=HEADER+aligned(second);
    }
    if(names_size) bytes+=HEADER+aligned(names_size);
    if(bytes>LIMIT) return error("archive too large",target);
    byte *file=sparse(bytes);
    if(!file) return error("out of memory",0);
    copy(file,ar_format.thin?thin_magic:magic,8);
    unsigned pos=8;
    byte *linker=0;
    if(indexed) {
        unsigned width=ar_format.wide?8:4;
        unsigned records=idx.symbols*record_size();
        byte *h=file+pos;
        if(ar_format.bsd) {
            unsigned padded=(map+7)&~7u;
            bsd_header(h,bsd_label(ar_format.wide,ar_format.sorted),20,padded);
            byte *dir=h+HEADER+20;
            store_word(dir,width,records);
            store_word(dir+width+records,width,idx.name_bytes);
            for(unsigned i=map;i<padded;i++) dir[i]=0;
            idx.offsets=dir+width;
            idx.strings=dir+2*width+records;
            pos+=HEADER+20+padded;
        } else {
            header(h,ar_format.wide?"/SYM64/":"/",map);
            byte *dir=h+HEADER;
            store_word(dir,width,idx.symbols);
            idx.offsets=dir+width;
            idx.strings=idx.offsets+records;
            pos+=HEADER+aligned(map);
        }
        if(map_time) decimal(h+16,map_time);
        if(second) {
            header(file+pos,"/",second);
            if(map_time) decimal(file+pos+16,map_time);
            linker=file+pos+HEADER;
            pos+=HEADER+aligned(second);
        }
        idx.symbols=0;
        idx.name_bytes=0;
    }
    byte *longs=file+pos;
    if(names_size) {
        header(longs,"//",names_size);
        if(ar_format.thin) decimal(longs+48,aligned(names_size));
        longs+=HEADER;
        pos+=HEADER+aligned(names_size);
    }
    for(unsigned i=0;i<count;i++) {
        Member *m=members+i;
        m->pos=pos;
        if(indexed && !exports(m,&idx)) {
            release(file);
            return error("cannot index",m->name);
        }
        byte *h=file+pos;
        if(ar_format.thin) {
            /* Only the proxy header is present. Its size describes the
               external file, so it has no local data or alignment byte. */
            header(h,"/",0);
            member_date(h,m);
            decimal(h+48,m->size);
            unsigned at=1+decimal(h+1,m->longoff);
            if(m->origin) {
                h[at++]=':';
                decimal(h+at,m->origin);
            }
            const char *name=ref_name(m);
            unsigned n=length(name);
            copy(longs+m->longoff,name,n);
            copy(longs+m->longoff+n,"/\n",2);
            pos+=HEADER;
            continue;
        }
        if(ar_format.bsd) {
            unsigned pad=ar_format.darwin?(-m->size&7):0;
            bsd_header(h,m->name,m->longoff,m->size+pad);
            member_date(h,m);
            byte *body=h+HEADER+m->longoff;
            for(unsigned j=0;j<pad;j++) body[m->size+j]='\n';
            pos+=HEADER+aligned(m->longoff+m->size+pad);
            continue;
        }
        header(h,"",m->size);
        member_date(h,m);
        unsigned n=stored_length(m->name);
        if(gnu_long(m->name,n)) {
            h[0]='/';
            decimal(h+1,m->longoff);
            copy(longs+m->longoff,m->name,n);
            if(ar_format.windows) longs[m->longoff+n]=0;
            else copy(longs+m->longoff+n,"/\n",2);
        } else {
            copy(h,m->name,n);
            h[n]='/';
        }
        pos+=HEADER+aligned(m->size);
    }
    if(indexed && ar_format.sorted && !sort_ranlib(&idx)) {
        release(file);
        return error("out of memory",0);
    }
    if(pos!=bytes || (indexed && map!=index_bytes(&idx))) {
        release(file);
        return error("archive layout error",target);
    }
    if(linker && !windows_map(file+8+HEADER,members,count,0,linker,second)) {
        release(file);
        return error("cannot build COFF linker members",target);
    }
    int saved=publish_archive(file,pos,create);
    release(file);
    if(!saved) return error("cannot commit archive",target);
    return 0;
}

/* Each explicit d/x operand counts among the remaining matches. For
   replacement, skip inputs already added by this invocation as well. */
static int matches(const char *a,const char *b) {
    if(full_path) return same(a,b);
    a=base(a);
    b=base(b);
    if(!traditional_op) return same(a,b);
    /* binutils/ar.c normalize: r compares two normalized basenames.
       For selection only the operand is shortened. Never extract or
       delete an unshortened member by an ambiguous prefix. */
    unsigned n=stored_length(b);
    return (traditional_op=='r'?stored_length(a):length(a))==n &&
           equal((const byte *)a,(const byte *)b,n);
}

static int locate(const char *name,unsigned occurrence) {
    for(unsigned i=0;i<count;i++) {
        if(members[i].selected || !matches(members[i].name,name)) continue;
        if(--occurrence==0) return (int)i;
    }
    return -1;
}

static void action(char op,const char *name) {
    char prefix[]={op,' ','-',' ',0};
    print(prefix); print(name); print("\r\n");
}

/* GNU ar's move_members cuts the old entry before looking up the
   position. replace_members locates the anchor in the original list.
   Re-evaluate the first matching anchor for every operand. */
static void reposition(unsigned at,char op,const char *anchor,int after) {
    unsigned dest=count;
    if(anchor) for(unsigned j=0;j<count;j++) {
        if(op=='m' && j==at) continue;
        if(matches(members[j].name,anchor)) { dest=j+after; break; }
    }
    if(dest>at) dest--;
    if(at==dest) return;
    Member saved;
    copy(&saved,members+at,sizeof saved);
    while(at!=dest) {
        unsigned next=at<dest?at+1:at-1;
        copy(members+at,members+next,sizeof saved);
        at=next;
    }
    copy(members+dest,&saved,sizeof saved);
}

static int add_ref(const char *path,const char *inner,unsigned origin,const byte *data,
                   unsigned size,uint64_t stamp,char op,const char *anchor,int after) {
    if(!path) return error("invalid thin reference",0);
    const char *name=origin?thin_keep(inner,length(inner)+1):path;
    if(!name) return error("thin input too large",path);
    int at=op=='q'?-1:locate(name,1);
    if(newer_only && at>=0 && stamp<=members[at].mtime) {
        members[at].selected=1;
        return 0;
    }
    if(at<0 && count==MAX_MEMBERS) return error("too many members",0);
    unsigned slot=at<0?count++:(unsigned)at;
    Member *m=members+slot;
    m->data=thin_keep(data,size);
    if(!m->data) return error("thin input too large",path);
    m->name=name;
    m->container=origin?path:0;
    m->origin=origin;
    m->size=size;
    m->mtime=stamp;
    m->ownership=0;
    m->selected=1;
    replaced=1;
    if(anchor) reposition(slot,op,anchor,after);
    if(verbose) action(at<0?'a':'r',name);
    return 0;
}

static int add_thin(const char *path,char op,const char *anchor,int after) {
    static MriInput *source;
    const char *ref=new_ref(path,0);
    if(!ref) return error("invalid thin input",path);
    const byte *data;
    unsigned size;
    uint64_t stamp;
    if(snapshot_date(path,&data,&size,&stamp,0)!=1) return error("cannot read",path);
    if(size>=8 && (equal(data,magic,8) || equal(data,thin_magic,8))) {
        if(!source) source=(MriInput *)reserve(sizeof *source);
        Format f;
        if(!source || !read_archive(path,data,size,source->list,source->pool,&source->n,&f))
            return error("invalid input archive",path);
        /* Flatten thin inputs directly. For an ordinary archive retain
           the original header offset of each referenced member. */
        for(unsigned j=0;j<source->n;j++) {
            Member *m=source->list+j;
            const char *name=f.thin?new_ref(ref_name(m),path):ref;
            if(add_ref(name,m->name,f.thin?m->origin:m->pos,m->data,m->size,m->mtime,
                       op,anchor,after)) return 1;
        }
    } else if(add_ref(ref,0,0,data,size,stamp,op,anchor,after)) return 1;
    release(data);
    allocated-=size;
    return 0;
}

static int update(int first,int argc,char op,const char *anchor,int after) {
    for(int i=first;i<argc;i++) {
        if(ar_format.thin && op!='m') {
            if(add_thin(paths[i],op,anchor,after)) return 1;
            continue;
        }
        const char *name=full_path?paths[i]:base(paths[i]);
        int at=op=='q'?-1:locate(name,1);
        if(op=='m') {
            if(at<0) return error("no such member",paths[i]);
            reposition(at,op,anchor,after);
            if(verbose) action('m',name);
            continue;
        }
        if(!valid_member(name,length(name),0) || same_path(paths[i],target))
            return error("invalid input name",paths[i]);
        if(at<0 && count==MAX_MEMBERS) return error("too many members",0);
        unsigned slot=at<0?count++:(unsigned)at;
        Member *m=members+slot;
        int result=snapshot_date(paths[i],&m->data,&m->size,&m->mtime,
                                 newer_only && at>=0?m:0);
        if(result==2) { m->selected=1; continue; }
        if(result!=1) return error("cannot read",paths[i]);
        m->name=name;
        m->ownership=0;
        m->selected=1;
        replaced=1;
        if(anchor) reposition(slot,op,anchor,after);
        if(verbose) action(at<0?'a':'r',name);
    }
    return 0;
}

static int output(const byte *p,unsigned n) {
    while(n) {
        long sent=console_out((const char *)p,n>512?512:n);
        if(sent<=0 || sent>n) return 0;
        p+=sent; n-=sent;
    }
    return 1;
}

/* These first components are volume selectors when the working directory is the root.
   0:/ bypasses system directory aliases but not physical disk selectors. */
static int volume_name(char *s) {
    if(folded(s,"rd") || folded(s,"k") || folded(s,"kolibrios")) return 1;
    unsigned n=length(s),end=n;
    while(n && s[n-1]>='0' && s[n-1]<='9') n--;
    if(n==end) return 0;
    char digit=s[n];
    s[n]=0;
    int disk=folded(s,"hd") || folded(s,"sd") || folded(s,"vblk") ||
             folded(s,"nvme") || folded(s,"mmc") || folded(s,"usbhd") ||
             folded(s,"tmp") || folded(s,"vd") || folded(s,"cd") || folded(s,"sr");
    s[n]=digit;
    return disk;
}

/* The stored spelling, not the command-line selector, determines where
   GNU ar extracts. Resolve dot components before checking the first name.
   Pin / to volume zero so a user-defined system alias cannot redirect it. */
static const char *extract_path(const char *name,int check) {
    static char buf[4098];
    char *path=buf+2;
    if(*name=='/' || !absolute_path(name,0,path)) return 0;
    int root=same(working_dir,"/") || same(working_dir,"0:/");
    if(same(working_dir,"/")) {
        path=buf;
        path[0]='0'; path[1]=':';
    }
    if(!check) return path;
    if(length(path)>=4096) return 0;
    char *part=path+length(path);
    /* Ignore the trusted working directory, including an explicit mounted volume. */
    unsigned prefix=length(working_dir);
    if(working_dir[prefix-1]!='/') prefix++;
    if(same(working_dir,"/")) prefix+=2;
    char *first=path+prefix;
    for(char *p=first;p<=part;p++) if(*p=='/' || !*p) {
        char next=*p;
        *p=0;
        if(root && volume_name(first)) return 0;
        root=0;
        if(ar_mutate(19,path,0,0)>=0) return 0;  /* do not follow symbolic links */
        uint64_t info[5];
        long status=ar_mutate(34,path,(long)info,sizeof(info));
        if(next) {
            if(status || !(info[0]&16)) return 0;
        } else if(status!=-3 && (status || (info[0]&16))) return 0;
        *p=next;
    }
    return path;
}

/* Resolve every selection before the first write. Repeated identical
   names retain the normal last-write behaviour. Reject distinct archive
   names that would overwrite each other after case folding or ./ removal. */
static unsigned extraction[MAX_MEMBERS];
static int extract(unsigned total,const char *script) {
    static unsigned hash[MAX_MEMBERS];
    for(unsigned i=0;i<total;i++) {
        const char *name=members[extraction[i]].name;
        unsigned stamp;
        if(preserve_dates && !fat_stamp(members[extraction[i]].mtime,&stamp))
            return error("date outside FAT range",name);
        if(folded(base(name),base(target))) return error("would replace archive",name);
        if(script && folded(base(name),base(script))) return error("would replace script",name);
        if(response_alias(name)) return error("would replace response file",name);
        const char *path=extract_path(name,1);
        if(!path) return error("unsafe extraction",name);
        unsigned key=0;
        for(;*path;path++) key=key*31+(*path>='a' && *path<='z'?*path-32:*path);
        hash[i]=key;
        for(unsigned j=0;j<i;j++) {
            if(key!=hash[j]) continue;
            const char *other=members[extraction[j]].name;
            if(!same(name,other) && same_path(name,other)) return error("conflicting outputs",name);
        }
    }
    for(unsigned i=0;i<total;i++) {
        Member *m=members+extraction[i];
        const char *path=extract_path(m->name,0);
        if(!path || !publish(path,m->data,m->size,0)) return error("cannot extract",m->name);
        if(preserve_dates) {
            unsigned stamp;
            if(!fat_stamp(m->mtime,&stamp) || ar_mutate(16,path,stamp,0))
                return error("cannot set extracted date",m->name);
        }
        if(verbose) action('x',m->name);
    }
    return 0;
}

static int selected_members(int first,int argc,char op,unsigned occurrence) {
    for(int i=first;i<argc;i++) {
        int at=locate(paths[i],occurrence);
        if(at<0) return error("no such member",paths[i]);
        members[at].selected=1;
    }
    if(op=='x') {
        unsigned n=0;
        for(unsigned i=0;i<count;i++) if(first==argc || members[i].selected) extraction[n++]=i;
        return extract(n,0);
    }
    unsigned kept=0;
    for(unsigned i=0;i<count;i++) {
        Member *m=members+i;
        if(!m->selected && (first!=argc || op=='d')) {
            if(op=='d') {
                if(kept!=i) copy(members+kept,m,sizeof *m);
                kept++;
            }
            continue;
        }
        if(op=='t') {
            if(verbose) {
                byte text[12];
                unsigned n=decimal(text,m->size);
                text[n++]=' ';
                if(!output(text,n)) return 1;
            }
            print(m->name); print("\r\n");
        } else if(op=='p') {
            if(verbose) action('p',m->name);
            if(!output(m->data,m->size)) return error("console write failed",m->name);
        } else if(verbose) action('d',m->name);
    }
    if(op=='d') count=kept;
    return 0;
}

/* GNU ar MRI compatibility. Keep staged edits separate from every input
   archive so OPEN and ADDLIB can read the same file until SAVE. */
static MriInput *input;
static char script_name[4096],archive_name[4096],line[4096];
static byte *storage;
static unsigned used;
static int creating,opened_thin;

static int same_output(const char *a,const char *b) {
    return a && b && folded(base(a),base(b));
}

/* The member bytes outlive a command, its tokens and temporary snapshots.
   Reclaim replaced and deleted data on demand. Many small inputs share
   one process block rather than exhausting the block table. */
static byte *retain(const byte *data,unsigned size) {
    if(size>LIMIT-used) {
        unsigned total=size;
        for(unsigned i=0;i<count;i++) {
            if(members[i].size>LIMIT-total) return 0;
            total+=members[i].size;
        }
        byte *fresh=sparse(LIMIT);
        if(!fresh) return 0;
        used=0;
        for(unsigned i=0;i<count;i++) {
            Member *m=members+i;
            copy(fresh+used,m->data,m->size);
            m->data=fresh+used;
            used+=m->size;
        }
        release(storage);
        storage=fresh;
    }
    byte *result=storage+used;
    copy(result,data,size);
    used+=size;
    return result;
}

static void mri_set(unsigned i,const char *name,const byte *data,unsigned size) {
    /* All MRI slots, including the free ones, own distinct name buffers.
       A permutation moves the buffer pointer along with the data. */
    if(name!=members[i].name) copy((char *)members[i].name,name,length(name)+1);
    members[i].data=data;
    members[i].size=size;
    members[i].selected=0;
}

static void exchange(unsigned i,unsigned j) {
    Member saved;
    copy(&saved,members+i,sizeof saved);
    copy(members+i,members+j,sizeof saved);
    copy(members+j,&saved,sizeof saved);
}

static void reverse_members(unsigned n) {
    for(unsigned i=0;i<n/2;i++) exchange(i,n-i-1);
}

/* Batch a whole ADDLIB or ADDMOD into a single linear-time prepend. */
static void prepend_batch(unsigned old) {
    reverse_members(old);
    reverse_members(count);
}

static int stage_member(const char *name,const byte *data,unsigned size) {
    if(count==MAX_MEMBERS) return error("too many members",0);
    byte *p=retain(data,size);
    if(!p) return error("cannot stage member",name);
    mri_set(count++,name,p,size);
    return 0;
}

static int mri_open(const char *path,int create) {
    if(same_output(path,script_name)) return error("would replace script",path);
    if(!safe_name(base(path),length(base(path)))) return error("invalid archive name",path);
    copy(archive_name,path,length(path)+1);
    target=archive_name;
    count=used=thin_used=0;
    opened_thin=0;
    for(unsigned i=0;i<MAX_MEMBERS;i++) members[i].name=names[i];
    if(create) {
        ar_format=(Format){0};
        uint64_t info[5];
        long status=ar_mutate(34,path,(long)info,sizeof(info));
        if(status!=-3 && (status || (info[0]&16))) return error("cannot create",path);
        creating=status==-3;
        return 0;
    }
    creating=0;
    const byte *data;
    unsigned size;
    if(snapshot(path,&data,&size)!=1) return error("cannot open",path);
    if(!read_archive(path,data,size,members,names,&count,&ar_format)) return error("invalid archive",path);
    /* GNU MRI opens a thin input as a list of files and creates a
       regular archive on SAVE. Never publish a member's external path. */
    opened_thin=ar_format.thin;
    if(opened_thin) ar_format=(Format){0};
    for(unsigned i=0;i<count;i++) {
        Member *m=members+i;
        if(opened_thin) {
            const char *name=base(m->name);
            copy(names[i],name,length(name)+1);
            m->name=names[i];
            m->container=0;
            m->origin=0;
        }
        m->data=retain(m->data,m->size);
        if(!m->data) return error("cannot stage member",m->name);
    }
    release(data);
    allocated-=size;
    return 0;
}

static int mri_module(const char *path,int replace) {
    const char *name=base(path);
    if(!safe_name(name,length(name)) || folded(path,target))
        return error("invalid input name",path);
    const byte *data;
    unsigned size;
    if(snapshot(path,&data,&size)!=1) return error("cannot read",path);
    if(!replace) {
        if(stage_member(name,data,size)) return 1;
    } else {
        int found=0;
        for(unsigned i=0;i<count;i++) if(matches(members[i].name,name)) {
            members[i].size=0;
            found=1;
        }
        if(!found && count==MAX_MEMBERS) return error("too many members",0);
        byte *p=retain(data,size);
        if(!p) return error("cannot stage member",name);
        if(!found) mri_set(count++,name,p,size);
        else for(unsigned i=0;i<count;i++)
            if(matches(members[i].name,name)) mri_set(i,name,p,size);
    }
    release(data);
    allocated-=size;
    return 0;
}

static int mri_delete(const char *name) {
    unsigned kept=0;
    for(unsigned i=0;i<count;i++) {
        Member *m=members+i;
        if(!matches(name,m->name)) {
            if(i!=kept) exchange(i,kept);
            kept++;
        }
    }
    if(kept==count) return error("no such member",name);
    count=kept;
    return 0;
}

static int describe(Member *m,byte *file,unsigned *length_out) {
    byte text[270];
    unsigned n=0;
    if(verbose) {
        n=decimal(text,m->size);
        text[n++]=' ';
    }
    unsigned len=length(m->name);
    copy(text+n,m->name,len);
    n+=len;
    if(!file) text[n++]='\r';
    text[n++]='\n';
    if(!file) return output(text,n)?0:error("console write failed",0);
    if(n>LIMIT-*length_out) return error("directory too large",0);
    copy(file+*length_out,text,n);
    *length_out+=n;
    return 0;
}

/* arparse.y builds the module list backwards. ADDMOD and selected
   ADDLIB then prepend each entry. Whole-library ADDLIB traverses its
   source forwards and prepends, reversing the source archive. */
static int mri_library(const char *path,int first,int end,const char *dest,int add) {
    if(dest && (same_output(dest,path) || same_output(dest,target) ||
                same_output(dest,script_name))) return error("unsafe directory output",dest);
    if(!input) input=(MriInput *)reserve(sizeof *input);
    if(!input) return error("out of memory",0);
    const byte *data;
    unsigned size;
    if(snapshot(path,&data,&size)!=1) return error("cannot open",path);
    thin_used=0;
    Format f;
    if(!read_archive(path,data,size,input->list,input->pool,&input->n,&f))
        return error("invalid archive",path);
    if(f.thin) for(unsigned i=0;i<input->n;i++) {
        const char *source=ref_name(input->list+i);
        if(same_output(source,dest) || (add && same_output(source,target)))
            return error("would overwrite thin member",source);
    }
    byte *out=dest?sparse(LIMIT):0;
    if(dest && !out) return error("out of memory",0);
    unsigned n=0,old=count;
    int all=first==end;
    do {
        const char *name=all?0:base(paths[--end]);
        int found=0;
        for(unsigned j=0;j<input->n;j++) {
            Member *m=input->list+j;
            if(name && !same(base(m->name),name)) continue;
            found=1;
            if(add) {
                if(stage_member(base(m->name),m->data,m->size)) return 1;
            } else if(describe(m,out,&n)) return 1;
        }
        if(name && !found) return error("no such member",name);
    } while(end>first);
    if(add) prepend_batch(old);
    if(dest && !publish(dest,out,n,0)) return error("cannot write directory",dest);
    release(out);
    release(data);
    allocated-=size;
    return 0;
}

static char mri_left[]="(",mri_right[]=")";

/* Tokenize one logical line into the normal argument workspace. Preserve
   quoted spaces, parentheses and commas in filenames. */
static int mri_tokens(void) {
    int n=0,comma=0;
    char *p=line,*q=arguments;
    while(*p) {
        if(*p==' ' || *p=='\t') { p++; continue; }
        if(*p==',') {
            if(n<2 || comma || paths[n-1]==mri_left || paths[n-1]==mri_right) return -1;
            p++; comma=1; continue;
        }
        if(n==(int)(sizeof paths/sizeof *paths)) return -1;
        if(*p=='(' || *p==')') {
            if(comma) return -1;
            paths[n++]=*p++=='('?mri_left:mri_right;
            continue;
        }
        comma=0;
        char *start=q;
        int quoted=0;
        while(*p) {
            char c=*p;
            if(!quoted && (c==' ' || c=='\t' || c==',' || c=='(' || c==')')) break;
            if(c=='"') quoted=!quoted;
            else *q++=c;
            p++;
        }
        if(quoted || q==start) return -1;
        *q++=0;
        paths[n++]=start;
    }
    return comma?-1:n;
}

static int mri_command(void) {
    int argc=mri_tokens();
    if(argc<0) return error("invalid MRI syntax",0);
    if(!argc) return 0;
    const char *cmd=paths[0];
    if(argc==1 && folded(cmd,"END")) return -1;
    if(argc==1 && folded(cmd,"VERBOSE")) { verbose=!verbose; return 0; }
    int directory=folded(cmd,"DIRECTORY"),add=folded(cmd,"ADDLIB");
    if(directory || add) {
        if(add && !target) return error("no open archive",0);
        if(argc<2 || paths[1]==mri_left || paths[1]==mri_right) goto syntax;
        int first=2,end=2,next=2;
        if(argc>2 && paths[2]==mri_left) {
            first=end=3;
            while(end<argc && paths[end]!=mri_right) {
                if(paths[end]==mri_left) goto syntax;
                end++;
            }
            if(end==argc) goto syntax;
            next=end+1;
        }
        const char *dest=0;
        if(directory && next<argc) dest=paths[next++];
        if(next!=argc || dest==mri_left || dest==mri_right) goto syntax;
        return mri_library(paths[1],first,end,dest,add);
    }
    for(int i=0;i<argc;i++) if(paths[i]==mri_left || paths[i]==mri_right) goto syntax;
    if(argc==2 && (folded(cmd,"CREATE") || folded(cmd,"OPEN")))
        return mri_open(paths[1],folded(cmd,"CREATE"));
    if(argc==1 && folded(cmd,"CLEAR")) { count=used=0; return 0; }
    if(!target) return error("no open archive",0);
    if(argc==1 && folded(cmd,"SAVE")) {
        if(rebuild(1,creating)) return 1;
        target=0;
        count=used=0;
        return 0;
    }
    if(argc==1 && folded(cmd,"LIST")) {
        print("Current open archive is "); print(target); print("\r\n");
        verbose=1;
        for(unsigned i=0;i<count;i++) if(describe(members+i,0,0)) return 1;
        return 0;
    }
    if(argc<2) goto syntax;
    if(folded(cmd,"EXTRACT")) {
        if(opened_thin) return error("cannot extract from a thin archive",target);
        unsigned n=0;
        for(int i=argc-1;i>0;i--) {
            const char *name=base(paths[i]);
            int at=locate(name,1);
            if(at<0) return error("no such member",name);
            extraction[n++]=at;
        }
        return extract(n,script_name);
    }
    int replace=folded(cmd,"REPLACE"),del=folded(cmd,"DELETE");
    if(!replace && !del && !folded(cmd,"ADDMOD")) goto syntax;
    unsigned old=count;
    for(int i=argc-1;i>0;i--) {
        if(del?mri_delete(base(paths[i])):mri_module(paths[i],replace)) return 1;
    }
    if(!replace && !del) prepend_batch(old);
    return 0;
syntax:
    return error("invalid MRI syntax",cmd);
}

static int mri_run(const char *file) {
    const byte *script=0;
    unsigned size=0,pos=0,n=0,line_no=1;
    if(file) {
        copy(script_name,file,length(file)+1);
        if(snapshot(script_name,&script,&size)!=1) return error("cannot read script",script_name);
    } else print("AR >");
    storage=sparse(LIMIT);
    if(!storage) return error("out of memory",0);
    int skip_lf=0;
    unsigned continued=0;
    for(;;) {
        char c=0;
        int eof=0;
        if(script) {
            if(pos==size) eof=1;
            else c=script[pos++];
        } else {
            long got=ar_read(&c);
            if(got<0) return error("console read failed",0);
            if(!got || c==4 || c==26) eof=1;
            if(c==27) return 0;
            if(c==8) {
                if(n) { n--; print("\b \b"); }
                continue;
            }
        }
        if(skip_lf && c=='\n') { skip_lf=0; continue; }
        skip_lf=c=='\r';
        if(!eof && c!='\r' && c!='\n') {
            if((byte)c<32 && c!='\t') return error("invalid MRI character",0);
            if(n+1>=sizeof line) return error("MRI line too long",0);
            line[n++]=c;
            if(!script) console_out(&c,1);
            continue;
        }
        if(!script) print("\r\n");
        int quoted=0;
        for(unsigned j=0;j<n;j++) {
            if(line[j]=='"') quoted=!quoted;
            if(!quoted && (line[j]==';' || line[j]=='*')) { n=j; break; }
        }
        while(n && (line[n-1]==' ' || line[n-1]=='\t')) n--;
        if(!quoted && n && line[n-1]=='+') {
            if(eof) return error("unfinished MRI continuation",0);
            line[n-1]=' ';
            continued=n;
        } else {
            if(eof && continued && n<=continued) return error("unfinished MRI continuation",0);
            line[n]=0;
            int result=mri_command();
            if(result<0) return 0;
            if(result) {
                byte text[10];
                unsigned digits=decimal(text,line_no);
                print("ar: MRI line "); output(text,digits); print("\r\n");
                return 1;
            }
            if(eof) return 0;
            n=continued=0;
        }
        line_no++;
        if(!script) print(continued?"   >":"AR >");
    }
}

/* Time services return the native binary calendar. Retry over midnight,
   as in KTCC time(), and use the same UTC conversion as member dates. */
static int map_clock(void) {
    for(int i=0;i<3;i++) {
        long date=ar_clock(0),clock=ar_clock(3);
        if(date>0 && clock>=0 && date==ar_clock(0) &&
           file_seconds((uint64_t)date<<32 | (unsigned)clock,&map_time)) return 1;
    }
    return 0;
}

static int ranlib_archive(int touch,int use_clock) {
    const byte *file;
    unsigned size;
    int found=snapshot(target,&file,&size);
    if(found!=1) return error(found?"cannot read":"cannot open",target);
    int status=0;
    thin_used=0;
    if(touch) {
        /* parse validates the map and its member offsets. Touch does not
           need to open the external members of a thin archive. A map is
           always the first header, including BSD extended-name maps. */
        if(!parse(file,size,members,names,&count,&ar_format))
            status=error("invalid archive",target);
        else if(!ar_format.indexed)
            status=error("no archive map to update",target);
        else if(use_clock && !map_clock())
            status=error("cannot read clock",target);
        else {
            byte *date=(byte *)file+8+16;
            for(unsigned i=decimal(date,map_time);i<12;i++) date[i]=' ';
            if(ar_format.second) copy((byte *)file+ar_format.second+16,date,12);
            if(!publish(target,file,size,0)) status=error("cannot commit archive",target);
        }
    } else if(!read_archive(target,file,size,members,names,&count,&ar_format))
        status=error("invalid archive or missing member",target);
    else if(use_clock && !map_clock())
        status=error("cannot read clock",target);
    else status=rebuild(1,0);
    release(file);
    allocated-=size;
    return status;
}

static int usage(void) {
    if(ranlib) {
        print("Usage: ranlib [-DUt] [@file] [--] archive...\r\n"
              " Generate an archive index. -t changes only its timestamp.\r\n"
              " -D zero timestamp (default)   -U current time\r\n"
              " -h, -H, --help   -v, -V, --version\r\n");
        return 1;
    }
    print("Usage: ar [-]op[abifNPcsSvDUTuo] [pos|count] archive [files...]\r\n"
          " r replace  q append  m move  d delete  t list  x extract  p print\r\n"
          " r/m: a after pos, b/i before pos   d/x: N instance count\r\n"
          " s index  S omit index  c quiet create  v verbose  D deterministic\r\n"
          " U store dates   ru replace only newer files   xo restore dates\r\n"
          " T or --thin: external members   P: store and match full paths\r\n"
          " f: traditional System V member names (first 15 bytes)\r\n"
          " --target=elf64-x86-64: GNU archive for the native toolchain\r\n"
          " --target=pe-i386 or pe-x86-64: write Windows linker members with r, q or s\r\n"
          " @file: read arguments from a response file\r\n"
          " ar -M [script]   MRI librarian commands from a file or stdin\r\n");
    return 1;
}

/* Follow binutils ar.c ranlib_main: parse all options before opening
   archives, continue after individual failures and aggregate the status. */
static int ranlib_main(int argc) {
    int end=0,touch=0,use_clock=0,n=0,status=0;
    for(int i=0;i<argc;i++) {
        const char *arg=paths[i];
        if(end || *arg!='-' || !arg[1]) { paths[n++]=paths[i]; continue; }
        if(same(arg,"--")) { end=1; continue; }
        if(same(arg,"--help")) { usage(); return 0; }
        if(same(arg,"--version")) arg="-V";
        for(const char *p=arg+1;*p;p++) {
            if(*p=='D') use_clock=0;
            else if(*p=='U') use_clock=1;
            else if(*p=='t') touch=1;
            else if(*p=='h' || *p=='H') { usage(); return 0; }
            else if(*p=='v' || *p=='V') {
                print("KolibriOS64 ranlib (i386 ELF32, x86-64 ELF64, i386 and AMD64 COFF)\r\n");
                return 0;
            } else return usage();
        }
    }
    if(!n) return usage();
    real_dates=1; /* Only the map timestamp is subject to ranlib -D/-U. */
    for(int i=0;i<n;i++) {
        target=paths[i];
        status|=ranlib_archive(touch,use_clock);
    }
    return status;
}

int tool_main(const char *args) {
    int argc=split_args(args),i=0,quiet=0,indexed=1,force=0;
    char op=0,position=0;
    int numbered=0,mri=0,thin=0,dates=0,windows=0,elf64=0,short_names=0,have_options=0;
    unsigned occurrence=1;
    const char *anchor=0;
    ranlib=ar_is_ranlib();
    if(argc<0) return usage();
    argc=expand_args(argc);
    if(argc<0) return 1;
    if(!argc) return usage();
    if(ranlib) return ranlib_main(argc);
    if(same(paths[0],"--help")) { usage(); return 0; }
    if(same(paths[0],"--version")) { print("KolibriOS64 ar (i386 ELF32, x86-64 ELF64, i386 and AMD64 COFF)\r\n"); return 0; }
    while(i<argc && (!have_options || (paths[i][0]=='-' && paths[i][1]))) {
        const char *p=paths[i++];
        if(same(p,"--")) break;
        if(same(p,"--thin")) { thin=1; continue; }
        if(same(p,"--target") || (length(p)>=9 && equal((const byte *)p,(const byte *)"--target=",9))) {
            if(!p[8] && i==argc) return usage();
            const char *format=p[8]?p+9:paths[i++];
            if(same(format,"elf64-x86-64")) elf64=1;
            else if(same(format,"pe-x86-64") || same(format,"pe-i386")) windows=1;
            else return usage();
            if(elf64 && windows) return usage();
            continue;
        }
        have_options=1;
        if(*p=='-') p++;
        for(;*p;p++) {
            if(*p=='c') quiet=1;
            else if(*p=='v') verbose=1;
            else if(*p=='T') thin=1;
            else if(*p=='P') full_path=1;
            else if(*p=='f') short_names=1;
            else if(*p=='D') dates=-1;
            else if(*p=='U') dates=1;
            else if(*p=='u') newer_only=1;
            else if(*p=='o') preserve_dates=1;
            else if(*p=='s') force=1;
            else if(*p=='S') indexed=0;
            else if(*p=='M' && !mri) mri=1;
            else if(*p=='N' && !numbered) numbered=1;
            else if((*p=='a'||*p=='b'||*p=='i') && !position) position=*p;
            else if(!op && (*p=='r'||*p=='q'||*p=='m'||*p=='t'||*p=='p'||*p=='d'||*p=='x')) op=*p;
            else return usage();
        }
    }
    if(newer_only && (op!='r' || dates<0)) return error("u requires r without D",0);
    if(preserve_dates && op!='x') return error("o requires x",0);
    real_dates=dates>0 || newer_only;
    if(mri) {
        if(real_dates || windows || elf64 || short_names) return usage();
        if(op || force || !indexed || numbered || position || quiet || thin || full_path) return usage();
        if(i<argc && same(paths[i],"<")) {
            if(++i==argc) return usage();
        }
        if(i+1<argc) return usage();
        const char *script=i<argc?paths[i]:0;
        if(script && *script=='<') script++;
        return mri_run(script && !same(script,"-")?script:0);
    }
    if(!op && force) op='s';
    if(short_names) {
        if(full_path || thin || windows) return error("f requires a regular GNU archive without P",0);
        traditional_op=op;
    }
    if(windows && (thin || !indexed || (op!='r' && op!='q' && op!='s'))) return usage();
    if(!op || i>=argc || (!indexed && force) || (op=='s' && i+1!=argc)) return usage();
    if(position) {
        if((op!='m' && op!='r') || i+2>=argc) return usage();
        anchor=paths[i++];
        if(!full_path) anchor=base(anchor);
        if(!valid_member(anchor,length(anchor),1)) return error("invalid position",anchor);
    }
    if(numbered) {
        if((op!='x' && op!='d') || i+2>=argc) return usage();
        const char *p=paths[i++];
        occurrence=0;
        for(;*p;p++) {
            if(*p<'0' || *p>'9') return error("invalid occurrence",paths[i-1]);
            occurrence=occurrence*10+(*p-'0');
            if(occurrence>MAX_MEMBERS) return error("invalid occurrence",paths[i-1]);
        }
        if(!occurrence) return error("invalid occurrence",paths[i-1]);
    }
    target=paths[i++];
    const byte *file;
    unsigned size;
    int found=snapshot(target,&file,&size);
    if(found<0) return error("cannot read",target);
    if(found && !read_archive(target,file,size,members,names,&count,&ar_format))
        return error("invalid archive or missing member",target);
    if(elf64 && (ar_format.bsd || ar_format.windows)) return error("cannot change archive format",target);
    if(traditional_op) {
        if(ar_format.thin || ar_format.bsd || ar_format.windows)
            return error("f requires a regular GNU archive",target);
        for(unsigned j=0;j<count;j++) if(base(members[j].name)!=members[j].name)
            return error("f cannot shorten stored paths",members[j].name);
    }
    if(windows) {
        if(ar_format.thin || ar_format.bsd || ar_format.wide)
            return error("cannot change archive format",target);
        ar_format.windows=1;
    }
    if(op=='r' || op=='q') {
        if(count && ar_format.thin!=thin) return error("cannot change archive format",target);
        if(!count && thin!=ar_format.thin) ar_format=(Format){.thin=thin};
    }
    if(ar_format.thin && op=='x') return error("cannot extract from a thin archive",target);
    if(!found && op!='r' && op!='q') return error("cannot open",target);
    if(op=='r' || op=='q' || op=='m') {
        if(op=='m' && i==argc && !force) return 0;
        if(!found && !quiet) { print("ar: creating "); print(target); print("\r\n"); }
        if(update(i,argc,op,anchor,position=='a')) return 1;
        if(found && newer_only && !replaced && !force && indexed && !windows) return 0;
    } else {
        if(op!='s' && selected_members(i,argc,op,occurrence)) return 1;
        if(op!='d' && !force) return 0;
    }
    return rebuild(indexed,!found);
}
