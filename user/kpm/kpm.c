/* Native read-only port of contrib/other/kpm/{kpm.c,collection.cpp,utils.c}.
 * Preserve name-version-group output and the upstream collection format. */
#include "../common/net-console.h"

enum { LIST_PACKAGES=1, LIST_INSTALLED, VERIFY, INSTALL_ALL,
       MAX_PACKAGES=4096, MAX_XML=2*1024*1024, MAX_PATH=4096 };
static const char default_path[]="/KOLIBRIOS/KPM/PACKAGES.XML";
static char args[4096],fallback[MAX_PATH];
static unsigned char block[16384];

static int equal(const char *a,const char *b) {
    while (*a && *a==*b) { a++; b++; }
    return *a==*b;
}
static int space(char c) { return c==' ' || c=='\t' || c=='\r' || c=='\n'; }
static char *skip(char *s) { while (space(*s)) s++; return s; }
static int prefix(const char *p,const char *s) {
    while (*s) if (*p++!=*s++) return 0;
    return 1;
}
static int fold(int c) { return c>='A' && c<='Z'?c+32:c; }
static int matches(const char *s,const char *q) {
    if (!q) return 1;
    for (;*s;s++) {
        int j=0;
        while (q[j] && fold(s[j])==fold(q[j])) j++;
        if (!q[j]) return 1;
    }
    return 0;
}
static int digit(char c) {
    if (c>='0' && c<='9') return c-'0';
    if (fold(c)>='a' && fold(c)<='f') return fold(c)-'a'+10;
    return 99;
}
static int parse_number(const char *s,int base,unsigned *result) {
    unsigned value=0;
    if (!*s) return 0;
    while (*s) {
        unsigned d=digit(*s++);
        if (d>=(unsigned)base || value>(0xffffffffu-d)/base) return 0;
        value=value*base+d;
    }
    *result=value;
    return 1;
}

// Parse the attribute-based subset used by packages.xml in place. No DTD,
// external entities or unbounded recursion. Validate before emitting results.
typedef struct { char *name,*version,*group,*title,*file,*path,*size,*crc; } Package;
typedef struct { char *ptr; int n; } Word;
static Package *items;
static int count;
static Word xml_word(char **p) {
    char *s=*p;
    for (;;) {
        int c=**p;
        if (!(fold(c)>='a' && fold(c)<='z') && c!='_' && c!=':' &&
            !(*p>s && (c=='-' || c=='.' || (c>='0' && c<='9')))) break;
        ++*p;
    }
    return (Word){s,*p-s};
}
static int is(Word w,const char *s) {
    return length(s)==w.n && prefix(w.ptr,s);
}
static int same(Word a,Word b) {
    if (a.n!=b.n) return 0;
    for (int i=0;i<a.n;i++) if (a.ptr[i]!=b.ptr[i]) return 0;
    return 1;
}
static char *value(char **cursor) {
    char *p=*cursor,quote=*p;
    if (quote!='\'' && quote!='"') return 0;
    char *start=++p,*out=p;
    while (*p!=quote) {
        if ((unsigned char)*p<32 || *p==127 || *p=='<') return 0;
        if (*p!='&') { *out++=*p++; continue; }
        if (prefix(p,"&amp;")) { *out++='&'; p+=5; }
        else if (prefix(p,"&lt;")) { *out++='<'; p+=4; }
        else if (prefix(p,"&gt;")) { *out++='>'; p+=4; }
        else if (prefix(p,"&apos;")) { *out++='\''; p+=6; }
        else if (prefix(p,"&quot;")) { *out++='"'; p+=6; }
        else if (p[1]=='#') {
            p+=2;
            int hex=*p=='x';
            p+=hex;
            char *n=p;
            while (*p && *p!=';') p++;
            if (!*p) return 0;
            *p++=0;
            unsigned code;
            if (!parse_number(n,hex?16:10,&code) || code<32 || code>126) return 0;
            *out++=code;
        } else return 0;
    }
    *out=0;
    *cursor=p+1;
    return start;
}
static int valid_path(const char *s) {
    if (*s!='/' || length(s)>=MAX_PATH) return 0;
    while (*s) {
        const char *part=++s;
        while (*s && *s!='/') {
            if (*s=='\\' || *s==':') return 0;
            ++s;
        }
        if (s==part || (s-part==1 && part[0]=='.') ||
            (s-part==2 && part[0]=='.' && part[1]=='.')) return 0;
    }
    return 1;
}
static int valid(Package *p) {
    if (!p->name || !*p->name || !p->version || !*p->version ||
        !p->group || !*p->group || !p->file || !*p->file ||
        !p->title || length(p->name)>255 || length(p->version)>127 ||
        length(p->group)>255 || length(p->title)>1024) return 0;
    for (char *n=p->name;*n;n++) if (*n=='/' || *n=='\\' || *n==':') return 0;
    unsigned n;
    return (!p->path || valid_path(p->path)) && (!p->size || parse_number(p->size,10,&n)) &&
           (!p->crc || (length(p->crc)==8 && parse_number(p->crc,16,&n)));
}

