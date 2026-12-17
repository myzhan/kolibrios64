// SPDX-License-Identifier: LGPL-2.1-or-later
// Libs-Dev, copyright (c) mike.dld 2006-2008.
// Native port of programs/develop/libraries/libs-dev/libio/{libio,libio_p}.asm.
#include "libio.h"
typedef unsigned char Byte;
typedef unsigned long U64;
typedef struct { long status; U64 count; } Reply;
extern Reply native_call(long,long,long,long,long,long);
#define PROCESS(op,arg) native_call(10,op,(long)(arg),0,0,0).status
#define MUTATE(op,path,buf,n,pos) native_call(11,op,(long)(path),(long)(buf),n,pos)
enum { PATH_LIMIT=4096, MASK_LIMIT=1024 };
struct LibFile {
    long position;
    unsigned mode;
    char path[PATH_LIMIT];
};
typedef struct {
    unsigned header[8];  // The kernel's 70.1-compatible directory record.
    FileInfo info;
    unsigned attrs;
    U64 index;
    char path[PATH_LIMIT];
    Byte mask[MASK_LIMIT];
} Search;
_Static_assert(sizeof(FileInfo)==304 && __builtin_offsetof(Search,info)==32,"native BDFE layout");
int lib_init(void) { return 0; }
unsigned version(void) { return 0x00040004; }
static void *allocate(unsigned size) {
    long ptr=PROCESS(48,size);
    return ptr>0?(void*)ptr:0;
}
static int copy_name(char *dst,const char *s,unsigned limit) {
    if(s && *s) for(unsigned i=0;i<limit;i++) if(!(dst[i]=s[i])) return 1;
    return 0;
}

// libio_p.asm match_wildcard. Preserve case, '?' and bracket syntax,
// including initial ']', [^...] and ranges. A single backtracking cursor
// replaces recursion through every '*' and bounds malformed set scans.
static int one(const Byte **cursor,Byte ch) {
    const Byte *p=*cursor;
    if(*p!='[') {
        if(*p!=ch && *p!='?') return 0;
        *cursor=p+1;
        return 1;
    }
    p++;
    int negate=*p=='^',matched=0;
    p+=negate;
    const Byte *begin=p;
    for(;*p && (p==begin || *p!=']');p++) {
        if(*p=='-' && p>begin && p[1]!=']' && p[1]>p[-1]) {
            if(p[-1]<=ch && ch<=p[1]) matched=1;
            p++;
        } else if(ch==*p) matched=1;
    }
    if(!*p || matched==negate) return 0;
    *cursor=p+1;
    return 1;
}
static int match_wildcard(const Byte *s,const Byte *mask) {
    const Byte *restart=0,*last=0;
    while(*s) {
        if(*mask=='*') { restart=++mask; last=s; }
        else if(one(&mask,*s)) s++;
        else if(restart) { mask=restart; s=++last; }
        else return 0;
    }
    while(*mask=='*') mask++;
    return !*mask;
}
static FileInfo *find(Search *s) {
    for(;;) {
        Reply r=MUTATE(33,s->path,s,1,s->index);
        if(r.status<0 || r.count!=1 || s->header[1]!=1) return 0;
        s->index++;
        // Ordinary files on native FAT32 may have no DOS flags at all.
        if((s->attrs==FA_ANY || (s->info.attributes&s->attrs)) &&
           match_wildcard((const Byte*)s->info.name,s->mask)) return &s->info;
        if(s->index>=s->header[2]) return 0;
    }
}
FileInfo *file_find_first(const char *dir,const char *pattern,unsigned attrs) {
    Search *s=allocate(sizeof(*s));
    if(!s) return 0;
    s->index=0;
    s->attrs=attrs&FA_ANY;
    if(copy_name(s->path,dir,PATH_LIMIT) && copy_name((char*)s->mask,pattern,MASK_LIMIT) && find(s))
        return &s->info;
    PROCESS(49,s);
    return 0;
}
static Search *search_from(FileInfo *result) {
    return (Search*)((Byte*)result-__builtin_offsetof(Search,info));
}
FileInfo *file_find_next(FileInfo *result) {
    if(!result) return 0;
    Search *s=search_from(result);
    return s->index<s->header[2]?find(s):0;
}
int file_find_close(FileInfo *result) {
    return result && !PROCESS(49,search_from(result))?0:-1;
}

static long info(const char *path,FileInfo *data) {
    if(!path || !*path) return -1;
    return MUTATE(34,path,data,40,0).status;
}
long file_size(const char *path) {
    FileInfo data;
    return !info(path,&data) && data.size<=__LONG_MAX__?(long)data.size:-1;
}
LibFile *file_open(const char *path,unsigned mode) {
    if(!(mode&(IO_READ|IO_WRITE))) return 0;
    LibFile *f=allocate(sizeof(*f));
    if(!f) return 0;
    if(!copy_name(f->path,path,PATH_LIMIT)) goto fail;
    FileInfo data;
    long status=info(f->path,&data);
    if(status==-3 && (mode&IO_CREATE)) {
        // Exclusive creation never truncates an existing file.
        if(MUTATE(5,f->path,0,0,0).status) goto fail;
        status=info(f->path,&data);
    }
    if(status || (data.attributes&(FA_FOLDER|FA_LABEL))) goto fail;
    f->mode=mode;
    f->position=0;
    return f;
fail:
    PROCESS(49,f);
    return 0;
}
static long transfer(LibFile *f,const void *p,long n,unsigned mode) {
    if(!f || !(f->mode&mode) || n<0 || n>__LONG_MAX__-f->position || (n && !p)) return -1;
    if(!n) return 0;
    Reply r=MUTATE(mode==IO_READ?31:18,f->path,p,n,f->position);
    // Disk full can commit a prefix. The cursor follows only that prefix.
    if(r.count>(U64)n || (r.status<0 && !(r.status==-2 && mode==IO_WRITE && r.count))) return -1;
    f->position+=r.count;
    return r.count;
}
long file_read(LibFile *f,void *p,long n) { return transfer(f,p,n,IO_READ); }
long file_write(LibFile *f,const void *p,long n) { return transfer(f,p,n,IO_WRITE); }
long file_tell(LibFile *f) { return f?f->position:-1; }
int file_seek(LibFile *f,long offset,unsigned origin) {
    if(!f || origin>IO_SEEK_END) return -1;
    long end=file_size(f->path),target;
    if(end<0) return -1;
    if(origin==IO_SEEK_END) {
        if(__builtin_sub_overflow(end,offset,&target)) return -1;
    } else if(__builtin_add_overflow(origin==IO_SEEK_CUR?f->position:0,offset,&target)) return -1;
    f->position=target<0?0:target;
    return 0;
}
int file_iseof(LibFile *f) {
    long n=f?file_size(f->path):-1;
    return n<0?-1:f->position>=n;
}
int file_truncate(LibFile *f) {
    if(!f || !(f->mode&IO_WRITE)) return -1;
    return MUTATE(17,f->path,f->position,0,0).status?-1:0;
}
int file_seteof(LibFile *f) { return file_truncate(f); }
int file_close(LibFile *f) { return f && !PROCESS(49,f)?0:-1; }
