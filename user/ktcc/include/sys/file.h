/* Load the common definitions before setting the file guard. When this
 * is the first include, ksys.h imports the file types in its normal order
 * before the cursor and other clients that use the encoding helper. */
#include <sys/ksys.h>
#ifndef K64_SYS_FILE_H
#define K64_SYS_FILE_H

/* KTCC libc.obj sys/ksys.h, functions 30 and 70. The request is a C
 * object with native pointers. Directory records retain the disk ABI. */
enum KSYS_FILE_ENCODING {
    KSYS_FILE_CP866=1, KSYS_FILE_UTF16LE=2, KSYS_FILE_UTF8=3
};
enum KSYS_FS_ERRORS {
    KSYS_FS_ERR_SUCCESS=0, KSYS_FS_ERR_1=1, KSYS_FS_ERR_2=2,
    KSYS_FS_ERR_3=3, KSYS_FS_ERR_4=4, KSYS_FS_ERR_5=5,
    KSYS_FS_ERR_EOF=6, KSYS_FS_ERR_7=7, KSYS_FS_ERR_8=8,
    KSYS_FS_ERR_9=9, KSYS_FS_ERR_10=10, KSYS_FS_ERR_11=11, KSYS_FS_ERR_12=12
};
typedef struct {
    uint32_t attributes, name_cp;
    ksys_time_t creation_time;
    ksys_date_t creation_date;
    ksys_time_t last_access_time;
    ksys_date_t last_access_date;
    ksys_time_t last_modification_time;
    ksys_date_t last_modification_date;
    uint64_t size;
    char name[0];
} ksys_bdfe_t;
typedef struct {
    uint32_t version, blocks, num_of_files;
    char reserver[20];
    ksys_bdfe_t files[];
} ksys_readdir_buff_t;

typedef struct {
    uint32_t p00;
    union {
        uint64_t p04;
        struct { uint32_t p04dw, p08dw; };
    };
    uint32_t p12;
    union {
        uintptr_t p16;
        const char *new_name;
        void *bdfe, *buf16;
        const void *cbuf16;
    };
    char p20;
    const char *p21;
    /* Original p08dw is too small for an argument pointer on K64. */
    const char *args;
} ksys70_t;
typedef struct { long status; uint32_t rw_bytes; } ksys70_status_t;

/* RDX contains a count even for short reads and out-of-space writes.
 * The public scalar declaration in kolibri.h only consumes RAX. */
typedef struct { long result; unsigned long count; } k64_file_reply;
extern k64_file_reply k64_file_transfer(long,long,long,long,long,long,long)
    __asm__("k64_call6");

static inline int k64_file_error(long rc,unsigned fn) {
    switch(rc) {
    case 0: return KSYS_FS_ERR_SUCCESS;
    case 1: return KSYS_FS_ERR_EOF;
    case -2: return (fn==2 || fn==3 || fn==4 || fn==9 || fn==11)?8:12;
    case -3: return 5;
    case -4: case -5: case -12: return 10;
    case -6: return 2;
    case -7: case -9: return 11;
    case -11: return 7;
    default: return 9;
    }
}

/* Original 70 defaults to CP866, while 80 takes an explicit encoding.
 * A tag at either legal position selects the kernel's auto decoder. */
static inline unsigned k64_file_encoding(const char *path) {
    unsigned char c=path[*path=='/'];
    return c>=1 && c<=3?0:KSYS_FILE_CP866;
}

/* A rename may mix a tagged path and a default CP866 path. Only that
 * case needs a temporary prefix, since the selector covers both paths. */
static inline k64_file_reply k64_file_rename(const char *old,const char *next) {
    k64_file_reply fail={-11,0};
    if((uintptr_t)next<4096) return fail;
    unsigned src=k64_file_encoding(old), dst=k64_file_encoding(next);
    if(src!=dst) {
        const char *s=src?old:next;
        char tagged[4097];
        tagged[0]=KSYS_FILE_CP866;
        unsigned n=0;
        while(n<4096) {
            tagged[n+1]=s[n];
            if(!s[n]) break;
            ++n;
        }
        if(n==4096) { fail.result=-10; return fail; }
        return k64_file_transfer(11,37,(long)(src?tagged:old),(long)(dst?tagged:next),0,0,0);
    }
    return k64_file_transfer(11,37|((long)src<<33),(long)old,(long)next,0,0,0);
}