static int collection(char *p) {
    Word stack[16],attributes[32];
    int depth=0,root=0;
    count=0;
    if (prefix(p,"\xef\xbb\xbf")) p+=3;
    for (;;) {
        p=skip(p);
        if (!*p) return root && !depth;
        if (*p!='<') {
            if (!depth) return 0;
            while (*p && *p!='<') p++;
            continue;
        }
        p++;
        if (prefix(p,"!--") || *p=='?') {
            int comment=*p=='!';
            p+=comment?3:1;
            while (*p && !prefix(p,comment?"-->":"?>")) p++;
            if (!*p) return 0;
            p+=comment?3:2;
            continue;
        }
        if (*p=='/') {
            p++;
            Word end=xml_word(&p);
            if (!depth || !same(stack[--depth],end)) return 0;
            p=skip(p);
            if (*p++!='>') return 0;
            if (depth==1 && is(end,"package") && !valid(&items[count-1])) return 0;
            continue;
        }
        Word tag=xml_word(&p);
        if (!tag.n || depth==16) return 0;
        if (!depth) {
            if (root || !is(tag,"collection")) return 0;
            root=1;
        }
        int pkg=depth==1 && is(tag,"package");
        if (pkg && count==MAX_PACKAGES) return 0;
        if (pkg) items[count++]=(Package){0};
        Package *x=count?&items[count-1]:0;
        int child=depth==2 && is(stack[1],"package");
        int desc=child && is(tag,"description"),rel=child && is(tag,"release");
        if ((desc && x->title) || (rel && x->file)) return 0;
        int n=0;
        for (;;) {
            char *prev=p;
            p=skip(p);
            if (*p=='>' || *p=='/') break;
            if (prev==p || n==32) return 0;
            Word attr=xml_word(&p);
            if (!attr.n) return 0;
            for (int i=0;i<n;i++) if (same(attributes[i],attr)) return 0;
            attributes[n++]=attr;
            p=skip(p);
            if (*p++!='=') return 0;
            p=skip(p);
            char *v=value(&p);
            if (!v) return 0;
            if (pkg) {
                if (is(attr,"name")) x->name=v;
                if (is(attr,"group")) x->group=v;
                if (is(attr,"version")) x->version=v;
            } else if (desc && is(attr,"title")) x->title=v;
            else if (rel) {
                if (is(attr,"file")) x->file=v;
                if (is(attr,"path")) x->path=v;
                if (is(attr,"size")) x->size=v;
                if (is(attr,"crc32")) x->crc=v;
            }
        }
        if ((desc && !x->title) || (rel && !x->file)) return 0;
        if (*p=='/') {
            if (pkg) return 0;
            p++;
        } else stack[depth++]=tag;
        if (*p++!='>') return 0;
    }
}

static int read_bytes(long fd,unsigned char *dst,unsigned n) {
    while (n) {
        long got=OS(5,fd,dst,n>16384?16384:n,0);
        if (got<=0) return 0;
        n-=got;
        dst+=got;
    }
    return 1;
}
static long file_length(long fd) {
    long size=OS(7,fd,0,2,0);
    return OS(7,fd,0,0,0)==0?size:-1;
}
static const char *load(const char *path) {
    long fd=OS(4,path,0,0,0);
    if (fd<0) return "Collection missing";
    long n=file_length(fd);
    const char *error="Invalid collection";
    if (n>MAX_XML) error="Collection too large";
    else if (n>0) {
        long mem=OS(13,57,MAX_PACKAGES*sizeof(Package)+n+1,0,0);
        if (mem<=0) error="Out of memory";
        else {
            items=(void*)mem;
            unsigned char *buf=(void*)(items+MAX_PACKAGES);
            buf[n]=0;
            if (!read_bytes(fd,buf,n)) error="Read failed";
            else if (length((char*)buf)==n && collection((char*)buf)) error=0;
        }
    }
    OS(6,fd,0,0,0);
    return error;
}

