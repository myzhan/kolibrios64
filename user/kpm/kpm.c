/* Native read-only port of contrib/other/kpm/{kpm.c,collection.cpp,utils.c}.
 * Preserve name-version-group output and the upstream collection format. */
#include "../common/net-console.h"

#include "catalog.h"
#include "package.h"
#include "getopt.h"
#include "options.h"

enum { LIST_PACKAGES=OPTION_LIST_PACKAGES, LIST_INSTALLED=OPTION_LIST_INSTALLED,
       INSTALL_ALL=OPTION_INSTALL_ALL, VERIFY=OPTION_INSTALL_ALL+1,
       MAX_PACKAGES=4096, MAX_XML=2*1024*1024, MAX_PATH=4096,
       MAX_HEAP=32*1024*1024 };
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
static const char *catalog_error;
static unsigned char *arena;
static size_t used, capacity;

// SYSTEM_HEAP_RESIZE keeps the base fixed. Grow on demand so a small
// catalog needs only a few pages and all borrowed XML values remain valid.
void *catalog_alloc(size_t bytes) {
    if (bytes>MAX_HEAP-used) goto fail;
    size_t end=used+((bytes+7)&~(size_t)7);
    if (end>capacity) {
        size_t target=(end+65535)&~(size_t)65535;
        long base=OS(SYS_SYSTEM,57,target,0,0);
        if (base<=0 || (arena && arena!=(unsigned char *)base)) goto fail;
        arena=(unsigned char *)base;
        capacity=target;
    }
    void *p=arena+used;
    used=end;
    return p;
fail:
    catalog_error="Out of memory";
    return NULL;
}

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
static int valid(package_t *p) {
    if (!p->name || !*p->name || !p->version || !*p->version ||
        !p->group || !*p->group || !p->filename || !*p->filename ||
        !p->description || length(p->name)>255 || length(p->version)>127 ||
        length(p->group)>255 || length(p->description)>1024) return 0;
    for (char *n=p->name;*n;n++) if (*n=='/' || *n=='\\' || *n==':') return 0;
    unsigned n;
    return (!p->path || valid_path(p->path)) && (!p->size || parse_number(p->size,10,&n)) &&
           (!p->crc || (length(p->crc)==8 && parse_number(p->crc,16,&n)));
}

// build_server_list from upstream utils.c validates the entire result
// before any output or payload access.
#include "server.h"