static inline void _ksys_setcwd(char *dir) {
    if((uintptr_t)dir>=4096) k64_call(10,74,(long)dir,k64_file_encoding(dir),0);
}
static inline int _ksys_getcwd(char *buf,int size) {
    if(size<=0 || !buf) return 0;
    long n=k64_call(10,78,(long)buf,size,KSYS_FILE_CP866);
    return n<0?0:n;
}
static inline ksys70_status_t _ksys70(const ksys70_t *k) {
    ksys70_status_t out={7,0};
    if(!k) return out;
    unsigned fn=k->p00;
    const char *path=k->p20?&k->p20:k->p21;
    if((uintptr_t)path<4096) { if(fn==7) out.status=-7; return out; }
    unsigned encoding=k64_file_encoding(path);
    long op, arg=0;
    uint64_t len=0,offset=0;
    switch(fn) {
    case 0: case 2: case 3:
        op=fn==0?31:(fn==2?36:18);
        arg=(long)k->buf16;
        len=k->p12;
        if(fn!=2) offset=k->p04;
        break;
    case 1:
        op=41;
        arg=(long)k->buf16;
        len=((uint64_t)k->p08dw<<32)|k->p12;
        offset=k->p04dw;
        break;
    case 4: op=17; arg=k->p04; break;
    case 5:
        op=34; arg=(long)k->bdfe;
        offset=k->p08dw;
        len=offset?560:40;
        break;
    case 6: op=35; arg=(long)k->bdfe; len=32; break;
    case 7: {
        long pid=k64_call6(10,77,(long)path,(long)k->args,encoding,k->p04dw,0);
        out.status=pid>=0?pid:pid==-2?-30:pid==-1?-31:-k64_file_error(pid,fn);
        return out;
    }
    case 8: op=2; break;
    case 9: op=1; break;
    case 10: {
        k64_file_reply r=k64_file_rename(path,k->new_name);
        out.status=k64_file_error(r.result,fn);
        return out;
    }
    case 11: op=20; arg=(long)k->new_name; break;
    case 12: op=40; arg=(long)k->buf16; len=k->p12; break;
    default: out.status=2; return out;
    }
    k64_file_reply r=k64_file_transfer(11,op|((long)encoding<<33),(long)path,arg,len,0,offset);
    out.status=k64_file_error(r.result,fn);
    if(fn<=3 || fn==12) out.rw_bytes=r.count;
    return out;
}

static inline ksys70_status_t _ksys_file_read(const char *name,uint64_t offset,uint32_t size,void *buf) {
    ksys70_t k={0};
    k.p21=name; k.p04=offset; k.p12=size; k.buf16=buf;
    return _ksys70(&k);
}
static inline ksys70_status_t _ksys_read_dir(const char *path,unsigned start_block,
                                              unsigned encoding,unsigned n,ksys_readdir_buff_t *buf) {
    ksys70_t k={0};
    k.p00=1; k.p21=path; k.p04dw=start_block; k.p08dw=encoding; k.p12=n; k.buf16=buf;
    return _ksys70(&k);
}
static inline int _ksys_file_create(const char *name) {
    ksys70_t k={0};
    k.p00=2; k.p21=name;
    return _ksys70(&k).status;
}
static inline ksys70_status_t _ksys_file_write(const char *name,uint64_t offset,uint32_t size,const void *buf) {
    ksys70_t k={0};
    k.p00=3; k.p21=name; k.p04=offset; k.p12=size; k.cbuf16=buf;
    return _ksys70(&k);
}
static inline int _ksys_file_info(const char *name,ksys_bdfe_t *bdfe) {
    ksys70_t k={0};
    k.p00=5; k.p21=name; k.bdfe=bdfe;
    return _ksys70(&k).status;
}
#define _ksys_file_get_info _ksys_file_info
#define _ksys_dir_info _ksys_file_info

static inline long _ksys_exec(const char *name,char *args) {
    ksys70_t k={0};
    k.p00=7; k.p21=name; k.args=args;
    return _ksys70(&k).status;
}
static inline int _ksys_file_delete(const char *name) {
    ksys70_t k={0};
    k.p00=8; k.p21=name;
    return _ksys70(&k).status;
}
static inline int _ksys_mkdir(const char *path) {
    ksys70_t k={0};
    k.p00=9; k.p21=path;
    return _ksys70(&k).status;
}
static inline int _ksys_file_rename(const char *name,const char *new_name) {
    ksys70_t k={0};
    k.p00=10; k.p21=name; k.new_name=new_name;
    return _ksys70(&k).status;
}
#define _ksys_dir_rename _ksys_file_rename

static inline int _ksys_file_read_file(const char *name,unsigned long long offset,
                                         unsigned size,void *buf,unsigned *bytes_read) {
    ksys70_status_t r=_ksys_file_read(name,offset,size,buf);
    if(bytes_read) *bytes_read=r.rw_bytes;
    return r.status;
}
static inline int _ksys_file_write_file(const char *name,unsigned long long offset,
                                          unsigned size,const void *buf,unsigned *bytes_write) {
    ksys70_status_t r=_ksys_file_write(name,offset,size,buf);
    if(bytes_write) *bytes_write=r.rw_bytes;
    return r.status;
}
#endif
