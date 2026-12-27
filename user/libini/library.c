// SPDX-License-Identifier: LGPL-2.1-or-later
// Native port of Libs-Dev libini.asm and libini_p.asm, mike.dld 2006-2008.
#include "libini.h"
#include "shortcuts.h"
extern long native_call(long,long,long,long,long);
#define OS(n,a,b,c,d) native_call(n,(long)(a),(long)(b),(long)(c),(long)(d))
int lib_init(void) { return 0; }
int version(void) { return 0x80009; }
enum { LINE=4096 };
typedef struct {
    int fd,at,end;
    long pos,begin;
    char block[1024],line[LINE];
    int nl,last;
    unsigned line_bytes;
} File;
static unsigned len(const char *s) {
    unsigned n=0;
    while(s[n]) n++;
    return n;
}
static int ini_equal(const char *a,const char *b) {
    while(*a && *a==*b) { a++; b++; }
    return *a==*b;
}
static int space(int c) { return c==' ' || c=='\t'; }
static char *trim(char *p) {
    while(space(*p)) p++;
    char *q=p+len(p);
    while(q>p && space(q[-1])) *--q=0;
    return p;
}
static int peek(File *f) {
    if(f->at==f->end) {
        f->at=0;
        f->end=OS(5,f->fd,f->block,sizeof(f->block),0);
        if(f->end<=0) return f->end<0?-2:-1;
    }
    return (unsigned char)f->block[f->at];
}
// Retain physical positions for updates. Never rewrite a truncated line.
static int line(File *f) {
    f->begin=f->pos;
    unsigned n=0;
    for(;;) {
        int c=peek(f);
        if(!c || c==-2) return -1;
        if(c<0) break;
        f->pos++; f->at++;
        if(c=='\r' || c=='\n') {
            if(c=='\r') {
                int next=peek(f);
                if(next==-2) return -1;
                if(next=='\n') { f->at++; f->pos++; c=2; }
            }
            if(!f->nl) f->nl=c;
            break;
        }
        if(n==LINE-1) return -1;
        f->line[n++]=c;
    }
    f->line[n]=0;
    f->line_bytes=n;
    return f->pos!=f->begin;
}
typedef struct {
    const char *path,*section,*key;
    Section each_section;
    Key each_key;
    long start,end;
    int found,matched;
    char *value;
} Query;
static int scan(File *f,Query *q) {
    int status;
    while((status=line(f))>0) {
        char *base=f->line;
        if(!f->begin && (unsigned char)base[0]==239 && (unsigned char)base[1]==187 &&
           (unsigned char)base[2]==191) { base+=3; f->begin=3; }
        char *p=trim(base);
        if(!*p || *p==';' || *p=='#') continue;
        if(*p=='[') {
            char *e=++p;
            while(*e && *e!=']') e++;
            if(!*e) continue;
            *e=0; p=trim(p);
            if(q->found) { q->end=f->begin; return 0; }
            if(q->each_section) {
                if(!q->each_section(q->path,p)) return 0;
            } else if(ini_equal(p,q->section)) {
                q->start=f->begin; q->found=1;
            }
        } else if(q->found && (q->key || q->each_key)) {
            char *e=p;
            while(*e && *e!='=') e++;
            if(!*e) continue;
            *e++=0; p=trim(p);
            char *value=trim(e);
            if(!*p) continue;
            if(q->each_key) {
                if(!q->each_key(q->path,q->section,p,value)) return 0;
            } else if(ini_equal(q->key,p)) {
                q->matched=1; q->value=value;
                q->start=f->begin+(value-base);
                q->end=q->start+len(value);
                return 0;
            }
        }
    }
    q->end=f->pos;
    return status;
}
static int read_query(Query *q,char *buf,unsigned size) {
    if(!q->path || (!q->each_section && !q->section)) return -1;
    File f;
    f.fd=OS(4,q->path,0,0,0);
    if(f.fd<0) return -1;
    f.at=f.end=f.pos=f.nl=0;
    int rc=scan(&f,q);
    OS(6,f.fd,0,0,0);
    if(rc<0 || (q->section && !q->found)) return -1;
    if(buf) {
        // Like libini._.low.read_value, a short buffer still reports success
        // for an existing key. Trim blanks at the new end of the prefix.
        if(!q->matched || !size) return -1;
        unsigned i=0;
        while(i+1<size && q->value[i]) { buf[i]=q->value[i]; i++; }
        while(i && space(buf[i-1])) i--;
        buf[i]=0;
    }
    return 0;
}
int ini_enum_sections(const char *path,Section cb) {
    Query q={.path=path,.each_section=cb};
    return cb?read_query(&q,0,0):-1;
}
int ini_enum_keys(const char *path,const char *section,Key cb) {
    Query q={.path=path,.section=section,.each_key=cb};
    return cb?read_query(&q,0,0):-1;
}
int ini_get_str(const char *path,const char *section,const char *key,char *buf,unsigned size,const char *def) {
    if(!buf || !size) return -1;
    Query q={.path=path,.section=section,.key=key};
    if(!read_query(&q,buf,size)) return 0;
    unsigned i=0;
    if(def) while(i+1<size && def[i]) { buf[i]=def[i]; i++; }
    buf[i]=0;
    return -1;
}

