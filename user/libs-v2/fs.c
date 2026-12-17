// Port of programs/develop/libraries/libs_v2/fs.c (Pavel Yakovlev, 2015).
// The native kernel supplies BDFE conversion, KPACK and cooperative tree
// mutations. No int 40h register returns or 32-bit pointer arithmetic.
#include "fs.h"
#include "dirent.h"

typedef struct { long status; U64 count; } Reply;
extern Reply native_call(long,long,long,long,long,long);
extern U64 fs_generation(void);
extern long fs_mutate(long,const char*,const char*,U64);
#define CALL(n,a,b,c,d,e) native_call(n,a,(long)(b),(long)(c),(long)(d),(long)(e))
#define OS(n,a,b,c,d) CALL(n,a,b,c,d,0).status
enum { PATH_CAP=4096, VOLUME=8, DIRECTORY=16, BATCH=8 };
static void *allocate(U64 n) {
    long addr=OS(10,48,n,0,0);
    return addr>0?(void*)addr:0;
}
void fs_free(void *p) {
    if(p) OS(10,49,p,0,0);
}
static int volume_path(const char *s) {
    return s[0]>='0' && s[0]<='9' && s[1]==':' && s[2]=='/';
}
static int full_path(const char *path,char *out) {
    unsigned i=0;
    if(!path || (!volume_path(path) && *path!='/' && !(path[0]=='.' && path[1]=='/'))) {
        long n=OS(10,31,out,PATH_CAP,0);
        if(n<=0 || n>=PATH_CAP) return -1;
        i=n;
        while(i && out[i-1]!='/') i--;
        if(!path && i>(volume_path(out)?3:1)) i--;
    }
    if(path) while(*path) {
        if(i==PATH_CAP-1) return -1;
        out[i++]=*path++;
    }
    out[i]=0;
    return i;
}
char *fs_get_full_path(const char *path) {
    char *out=allocate(PATH_CAP);
    if(out && full_path(path,out)<0) { fs_free(out); return 0; }
    return out;
}
static long count_entries(const char *path) {
    Folder header;
    return OS(11,33,path,&header,0)<0?-1L:(long)header.total;
}
long fs_get_entries_count(const char *path) {
    char *p=fs_get_full_path(path);
    long n=p?count_entries(p):-1;
    fs_free(p);
    return n;
}
Folder *fs_get_dir_info(const char *path) {
    char *p=fs_get_full_path(path);
    if(!p) return 0;
    // The kernel already filters . and .., including on volume roots.
    long n=count_entries(p);
    Folder *folder=n<0?0:allocate(sizeof(Folder)+sizeof(Entry)*n);
    if(folder && (OS(11,33,p,folder,n)<0 || folder->copied!=n || folder->total!=n)) {
        fs_free(folder);
        folder=0;
    }
    fs_free(p);
    return folder;
}
Entry *fs_get_dir_position(Folder *folder,unsigned i) {
    return folder && i<folder->copied?folder->entries+i:0;
}
char *fs_get_file_name(Entry *record) {
    return record?record->name:0;
}
static int metadata(const char *path,Entry *e) {
    return OS(11,34,path,e,40)==0;
}
// LOOP_SIZE in the 32-bit library reset the shared accumulator on descent.
// Keep independent subtotals, resume parents by index and never retain an
// open handle across descents. One batch is shared across all depths.
typedef struct { unsigned length,index; U64 bytes; Counts counts; } Frame;
typedef struct { char path[PATH_CAP]; Dirent batch[BATCH]; Frame frames[PATH_CAP/2+1]; } Walk;
// Notify in source order, before descent (libs_v2 copy_loop). The kernel
// publishes the whole tree at commit, so these are previews, not receipts.
typedef struct {
    Progress notify;
    unsigned prefix;
    char target[PATH_CAP];
} Preview;
static long traverse(Walk *w,const char *path,Counts *result,Report report,Preview *preview) {
    int len=full_path(path,w->path);
    Entry info;
    if(len<=0 || !metadata(w->path,&info)) return -1;
    // BDFE marks a volume root with bit 3 and exposes its capacity as
    // size. DU needs the sum of file lengths below that root.
    if(!(info.meta[0]&(DIRECTORY|VOLUME))) {
        if(info.size>__LONG_MAX__) return -1;
        *result=(Counts){1,0};
        return info.size;
    }
    int minimum=volume_path(w->path)?3:1;
    while(len>minimum && w->path[len-1]=='/') w->path[--len]=0;
    unsigned root=len;
    Frame *f=w->frames;
    *f=(Frame){.length=len};
    unsigned cursor=0,used=0;
    for(;;) {
        if(cursor==used) {
            Reply r=CALL(11,32,w->path,w->batch,BATCH,f->index);
            if(r.status<0 || r.count>BATCH) return -1;
            cursor=0; used=r.count;
            if(!used) {
                if(f==w->frames) {
                    *result=f->counts;
                    return f->bytes;
                }
                if(report) report(w->path,f->bytes,f->counts);
                Frame *sub=f--;
                if(sub->bytes>__LONG_MAX__-f->bytes) return -1;
                f->bytes+=sub->bytes;
                f->counts.files+=sub->counts.files;
                f->counts.directories+=1+sub->counts.directories;
                w->path[f->length]=0;
                continue;
            }
        }
        Dirent *e=w->batch+cursor++;
        if(!++f->index) return -1;
        if((e->attr&DIRECTORY) || report || preview) {
            char alias[13];
            const char *name=e->name;
            if(!*name) { alias_name(alias,e->raw_name); name=alias; }
            if(!*name || (name[0]=='.' && (!name[1] || (name[1]=='.' && !name[2])))) return -1;
            unsigned i=f->length;
            if(w->path[i-1]!='/') w->path[i++]='/';
            for(unsigned j=0;;j++) {
                if(i>=PATH_CAP || j>=sizeof(e->name) || name[j]=='/' || name[j]=='\\') return -1;
                if(!(w->path[i++]=name[j])) break;
            }
            if(preview) {
                unsigned prefix=preview->prefix;
                if(prefix) {
                    unsigned suffix=root-(w->path[root-1]=='/');
                    if(i-suffix>PATH_CAP-prefix) return -1;
                    for(unsigned j=suffix;j<i;j++) preview->target[prefix++]=w->path[j];
                }
                preview->notify(w->path,prefix?preview->target:0);
            }
            if(e->attr&DIRECTORY) {
                if(f==w->frames+PATH_CAP/2) return -1;
                *++f=(Frame){.length=i-1};
                used=cursor=0;
                continue;
            }
        }
        if(e->size>__LONG_MAX__-f->bytes) return -1;
        f->bytes+=e->size;
        f->counts.files++;
        if(report) report(w->path,e->size,(Counts){1,0});
        if(report || preview) w->path[f->length]=0;
    }
}
long fs_walk(const char *path,Counts *counts,Report report) {
    Walk *w=allocate(sizeof(Walk));
    Counts out={0,0};
    long rc=w?traverse(w,path,&out,report,0):-1;
    fs_free(w);
    if(counts) *counts=out;
    return rc;
}
long fs_get_size(const char *path,Counts *counts) {
    return fs_walk(path,counts,0);
}
void *fs_read(const char *path,U64 *length) {
    char *p=fs_get_full_path(path);
    Reply r=p?CALL(10,51,p,0,0,0):(Reply){-1,0};
    fs_free(p);
    if(length) *length=r.status>0?r.count:0;
    return r.status>0?(void*)r.status:0;
}
int fs_write(const char *path,const void *data,U64 size) {
    if(!path || !*path) return 0;
    char *p=fs_get_full_path(path);
    int ok=p && OS(11,0,p,data,size)==0;
    fs_free(p);
    return ok;
}
long fs_make_dir(const char *path) {
    if(!path || !*path) return -1;
    char *p=fs_get_full_path(path);
    long rc=p?OS(11,1,p,0,0):-1;
    fs_free(p);
    return rc;
}
long fs_execute(const char *path,const char *args) {
    char *p=fs_get_full_path(path);
    long pid=p?OS(10,26,p,args,0):-1;
    fs_free(p);
    return pid;
}
long fs_open(const char *path) {
    char *p=fs_get_full_path(path);
    long pid=p?OS(10,26,"/PROGRAMS/OPEN.BIN",p,0):-1;
    fs_free(p);
    return pid;
}
Progress fs_pointer_callback_copy,fs_pointer_callback_move,fs_pointer_callback_remove;
static int preview_tree(const char *src,const char *dst,Progress cb) {
    Walk *w=allocate(sizeof(Walk));
    Preview *p=allocate(sizeof(Preview));
    Counts counts;
    int ok=0;
    if(w && p) {
        p->notify=cb;
        unsigned n=0;
        if(dst) {
            while(dst[n]) { p->target[n]=dst[n]; n++; }
            while(n && dst[n-1]=='/') n--;
            if(!n) goto done;
        }
        p->prefix=n;
        ok=traverse(w,src,&counts,0,p)>=0;
    }
done:
    fs_free(p);
    fs_free(w);
    return ok;
}
static int change(long op,const char *src,const char *dst,Progress cb) {
    if(!src || !*src || (op!=2 && (!dst || !*dst))) return 0;
    char *a=fs_get_full_path(src),*b=dst?fs_get_full_path(dst):0;
    U64 generation=fs_generation();
    long rc=-1;
    Entry info;
    if(a && (!dst || b) && metadata(a,&info) && !(info.meta[0]&VOLUME)) {
        int tree=info.meta[0]&DIRECTORY;
        int rename=tree && op==3 && OS(12,0x32504d56,a,0,0)==OS(12,0x32504d56,b,0,0);
        if(!tree) {
            rc=fs_mutate(op,a,b,generation);
            if(!rc && cb) cb(a,b);
        } else {
            // Keep the same-volume rename fast path. For a suspended job,
            // stop and release its allocation log if enumeration fails.
            rc=rename?-6:fs_mutate(op==4?26:op==3?29:30,a,b,generation);
            if((rc>0 || rc==-6) && cb && !preview_tree(a,b,cb)) {
                if(rc>0) fs_mutate(28,0,0,generation);
                rc=-1;
            }
            if(rc==-6) rc=fs_mutate(op==2?10:op,a,b,generation);
            while(rc>0) rc=fs_mutate(27,0,0,generation);
        }
    }
    fs_free(a); fs_free(b);
    return rc==0;
}
int fs_copy(const char *src,const char *dst) { return change(4,src,dst,fs_pointer_callback_copy); }
int fs_move(const char *src,const char *dst) { return change(3,src,dst,fs_pointer_callback_move); }
int fs_remove(const char *src) { return change(2,src,0,fs_pointer_callback_remove); }
int fs_rename(const char *path,const char *leaf) {
    if(!path || !*path || !leaf || !*leaf) return 0;
    for(const char *p=leaf;*p;p++) if(*p=='/' || *p=='\\') return 0;
    char *src=fs_get_full_path(path);
    int ok=src && fs_mutate(37,src,leaf,fs_generation())==0;
    fs_free(src);
    return ok;
}
int fs_callback_copy(const char *src,const char *dst,Progress cb) {
    fs_pointer_callback_copy=cb;
    return fs_copy(src,dst);
}
int fs_callback_move(const char *src,const char *dst,Progress cb) {
    fs_pointer_callback_move=cb;
    return fs_move(src,dst);
}
int fs_callback_remove(const char *path,Progress cb) {
    fs_pointer_callback_remove=cb;
    return fs_remove(path);
}