enum { INSTALLED, MISSING, WRONG_ABI, BAD_SIZE, BAD_CRC, IO_ERROR };
static unsigned little32(unsigned i) {
    return block[i]|(unsigned)block[i+1]<<8|(unsigned)block[i+2]<<16|(unsigned)block[i+3]<<24;
}
static int check(long fd,Package *pkg) {
    long size=file_length(fd);
    if (size<0) return IO_ERROR;
    if (size<24) return WRONG_ABI;
    if (!read_bytes(fd,block,24)) return IO_ERROR;
    unsigned header=little32(8),entry=little32(12);
    if (!prefix((char*)block,"K64APP01") || header!=((little32(16)&2)?40:24)
        || (little32(16)&~3u) || little32(20) || entry<header || entry>=size)
        return WRONG_ABI;
    unsigned expected=0;
    if (pkg->size) {
        parse_number(pkg->size,10,&expected);
        if (size!=expected) return BAD_SIZE;
    }
    if (pkg->crc) {
        parse_number(pkg->crc,16,&expected);
        unsigned crc=~0u;
        if (OS(7,fd,0,0,0)!=0) return IO_ERROR;
        while (size) {
            long n=size>(long)sizeof(block)?(long)sizeof(block):size;
            if (!read_bytes(fd,block,n)) return IO_ERROR;
            for (long i=0;i<n;i++) {
                crc^=block[i];
                for (int bit=0;bit<8;bit++) crc=(crc>>1)^(0xedb88320u&-(crc&1));
            }
            size-=n;
        }
        if (~crc!=expected) return BAD_CRC;
    }
    return INSTALLED;
}
static int verify(Package *pkg) {
    const char *path=pkg->path;
    if (!path) {
        text(text(text(fallback,"/PROGRAMS/"),pkg->name),".BIN");
        path=fallback;
    }
    long fd=OS(4,path,0,0,0);
    if (fd<0) return MISSING;
    int status=check(fd,pkg);
    OS(6,fd,0,0,0);
    return status;
}

static int report(int action,const char *path,const char *query) {
    const char *err=load(path);
    if (err) { write(err); write("\n"); return 1; }
    write(action==LIST_PACKAGES?"available packages:\n\n":
          action==LIST_INSTALLED?"installed packages:\n\n":"package verification:\n\n");
    unsigned shown=0,failed=0;
    for (int i=0;i<count;i++) {
        Package *pkg=&items[i];
        if (!matches(pkg->name,query) && !matches(pkg->group,query) &&
            !matches(pkg->title,query)) continue;
        int status=action==LIST_PACKAGES?INSTALLED:verify(pkg);
        if (action==LIST_INSTALLED && status!=INSTALLED) continue;
        if (status!=INSTALLED) failed++;
        shown++;
        char *out=launch;
        if (action==VERIFY)
            out=text(out,status==INSTALLED?"OK ":status==MISSING?"MISSING ":
                status==WRONG_ABI?"NOT-K64 ":status==BAD_SIZE?"SIZE ":
                status==BAD_CRC?"CRC32 ":"IO ");
        out=text(out,pkg->name);
        *out++='-';
        out=text(out,pkg->version);
        *out++='-';
        out=text(out,pkg->group);
        if (query) out=text(text(out,"  "),pkg->title);
        text(out,"\n");
        if (!write(launch)) return 1;
    }
    char *out=number(text(line,"Packages "),shown);
    if (action==VERIFY) out=number(text(out,", failed "),failed);
    text(out,"\n");
    write(line);
    return failed!=0;
}

static int usage(int result) {
    write("Usage: kpm [option] [packages.xml] [--filter text]\n"
          "  --list-packages   show available packages\n"
          "  --list-installed  show verified native applications\n"
          "  --verify          check paths, headers and optional size/CRC32\n"
          "  --install-all     unavailable in read-only mode\n"
          "  --filter text     match name, group or description\n");
    return result;
}
int kpm_main(const char *cmd) {
    if (!cmd) cmd="";
    if (OS(SYS_CONSOLE,CON_INFO,0,0,0)!=CON_ATTACHED) {
        char *out=text(launch,"--exec /PROGRAMS/KPM.BIN ");
        if (length(cmd)>=(int)sizeof(launch)-(out-launch)) return 1;
        text(out,cmd);
        return OS(SYS_PROCESS,SPAWN_CHECKED,"/PROGRAMS/TERM.BIN",launch,0)<0;
    }
    if (length(cmd)>=(int)sizeof(args)) return usage(1);
    text(args,cmd);
    int action=0,filter=0;
    char *path=0,*query=0,*p=skip(args);
    while (*p) {
        int quoted=*p=='"';
        p+=quoted;
        char *token=p;
        while (*p && (quoted?*p!='"':!space(*p))) p++;
        if (p==token || (quoted && (!*p || (p[1] && !space(p[1]))))) return usage(1);
        if (*p) *p++=0;
        p=skip(p);
        if (filter) { query=token; filter=0; continue; }
        if (*token!='-') {
            if (path) return usage(1);
            path=token;
            continue;
        }
        token++;
        if (*token=='-') token++;
        if (equal(token,"help")) return usage(0);
        if (equal(token,"filter") && !query) { filter=1; continue; }
        if (action) return usage(1);
        if (equal(token,"list-packages")) action=LIST_PACKAGES;
        else if (equal(token,"list-installed")) action=LIST_INSTALLED;
        else if (equal(token,"verify")) action=VERIFY;
        else if (equal(token,"install-all") || equal(token,"install")) action=INSTALL_ALL;
        else return usage(1);
    }
    if (filter || !action) return usage(filter!=0 || path || query);
    if (action==INSTALL_ALL) {
        write("Read-only mode. No packages installed.\n");
        return 1;
    }
    return report(action,path?path:default_path,query);
}