static int write_part(const char *p,long n) { return !n || OS(11,7,p,n,0)>=0; }
static int copy(File *f,long start,long end) {
    if(start==end) return 1;
    if(OS(7,f->fd,start,0,0)!=start) return 0;
    while(start<end) {
        long n=end-start;
        if(n>(long)sizeof(f->block)) n=sizeof(f->block);
        long r=OS(5,f->fd,f->block,n,0);
        if(r<=0 || !write_part(f->block,r)) return 0;
        f->last=f->block[r-1];
        start+=r;
    }
    return 1;
}
static int name_ok(const char *s,char delim) {
    if(!s) return 0;
    unsigned n=len(s);
    if(!n || n>LINE-4 || space(*s) || space(s[n-1])) return 0;
    for(;*s;s++) if(*s==delim || *s=='\r' || *s=='\n') return 0;
    return 1;
}
// Stage a byte-exact splice, keeping comments, unrelated sections and EOLs.
static int update(Query *q,const char *value,unsigned n) {
    if(!q->path || !q->section) return -1;
    File f;
    f.fd=OS(4,q->path,0,0,0);
    f.at=f.end=f.pos=f.nl=0;
    int result=-1;
    long size=0;
    if(f.fd>=0) {
        size=OS(7,f.fd,0,2,0);
        if(size<0 || OS(7,f.fd,0,0,0)!=0 || scan(&f,q)<0) goto close;
    } else if(f.fd!=-3 || !value) return -1;
    if(!value && !q->found) { result=1; goto close; }
    if(q->matched && f.line_bytes-(q->end-q->start)+n>=LINE) goto close;
    if(value && !q->matched) q->start=q->end;
    if(q->start>q->end || q->end>size) goto close;
    if(OS(11,6,q->path,0,0)<0) goto close;
    if(!copy(&f,0,q->start)) goto abort;
    if(value && q->matched) {
        if(!write_part(value,n)) goto abort;
    } else if(value) {
        const char *nl=f.nl=='\n'?"\n":f.nl=='\r'?"\r":"\r\n";
        unsigned m=len(nl);
        if(q->start && q->start==size && f.last!='\n' &&
           f.last!='\r' && !write_part(nl,m)) goto abort;
        if(!q->found && (!write_part("[",1) || !write_part(q->section,len(q->section)) ||
            !write_part("]",1) || !write_part(nl,m))) goto abort;
        if(!write_part(q->key,len(q->key)) || !write_part("=",1) || !write_part(value,n) || !write_part(nl,m)) goto abort;
    }
    if(!copy(&f,q->end,size)) goto abort;
    if(f.fd>=0) { OS(6,f.fd,0,0,0); f.fd=-1; }
    if(OS(11,8,0,0,0)>=0) return 0;
abort:
    OS(11,9,0,0,0);
close:
    if(f.fd>=0) OS(6,f.fd,0,0,0);
    return result;
}
int ini_del_section(const char *path,const char *section) {
    Query q={.path=path,.section=section};
    return update(&q,0,0);
}
int ini_set_str(const char *path,const char *section,const char *key,const char *text,unsigned n) {
    if(!name_ok(section,']') || !name_ok(key,'=') || *key=='[' || *key=='#' || *key==';' ||
       n>=LINE || n+len(key)+1>=LINE || !text) return -1;
    for(unsigned i=0;i<n;i++) if(!text[i] || text[i]=='\r' || text[i]=='\n') return -1;
    Query q={.path=path,.section=section,.key=key};
    return update(&q,text,n);
}