static XmlElement *collection(char *p) {
    XmlElement *stack[16], **tail[16], *root=NULL;
    XmlAttr attributes[32];
    int depth=0,count=0;
    if (prefix(p,"\xef\xbb\xbf")) p+=3;
    for (;;) {
        p=skip(p);
        if (!*p) return depth ? NULL : root;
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
            if (!depth || !same(stack[--depth]->name,end)) return 0;
            p=skip(p);
            if (*p++!='>') return 0;
            continue;
        }
        Word tag=xml_word(&p);
        if (!tag.n || depth==16) return 0;
        if (!depth && (root || !is(tag,"collection"))) return 0;
        if (depth==1 && is(tag,"package") && ++count>MAX_PACKAGES) return 0;
        int n=0;
        for (;;) {
            char *prev=p;
            p=skip(p);
            if (*p=='>' || *p=='/') break;
            if (prev==p || n==32) return 0;
            Word attr=xml_word(&p);
            if (!attr.n) return 0;
            for (int i=0;i<n;i++) if (same(attributes[i].name,attr)) return 0;
            p=skip(p);
            if (*p++!='=') return 0;
            p=skip(p);
            char *v=value(&p);
            if (!v) return 0;
            attributes[n++]=(XmlAttr){attr,v};
        }
        XmlElement *node=catalog_alloc(sizeof(*node)+n*sizeof(XmlAttr));
        if (!node) return NULL;
        XmlAttr *fields=(XmlAttr *)(node+1);
        __builtin_memcpy(fields,attributes,n*sizeof(*fields));
        *node=(XmlElement){.name=tag,.attrs=fields,.n=n};
        if (depth) {
            *tail[depth-1]=node;
            tail[depth-1]=&node->next;
        } else root=node;
        if (*p=='/') ++p;
        else {
            stack[depth]=node;
            tail[depth++]=&node->first;
        }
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
XmlElement *kpm_read_catalog(const char *path) {
    long fd=OS(4,path,0,0,0);
    if (fd<0) { catalog_error="Collection missing"; return NULL; }
    long n=file_length(fd);
    catalog_error="Invalid collection";
    unsigned char *buf=NULL;
    if (n>MAX_XML) catalog_error="Collection too large";
    else if (n>0 && (buf=catalog_alloc(n+1))) {
        buf[n]=0;
        if (!read_bytes(fd,buf,n)) {
            catalog_error="Read failed";
            buf=NULL;
        }
    }
    OS(6,fd,0,0,0);
    if (!buf || length((char*)buf)!=n) return NULL;
    return collection((char*)buf);
}

enum { INSTALLED, MISSING, WRONG_ABI, BAD_SIZE, BAD_CRC, IO_ERROR };
static unsigned little32(unsigned i) {
    return block[i]|(unsigned)block[i+1]<<8|(unsigned)block[i+2]<<16|(unsigned)block[i+3]<<24;
}
static int check(long fd,package_t *pkg) {
    long size=file_length(fd);
    if (size<0) return IO_ERROR;
    if (size<24) return WRONG_ABI;
    if (!read_bytes(fd,block,24)) return IO_ERROR;
    // Keep extended layouts in sync with user/common/process.inc. The
    // loader alone resolves and checks individual dependency records.
    enum { LONG_ARGS=1, IMPORTS=2, SEGMENTS=4, STACK=8 };
    unsigned header=little32(8),entry=little32(12),flags=little32(16);
    unsigned required=(flags&SEGMENTS)?48:(flags&(IMPORTS|STACK))?40:24;
    if (!prefix((char*)block,"K64APP01") || header!=required ||
        (flags&~(LONG_ARGS|IMPORTS|SEGMENTS|STACK)) || little32(20) ||
        entry<header || entry>=size) return WRONG_ABI;
    if (header>24) {
        if (!read_bytes(fd,block+24,header-24)) return IO_ERROR;
        if (!(flags&IMPORTS) && (little32(24)|little32(28)|little32(32)))
            return WRONG_ABI;
        unsigned stack=little32(36);
        if ((flags&STACK) ? (!stack || (stack&4095) || stack>(128u<<20)) : stack!=0)
            return WRONG_ABI;
    }
    if (flags&SEGMENTS) {
        unsigned rx=little32(40),rw=little32(44);
        if ((rx&4095) || entry>=rx || rx>size || size-rx>rw || rw>(256u<<20))
            return WRONG_ABI;
    }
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
static int verify(package_t *pkg) {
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
    LIST_HEAD(server_list);
    if (build_server_list(&server_list,path)<0) {
        write(catalog_error); write("\n"); return 1;
    }
    write(action==LIST_PACKAGES?"available packages:\n\n":
          action==LIST_INSTALLED?"installed packages:\n\n":"package verification:\n\n");
    unsigned shown=0,failed=0;
    list_t *pos;
    list_for_each(pos,&server_list) {
        package_t *pkg=list_entry(pos,package_t,list);
        if (!matches(pkg->name,query) && !matches(pkg->group,query) &&
            !matches(pkg->description,query)) continue;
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
        if (query) out=text(text(out,"  "),pkg->description);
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
        if (equal(token,"verify")) action=VERIFY;
        else if (equal(token,"install")) action=INSTALL_ALL;
        else {
            const struct option *opt=longopts;
            while (opt->name && !equal(token,opt->name)) ++opt;
            if (!opt->name) return usage(1);
            action=opt->val;
        }
    }
    if (filter || !action) return usage(filter!=0 || path || query);
    if (action==INSTALL_ALL) {
        write("Read-only mode. No packages installed.\n");
        return 1;
    }
    int result=report(action,path?path:default_path,query);
    if (arena) OS(SYS_SYSTEM,57,0,0,0);
    return result;
}