#include "numbers.h"
int ini_get_int(const char *path,const char *sec,const char *key,int def) {
    char buf[64];
    const char *p=buf;
    int n;
    return !ini_get_str(path,sec,key,buf,sizeof(buf),0) && number(&p,&n)?n:def;
}
int ini_get_color(const char *path,const char *sec,const char *key,int def) {
    char buf[64]; int c;
    return !ini_get_str(path,sec,key,buf,sizeof(buf),0) && rgb(buf,&c)?c:def;
}
int ini_set_int(const char *path,const char *sec,const char *key,int n) {
    char s[16];
    return ini_set_str(path,sec,key,s,format_number(s,n)-s);
}
int ini_set_color(const char *path,const char *sec,const char *key,int n) {
    char s[16];
    return ini_set_str(path,sec,key,s,format_rgb(s,n)-s);
}
static int consume(const char **p,const char *token) {
    const char *s=*p;
    while(*token) if((*s++|32)!=(*token++|32)) return 0;
    *p=s;
    return 1;
}
// libini._.ascii_to_scan searches unshifted keys first, then Shift, without
// adding implicit modifier flags. The native desktop installs KEYMAP.KEY
// under /SETTINGS. Minimal volumes can still use the kernel layout.
static int read_keymap(const char *path,unsigned char map[256]) {
    int fd=OS(4,path,0,0,0);
    if(fd<0) return 0;
    unsigned pos=0;
    while(pos<256) {
        long n=OS(5,fd,map+pos,256-pos,0);
        if(n<=0) break;
        pos+=n;
    }
    OS(6,fd,0,0,0);
    return pos==256;
}
static int ascii_to_scan(unsigned char key) {
    unsigned char map[256];
    if(!read_keymap("/SYS/KEYMAP.KEY",map) && !read_keymap("/SETTINGS/KEYMAP.KEY",map)) {
        enum { SYS_SYSTEM=13, KEYBOARD_MAP=101, GET=0, NORMAL=1, SHIFT=2 };
        if(OS(SYS_SYSTEM,KEYBOARD_MAP,GET,NORMAL,map)<0 ||
           OS(SYS_SYSTEM,KEYBOARD_MAP,GET,SHIFT,map+128)<0) return -1;
    }
    for(unsigned plane=0;plane<256;plane+=128)
        for(int i=1;i<=0x36;i++)
            if(map[plane+i]==key) return i;
    return -1;
}
static int scan_code(const char *s) {
    if(!*s) return 0;
    for(unsigned i=0;i<sizeof(keys)/sizeof(keys[0]);i++) {
        const char *p=s;
        if(consume(&p,keys[i].name) && !*p) return keys[i].code;
    }
    if((*s|32)=='f' && s[1]) {
        s++;
        unsigned n;
        if(!decimal(&s,&n,24) || *s || !n) return -1;
        return n+(n<=10?0x3a:0x4c);
    }
    return s[1]?-1:ascii_to_scan((unsigned char)*s);
}
// Original modifier nibbles for syscall 66.4. 1=either side, 2=both,
// 3=left, 4=right. Repeating a concrete side leaves it unchanged.
int ini_get_shortcut(const char *path,const char *sec,const char *key,int def,unsigned *mods) {
    char buf[64];
    if(ini_get_str(path,sec,key,buf,sizeof(buf),0) || !*buf) return def;
    const char *p=buf;
    unsigned flags=0;
    while(*p) {
        if(*p=='+') { p++; continue; }
        const char *begin=p;
        unsigned side=consume(&p,"L")?3:consume(&p,"R")?4:1;
        unsigned shift;
        if(consume(&p,"Ctrl")) shift=4;
        else if(consume(&p,"Shift")) shift=0;
        else if(consume(&p,"Alt")) shift=8;
        else { p=begin; break; }
        unsigned old=(flags>>shift)&15;
        if(old && (side==1 || old!=side)) side=2;
        flags=(flags&~(15u<<shift))|(side<<shift);
    }
    int scan=scan_code(p);
    if(scan<0) return def;
    if(mods) *mods=flags;
    return scan;
}
