/* Guest stdio. SYS_MUTATE takes absolute paths and byte offsets. Keep pos
   at the first unwritten byte for output, the next unread byte for input.
   A stream is unbuffered until setbuf/setvbuf requests a buffer. */
typedef long fpos_t;
enum { RD=1, WR=2, APP=4, CON=8, TEMP=16, OWNBUF=32, LINEBUF=64, DIRTY=128,
       ENDPOINT=256, USERFILE=512, BARE_FD=1024, FD_SHIFT=11,
       SHARED=8192, ACTIVE=16384, BYTE_STREAM=32768, WIDE_STREAM=65536 };
enum { IO_FULL=0, IO_LINE=1, IO_NONE=2, IO_SIZE=1024, TMP_SIZE=32 };
/* Export the objects as well as the original pointers. freopen resets
   the selected FILE in place, so both spellings follow redirection. */
FILE __k64_stdin={RD|CON}, __k64_stdout={WR|CON}, __k64_stderr={WR|CON};
FILE *stdin=&__k64_stdin, *stdout=&__k64_stdout, *stderr=&__k64_stderr;
/* Shared by descriptor I/O and fstat without linking the network library. */
long (*__k64_socket_io)(int,void *,size_t,int);
static FILE *open_files;
static int console_scan;
typedef struct { long status; size_t bytes; } Transfer;
extern Transfer k64_call6(long,long,long,long,long,long,long);
extern long k64_generation(void);
int sprintf(char *,const char *,...);

unsigned k64_terminal_pid(void) {
    Transfer info=k64_call6(14,2,0,0,0,0,0);
    return info.status==1 && info.bytes<=0xffffffffUL?(unsigned)info.bytes:0;
}

/* Same kernel-to-libc errno mapping as directory.c. */
static int stream_error(FILE *f,long status) {
    if(f) f->error=1;
    switch(status) {
    case -1: errno=EINVAL; break;
    case -2: errno=ENOMEM; break;
    case -3: errno=ENOENT; break;
    case -4: errno=EEXIST; break;
    case -5: errno=EACCES; break;
    case -6: errno=ENOTSUP; break;
    case -10: errno=EOVERFLOW; break;
    case -11: errno=EFAULT; break;
    case -12: errno=EBUSY; break;
    case -18: errno=EPIPE; break;
    default: errno=EIO; break;
    }
    return -1;
}

static Transfer file_call(FILE *f,long op,const void *buf,size_t length) {
    /* R9 is a byte offset only for positioned I/O. GET_BDFE uses it
       for filename encoding and rejects a current position above 3. */
    long offset=(op==18 || op==31)?f->pos:0;
    return k64_call6(11,op|(1UL<<32),(long)f->path,(long)buf,length,f->generation,offset);
}
static long query_size(FILE *f,int writing) {
    /* Original 70.5 metadata, 40 bytes with a 64-bit size at offset 32. */
    unsigned long info[5];
    Transfer r=file_call(f,34,info,sizeof(info));
    if(r.status) return stream_error(0,r.status);
    if(info[0]&(8|16)) { errno=EISDIR; return -1; }
    if(writing && (info[0]&1)) { errno=EACCES; return -1; }
    if((long)info[4]<0) return stream_error(0,-10);
    return (long)info[4];
}
static long file_size(FILE *f) { return query_size(f,0); }

/* Decode tagged filenames before inspecting separators, drive letters and
   dot components. Like fsys_copy_input, a slash before the tag supplies
   the leading slash unless the decoded path already starts with one. */
static int tagged_path(char *out,const unsigned char *s,unsigned encoding,int root) {
    unsigned used=0;
    for(;;) {
        unsigned c=*s++;
        if(encoding==2) {
            c|=(unsigned)*s++<<8;
            if(c>=0xd800 && c<=0xdbff) {
                unsigned lo=s[0]|((unsigned)s[1]<<8);
                if(lo<0xdc00 || lo>0xdfff) goto invalid;
                c=0x10000+((c-0xd800)<<10)+(lo-0xdc00);
                s+=2;
            } else if(c>=0xdc00 && c<=0xdfff) goto invalid;
        } else if(encoding==1) c=k64_title_cp866(c);
        if(root) {
            if(c!='/') out[used++]='/';
            root=0;
        }
        if(!c) break;
        if(encoding==3) {
            unsigned len=k64_title_sequence(s-1);
            if(!len) goto invalid;
            if(used+len>=4096) return stream_error(0,-10);
            memcpy(out+used,s-1,len);
            s+=len-1;
            used+=len;
            continue;
        }
        unsigned len=c<128?1:c<2048?2:c<65536?3:4;
        if(used+len>=4096) return stream_error(0,-10);
        for(unsigned i=len-1;i;i--) {
            out[used+i]=0x80|(c&63);
            c>>=6;
        }
        out[used]=c|(len==1?0:len==2?0xc0:len==3?0xe0:0xf0);
        used+=len;
    }
    out[used]=0;
    return 0;
invalid:
    errno=EILSEQ;
    return -1;
}

static int normalize_path(char *path,const char *name,int *directory) {
    if(!*name) return stream_error(0,-1);
    *directory=0;
    /* Resolve relative names once, before the first I/O. The kernel
       normalizes dot components only on relative paths. Preserve the
       original volume and directory if chdir runs while the file is open. */
    size_t used=0,root;
    if(*name=='/' || name[1]==':') {
        if(*name!='/') {
            if(name[2]!='/') return stream_error(0,-1);
            path[used++]=*name++;
            path[used++]=*name++;
        }
        path[used++]='/';
    } else {
        long status=k64_call(10,75,(long)path,4096,0);
        if(status<0) return stream_error(0,status);
        used=strlen(path);
        if(!used || used>=4096) return stream_error(0,-1);
    }
    root=used>=3 && path[1]==':'?3:1;
    while(used>root && path[used-1]=='/') used--;
    while(*name) {
        if(*name=='/') { name++; if(!*name) *directory=1; continue; }
        const char *part=name;
        while(*name && *name!='/') name++;
        size_t n=name-part;
        if(n==1 && *part=='.') { if(!*name) *directory=1; continue; }
        if(n==2 && part[0]=='.' && part[1]=='.') {
            if(used<=root) return stream_error(0,-1);
            while(used>root && path[used-1]!='/') used--;
            if(used>root) used--;
            continue;
        }
        if(n>=4096-used-(used>root)) return stream_error(0,-10);
        if(used>root) path[used++]='/';
        memcpy(path+used,part,n);
        used+=n;
    }
    path[used]=0;
    return used;
}

static int resolve_tagged(char *path,const unsigned char *name,unsigned encoding,int root,int *directory) {
    char decoded[4096];
    if(tagged_path(decoded,name,encoding,root)<0) return -1;
    return normalize_path(path,decoded,directory);
}

int __k64_resolve_path(char *path,const char *name,int *directory) {
    if(!name) return stream_error(0,-11);
    unsigned root=*name=='/';
    const unsigned char *p=(const unsigned char *)name+root;
    if(*p>=1 && *p<=3) return resolve_tagged(path,p+1,*p,root,directory);
    return normalize_path(path,name,directory);
}

int __k64_absolute_path(char *path,const char *name) {
    int directory;
    int used=__k64_resolve_path(path,name,&directory);
    if(used<0 || !directory) return used;
    /* A trailing slash or /. requires a directory. Never silently truncate
       or unlink a regular file after normalizing away that suffix. */
    unsigned long info[5];
    if(!k64_call6(11,34,(long)path,(long)info,sizeof info,0,0).status && (info[0]&(8|16)))
        errno=EISDIR;
    else errno=ENOTDIR;
    return -1;
}

/* As with plain "r", an explicit "rt" reads the original bytes.
   Accept one text or binary marker, including on redirected streams. */
static int open_path(FILE *f,const char *name,const char *mode,int flags) {
    if(!name || !*name) return stream_error(0,-1);
    if(mode) {
        char m=*mode++;
        if(m!='r' && m!='w' && m!='a') return stream_error(0,-1);
        int plus=0,exclusive=0,format=0;
        for(;*mode;mode++) {
            if(*mode=='+' && !plus) plus=1;
            else if((*mode=='b' || *mode=='t') && !format) format=1;
            else if(*mode=='x' && m=='w' && !exclusive) exclusive=1;
            else return stream_error(0,-1);
        }
        flags=plus?O_RDWR:(m=='r'?O_RDONLY:O_WRONLY);
        if(m=='w') flags|=O_TRUNC|O_CREAT|(exclusive?O_EXCL:0);
        if(m=='a') flags|=O_APPEND|O_CREAT;
    }
    char path[4096];
    int used=__k64_absolute_path(path,name);
    if(used<0) return -1;
    f->path=malloc(used+1);
    if(!f->path) return stream_error(0,-2);
    memcpy(f->path,path,used);
    f->path[used]=0;
    f->generation=k64_generation();
    f->flags=(flags&O_ACCMODE)+1;
    if(flags&O_APPEND) f->flags|=APP;
    if((flags&O_CREAT) && (flags&(O_TRUNC|O_EXCL))) {
        long status=file_call(f,(flags&O_EXCL)?5:36,"",0).status;
        if(status) {
            /* Keep the create/truncate operation atomic. Only query metadata
               on failure to distinguish a directory from a protected file. */
            unsigned long info[5];
            if(!file_call(f,34,info,sizeof(info)).status && (info[0]&16)) {
                errno=EISDIR;
                return -1;
            }
            return stream_error(0,status);
        }
    } else {
        long size=query_size(f,f->flags&WR);
        if(size<0) {
            if(!(flags&O_CREAT) || errno!=ENOENT) return -1;
            long status=file_call(f,5,"",0).status;
            if(status==-4) {
                /* A concurrent non-exclusive create must not truncate. */
                size=query_size(f,f->flags&WR);
                if(size<0) return -1;
            } else if(status) return stream_error(0,status);
            else size=0;
        } else if(flags&O_TRUNC) {
            /* Resize an existing file without implicitly creating one. */
            long status=file_call(f,17,0,0).status;
            if(status) return stream_error(0,status);
        }
        if(mode && (f->flags&APP) && !(f->flags&RD)) f->pos=size;
    }
    return 0;
}

static int standard_file(FILE *f) {
    return f==&__k64_stdin || f==&__k64_stdout || f==&__k64_stderr;
}
static int listed_file(FILE *f) {
    for(FILE *p=open_files;p;p=p->link) if(p==f) return 1;
    return 0;
}
static FILE *start_stream(const char *name,const char *mode,FILE *f,unsigned storage,int flags) {
    memset(f,0,sizeof(FILE));
    if(open_path(f,name,mode,flags)) {
        free(f->path);
        memset(f,0,sizeof(FILE));
        return 0;
    }
    f->flags|=storage;
    f->link=open_files;
    open_files=f;
    return f;
}
FILE *fopen_r(const char *name,const char *mode,FILE *f) {
    /* An uninitialized caller FILE is valid. Detect reuse by address before
       touching it or attempting to truncate the destination. */
    if(!f || !mode) { errno=EINVAL; return 0; }
    if(standard_file(f) || listed_file(f)) { errno=EBUSY; return 0; }
    return start_stream(name,mode,f,USERFILE,0);
}
FILE *__k64_open_stream(const char *name,const char *mode,int flags) {
    FILE *f=malloc(sizeof(FILE));
    if(!f) { errno=ENOMEM; return 0; }
    if(!start_stream(name,mode,f,mode?0:BARE_FD,flags)) { free(f); return 0; }
    return f;
}
FILE *fopen(const char *name,const char *mode) {
    if(!mode) { errno=EINVAL; return 0; }
    return __k64_open_stream(name,mode,0);
}

static FILE *standard_stream(int fd) {
    return fd==0?stdin:fd==1?stdout:fd==2?stderr:0;
}

/* Regular descriptors live on their FILE so fclose, fclose_r and an
   unsuccessful freopen retire the descriptor without a second table. */
FILE *__k64_descriptor(int fd) {
    if(fd<3) return standard_stream(fd);
    for(FILE *p=open_files;p;p=p->link) if(p->endpoint==fd) return p;
    return 0;
}
int fileno(FILE *f) {
    static unsigned number;
    if(!f || (!standard_file(f) && !listed_file(f)) || !f->flags) {
        errno=EBADF;
        return -1;
    }
    if(standard_file(f)) return f==stdin?0:f==stdout?1:2;
    if(!f->endpoint) {
        int fd;
        do fd=0x7f000000|(number++&0x00ffffff); while(__k64_descriptor(fd));
        f->endpoint=fd;
    }
    return f->endpoint;
}

/* dup shares the allocated absolute pathname, not just its spelling.
   This distinguishes aliases from two independent opens of the same
   file and needs no changes to caller-owned FILE storage. Only the
   active FILE may retain prefetched input or pending output. */
static FILE *shared_peer(FILE *f,unsigned flag) {
    if(!(f->flags&SHARED)) return 0;
    for(int fd=0;fd<3;fd++) {
        FILE *p=standard_stream(fd);
        if(p!=f && p->path==f->path && (p->flags&flag)) return p;
    }
    for(FILE *p=open_files;p;p=p->link)
        if(p!=f && p->path==f->path && (p->flags&flag)) return p;
    return 0;
}
static void pass_position(FILE *from,FILE *to) {
    to->pos=from->pos;
    to->flags=(to->flags&~APP)|(from->flags&APP)|ACTIVE;
    to->used=to->next=to->pushed=to->eof=0;
    from->used=from->next=from->pushed=0;
    from->flags&=~ACTIVE;
}
static int flush_output(FILE *);
static int activate(FILE *f) {
    if((f->flags&(SHARED|ACTIVE))!=SHARED) return 0;
    FILE *p=shared_peer(f,ACTIVE);
    if(!p) return stream_error(f,-1);
    if(flush_output(p)) { f->error=1; return -1; }
    pass_position(p,f);
    return 0;
}

/* Native pipes and local socket pairs share process-owned handles.
   Query their access bits without a probe read or a zero-byte write. */
FILE *fdopen(int fd,const char *mode) {
    if(!mode || (*mode!='r' && *mode!='w' && *mode!='a')) { errno=EINVAL; return 0; }
    int append=*mode=='a',access=*mode++=='r'?RD:WR;
    int plus=0,format=0;
    for(;*mode;mode++) {
        if(*mode=='+' && !plus) plus=1;
        else if((*mode=='b' || *mode=='t') && !format) format=1;
        else { errno=EINVAL; return 0; }
    }
    if(plus) access=RD|WR;
    FILE *f=__k64_descriptor(fd);
    long allowed=f?(long)(f->flags&(RD|WR)):
                 (unsigned)fd<0x7e000000?k64_call(10,89,fd,0,0):-1;
    if(allowed<=0) { errno=EBADF; return 0; }
    if((allowed&access)!=access) { errno=EINVAL; return 0; }
    if(f) {
        if(standard_file(f)) return f;
        if(!(f->flags&BARE_FD)) { errno=EBUSY; return 0; }
        if(activate(f)) return 0;
        /* fdopen("w") takes ownership without truncating. Retain the
           underlying descriptor's access bits for read/write/fileno. */
        f->flags=(f->flags&~(BARE_FD|RD|WR))|(allowed<<FD_SHIFT)|access;
        if(append) f->flags|=APP;
        return f;
    }
    f=malloc(sizeof(*f));
    if(!f) { errno=ENOMEM; return 0; }
    memset(f,0,sizeof(*f));
    f->flags=access|ENDPOINT;
    f->endpoint=fd;
    f->link=open_files;
    open_files=f;
    return f;
}

/* Return bytes transferred, even for a short final element. Read-ahead
   requests must not set EOF until the caller actually asks past the end. */
static size_t direct_io(FILE *f,char *buf,size_t bytes,int writing) {
    size_t done=0;
    while(done<bytes) {
        char *p=buf+done;
        size_t want=bytes-done;
        if(f->flags&CON) {
            if(want>512) want=512;
            long n=k64_call(14,writing,(long)p,want,0);
            if(n<=0 || n>want) {
                if(!n && !writing) f->eof=1;
                else stream_error(f,n);
                break;
            }
            if(writing) console_output(p,n);
            done+=n;
            continue;
        }
        if(f->flags&ENDPOINT) {
            long n=k64_call6(10,writing?20:19,f->endpoint,(long)p,want,0,0).status;
            if(n<=0 || n>want) {
                if(!writing && !n) f->eof=1;
                else if(n==-3) { f->error=1; errno=EBADF; }
                else stream_error(f,n);
                break;
            }
            done+=n;
            continue;
        }
        if(want>65536) want=65536;
        if(writing && (f->flags&APP)) {
            /* Append under one filesystem operation even after a seek. */
            Transfer a=file_call(f,14,p,want);
            if(a.status) { stream_error(f,a.status); break; }
            done+=want;
            long end=file_size(f);
            if(end<0) { f->error=1; break; }
            f->pos=end;
            continue;
        }
        if(want>0x7fffffffffffffffL-f->pos) { stream_error(f,-10); break; }
        Transfer r=file_call(f,writing?18:31,p,want);
        if(r.bytes>want) { stream_error(f,r.status); break; }
        done+=r.bytes;
        f->pos+=r.bytes;
        if(!writing && r.status==1) { f->eof=done<bytes; break; }
        if(r.status || !r.bytes) { stream_error(f,r.status); break; }
    }
    return done;
}

static int flush_output(FILE *f) {
    if(!(f->flags&DIRTY)) return 0;
    size_t done=direct_io(f,f->buffer,f->used,1);
    f->used-=done;
    if(f->used) {
        if(done) memmove(f->buffer,f->buffer+done,f->used);
        return -1;
    }
    f->flags&=~DIRTY;
    return 0;
}

int fflush(FILE *f) {
    if(f) {
        if(!f->flags) return stream_error(f,-1);
        if(activate(f) || flush_output(f)) return -1;
        if(!(f->flags&CON)) f->used=f->next=f->pushed=0;
        return 0;
    }
    /* Flush every output stream, even if an earlier one failed. */
    int result=flush_output(&__k64_stdin);
    if(flush_output(&__k64_stdout)) result=-1;
    if(flush_output(&__k64_stderr)) result=-1;
    for(f=open_files;f;f=f->link) if(flush_output(f)) result=-1;
    return result;
}

int __k64_duplicate(FILE *f) {
    if(fflush(f)) return -1;
    FILE *copy=malloc(sizeof(*copy));
    if(!copy) return stream_error(0,-2);
    memset(copy,0,sizeof(*copy));
    copy->flags=BARE_FD|(f->flags&(CON|APP|TEMP|RD|WR))|
                ((f->flags>>FD_SHIFT)&(RD|WR));
    if(!(f->flags&CON)) {
        f->flags|=SHARED|ACTIVE;
        copy->flags|=SHARED;
        copy->path=f->path;
        copy->generation=f->generation;
    }
    copy->link=open_files;
    open_files=copy;
    return fileno(copy);
}

/* Descriptor calls bypass stdio buffering, preserving its logical
   position even following a read-ahead. A short descriptor read never
   makes EOF sticky, e.g. after another writer extends the same file. */
long __k64_stream_io(FILE *f,void *data,size_t n,int writing) {
    if(fflush(f)) return -1;
    if(!writing && (f->flags&CON)) {
        long got=k64_call(14,0,(long)data,n>512?512:n,0);
        return got<0?stream_error(0,got):got;
    }
    int saved=f->error;
    f->error=f->eof=0;
    long done=direct_io(f,data,n,writing);
    if(!done && f->error) done=-1;
    f->eof=0;
    f->error=saved;
    return done;
}

int setvbuf(FILE *f,char *buf,int mode,size_t size) {
    if(!f || !f->flags || mode<IO_FULL || mode>IO_NONE) return stream_error(0,-1);
    if(mode==IO_NONE) { buf=0; size=0; }
    else if(!size || size>0x7fffffffffffffffUL) return stream_error(0,-1);
    int own=size && !buf;
    if(own) {
        buf=malloc(size);
        if(!buf) return stream_error(0,-2);
    }
    if(flush_output(f)) {
        if(own) free(buf);
        return -1;
    }
    if(f->flags&OWNBUF) free(f->buffer);
    f->flags&=~(OWNBUF|LINEBUF);
    if(own) f->flags|=OWNBUF;
    if(mode==IO_LINE) f->flags|=LINEBUF;
    f->buffer=buf;
    f->capacity=size;
    f->used=f->next=0;
    return 0;
}
void setbuf(FILE *f,char *buf) {
    setvbuf(f,buf,buf?IO_FULL:IO_NONE,IO_SIZE);
}

static int close_stream(FILE *f,int keep_path) {
    int result=flush_output(f);
    FILE *peer=shared_peer(f,SHARED);
    if(peer) {
        if(f->flags&ACTIVE) pass_position(f,peer);
        keep_path=1; /* The last alias frees the path and removes tmpfile. */
    }
    if(f->flags&ENDPOINT) {
        if(k64_call(10,21,f->endpoint,0,0)<0) { errno=EBADF; result=-1; }
    }
    if((f->flags&TEMP) && !keep_path) {
        long status=file_call(f,2,0,0).status;
        if(status && status!=-3) result=stream_error(f,status);
    }
    if(f->flags&OWNBUF) free(f->buffer);
    if(!keep_path) free(f->path);
    if(f==&__k64_stdin) console_scan=0;
    FILE *link=f->link;
    memset(f,0,sizeof(FILE));
    f->link=link;
    return result;
}
static void release_stream(FILE *f,int keep_storage) {
    if(standard_file(f)) return;
    FILE **link=&open_files;
    while(*link && *link!=f) link=&(*link)->link;
    if(*link) *link=f->link;
    if(keep_storage) f->link=0;
    else free(f);
}
static int finish_stream(FILE *f,int keep_storage) {
    if(!f || !f->flags) return stream_error(0,-1);
    if(f->flags&USERFILE) keep_storage=1;
    int result=close_stream(f,0);
    release_stream(f,keep_storage);
    return result;
}
int fclose_r(FILE *f) {
    if(!standard_file(f) && !listed_file(f)) return stream_error(0,-1);
    return finish_stream(f,1);
}
int fclose(FILE *f) { return finish_stream(f,0); }

FILE *freopen(const char *name,const char *mode,FILE *f) {
    if(!standard_file(f) && !listed_file(f)) { errno=EINVAL; return 0; }
    /* Keep the old absolute path for a NULL-name mode change, including
       deletion on close for a temporary stream. Never free static FILEs. */
    char *old=(!name || name==f->path)?f->path:0;
    FILE *peer=old?shared_peer(f,SHARED):0;
    unsigned storage=f->flags&USERFILE;
    int number=(f->flags&ENDPOINT)?0:f->endpoint;
    unsigned temp=old?(f->flags&TEMP):0;
    long generation=f->generation;
    int failed=peer?activate(f):0;
    if(close_stream(f,old!=0)) failed=-1;
    if(!failed && old && generation!=k64_generation()) failed=stream_error(0,-9);
    if(!failed) failed=mode?open_path(f,name?name:old,mode,0):stream_error(0,-1);
    if(failed) {
        if(temp && !peer) k64_call6(11,2|(1UL<<32),(long)old,0,0,generation,0);
        free(f->path);
        f->path=0;
        f->flags=0;
        release_stream(f,storage);
        f=0;
    } else {
        f->flags|=temp|storage;
        f->endpoint=number;
        if(peer) {
            /* A mode change with no new pathname retains the shared
               description, including deletion on the last close. */
            free(f->path);
            f->path=old;
            f->flags|=SHARED|ACTIVE;
            peer->flags&=~ACTIVE;
        }
    }
    if(!peer) free(old);
    return f;
}

/* Run after atexit callbacks, both for exit() and return from main(). */
void __k64_close_streams(void) {
    while(open_files) fclose(open_files);
    if(__k64_stdin.flags) fclose(&__k64_stdin);
    if(__k64_stdout.flags) fclose(&__k64_stdout);
    if(__k64_stderr.flags) fclose(&__k64_stderr);
}

static char tmp_name[TMP_SIZE];
static unsigned tmp_index;
char *tmpnam(char *name) {
    /* Original KTCC uses the per-thread PID and /tmp0/1. A machine
       without the optional tmpdisk uses the root of its system volume. */
    unsigned long info[5];
    long tid=k64_call(10,33,0,0,0);
    if(tid<0) { stream_error(0,tid); return 0; }
    int ram=!k64_call(11,34,(long)"/tmp0/1",(long)info,sizeof(info)) && (info[0]&16);
    if(!name) name=tmp_name;
    for(unsigned tries=0;tries<4096;++tries) {
        sprintf(name,ram?"/tmp0/1/%x_%x.tmp":"/KT%x_%x.TMP",(unsigned)tid,tmp_index++);
        long status=k64_call(11,34,(long)name,(long)info,sizeof(info));
        if(status==-3) return name;
        if(status) { stream_error(0,status); return 0; }
    }
    errno=EEXIST;
    return 0;
}
FILE *tmpfile(void) {
    char name[TMP_SIZE];
    /* A name probe cannot reserve the path. Only exclusive create can. */
    for(unsigned tries=0;tries<128;++tries) {
        if(!tmpnam(name)) return 0;
        FILE *f=fopen(name,"wb+x");
        if(f) { f->flags|=TEMP; return f; }
        if(errno!=EEXIST) return 0;
    }
    return 0;
}

int feof(FILE *f) { return f->eof; }
int ferror(FILE *f) { return f->error; }
void clearerr(FILE *f) { f->error=f->eof=0; }
long ftell(FILE *f) {
    if(f && (f->flags&ENDPOINT)) { errno=ESPIPE; return -1; }
    if(!f || !f->flags || (f->flags&CON)) return stream_error(0,-1);
    if((f->flags&(SHARED|ACTIVE))==SHARED) {
        f=shared_peer(f,ACTIVE);
        if(!f) return stream_error(0,-1);
    }
    return f->pos+((f->flags&DIRTY)?f->used:0);
}
int fgetpos(FILE *f,fpos_t *pos) {
    if(!pos) return stream_error(0,-1);
    long at=ftell(f);
    if(at<0) return -1;
    *pos=at;
    return 0;
}
int fseek(FILE *f,long delta,int whence) {
    if(f && (f->flags&ENDPOINT)) { errno=ESPIPE; return -1; }
    if(!f || !f->flags || (f->flags&CON) || whence<0 || whence>2)
        return stream_error(0,-1);
    if(activate(f) || flush_output(f)) return -1;
    long base=whence==0?0:whence==1?f->pos:file_size(f);
    if(base<0) return -1;
    if(delta < -base || delta>0x7fffffffffffffffL-base) return stream_error(0,-1);
    f->pos=base+delta;
    f->eof=f->pushed=0;
    f->used=f->next=0;
    return 0;
}
int fsetpos(FILE *f,const fpos_t *pos) {
    return pos ? fseek(f,*pos,0) : stream_error(0,-1);
}
void rewind(FILE *f) { fseek(f,0,0); clearerr(f); }

/* Keep orientation on the FILE, independently of its descriptor and
   buffering. Only reopening the stream clears it. */
static int byte_stream(FILE *f) {
    if(!f || !f->flags || (f->flags&WIDE_STREAM)) {
        stream_error(f,-1);
        return 0;
    }
    f->flags|=BYTE_STREAM;
    return 1;
}

/* A failed wide scanset match must leave the entire scalar available,
   even on a pipe or terminal. pos always names the next logical byte. */
int __k64_stream_unread(FILE *f,const unsigned char *bytes,unsigned n) {
    if(!f || !(f->flags&RD) || activate(f) || n>sizeof(f->lookahead)-f->pushed || flush_output(f)) return 0;
    if(!(f->flags&(CON|ENDPOINT))) {
        if(f->pos<n) return 0;
        f->pos-=n;
    }
    while(n) f->lookahead[f->pushed++]=bytes[--n];
    f->eof=0;
    return 1;
}
int ungetc(int c,FILE *f) {
    unsigned char byte=c;
    if(c==-1 || !byte_stream(f) || f->pushed || !__k64_stream_unread(f,&byte,1)) return -1;
    return byte;
}

size_t __k64_read_buffered(FILE *f,char *p,size_t bytes) {
    if(activate(f) || flush_output(f) || f->eof) return 0;
    size_t done=0;
    while(done<bytes && f->pushed) {
        p[done++]=f->lookahead[--f->pushed];
        if(!(f->flags&(CON|ENDPOINT))) ++f->pos;
    }
    while(done<bytes) {
        if(f->next==f->used) {
            f->next=f->used=0;
            /* Never prefetch beyond the request on a blocking stream. */
            if((f->flags&(CON|ENDPOINT)) || bytes-done>=f->capacity)
                return done+direct_io(f,p+done,bytes-done,0);
            f->used=direct_io(f,f->buffer,f->capacity,0);
            if(!f->used) break;
            f->pos-=f->used;
            f->eof=0;
        }
        size_t n=f->used-f->next;
        if(n>bytes-done) n=bytes-done;
        memcpy(p+done,f->buffer+f->next,n);
        f->next+=n;
        f->pos+=n;
        done+=n;
    }
    return done;
}

size_t __k64_write_buffered(FILE *f,const char *p,size_t bytes) {
    if(activate(f)) return 0;
    f->pushed=0;
    if(!f->capacity) return direct_io(f,(char *)p,bytes,1);
    if(!(f->flags&DIRTY)) {
        f->used=f->next=0;
        if(f->flags&APP) {
            long end=file_size(f);
            if(end<0) { f->error=1; return 0; }
            f->pos=end;
        }
    }
    size_t done=0;
    while(done<bytes) {
        size_t n=f->capacity-f->used;
        if(n>bytes-done) n=bytes-done;
        int line=0;
        if(f->flags&LINEBUF) {
            for(size_t i=0;i<n;++i) if(p[done+i]=='\n') {
                n=i+1;
                line=1;
                break;
            }
        }
        if(n+f->used>0x7fffffffffffffffL-f->pos) { stream_error(f,-10); break; }
        memcpy(f->buffer+f->used,p+done,n);
        f->used+=n;
        f->flags|=DIRTY;
        if((line || f->used==f->capacity) && flush_output(f)) break;
        done+=n;
    }
    return done;
}

static int valid_transfer(FILE *f,const void *p,size_t size,size_t n,int required) {
    if(!size || !n) return 0;
    if(!byte_stream(f)) return 0;
    if(!p || !(f->flags&required)) stream_error(f,-1);
    else if(n>(size_t)-1/size) stream_error(f,-10);
    else return 1;
    return 0;
}
size_t fread(void *p,size_t s,size_t n,FILE *f) {
    return valid_transfer(f,p,s,n,RD)?__k64_read_buffered(f,p,s*n)/s:0;
}
size_t fwrite(const void *p,size_t s,size_t n,FILE *f) {
    return valid_transfer(f,p,s,n,WR)?__k64_write_buffered(f,p,s*n)/s:0;
}
int fgetc(FILE *f) {
    unsigned char c;
    return fread(&c,1,1,f)==1?c:-1;
}
int fputc(int c,FILE *f) {
    unsigned char ch=c;
    return fwrite(&ch,1,1,f)==1?ch:-1;
}
int getc(FILE *f) { return fgetc(f); }
int putc(int c,FILE *f) { return fputc(c,f); }
int getchar(void) { return fgetc(stdin); }
int putchar(int c) { return fputc(c,stdout); }
/* One shared second byte for con_getch across all compilation units.
   Polling never removes either the character or its scan code. */
int k64_console_pending(void) {
    if(console_scan || stdin->pushed || stdin->eof) return 1;
    if(!(stdin->flags&CON)) return ftell(stdin)<file_size(stdin);
    return k64_call(14,8,0,0,0)!=0;
}
int k64_console_key(int split,int nonblock) {
    if(console_scan) {
        int code=console_scan;
        console_scan=0;
        return code;
    }
    if(stdin->eof) return -1;
    long key=stdin->pushed || !(stdin->flags&CON) ? getchar() : k64_call(14,3,0,0,nonblock);
    if(key<0) return -1;
    if((key&255)==10) key=(key&0xff00)|13;
    if(!split) return key;
    if(!(key&255)) console_scan=key>>8;
    return key&255;
}
char *fgets(char *dst,int limit,FILE *f) {
    if(!dst || limit<1 || !byte_stream(f)) { errno=EINVAL; return 0; }
    int n=0;
    while(n<limit-1) {
        int c=fgetc(f);
        if(c<0) { if(!n || f->error) return 0; break; }
        dst[n++]=c;
        if(c=='\n') break;
    }
    dst[n]=0;
    return dst;
}
char *gets(char *dst) {
    /* Match libc.obj's STDIO_MAX_MEM limit for legacy sources. */
    if(!fgets(dst,4096,stdin)) return 0;
    size_t n=strlen(dst);
    if(n && dst[n-1]=='\n') dst[n-1]=0;
    return dst;
}
int fputs(const char *s,FILE *f) {
    if(!byte_stream(f)) return -1;
    size_t n=strlen(s);
    return fwrite(s,1,n,f)==n?0:-1;
}
int puts(const char *s) {
    if(fputs(s,stdout)) return -1;
    return fputs((stdout->flags&CON)?"\r\n":"\n",stdout);
}
int remove(const char *name) {
    unsigned long info[5];
    long status=k64_call(11,34,(long)name,(long)info,sizeof(info));
    if(!status) status=k64_call(11,(info[0]&16)?15:2,(long)name,0,0);
    return status?stream_error(0,status):0;
}
int rename(const char *from,const char *to) {
    long status=k64_call(11,3,(long)from,(long)to,0);
    return status?stream_error(0,status):0;
}

/* K64_PERROR */
/* Optional directory unit also contains the original strerror table. */
extern FILE *stderr;
int fprintf(FILE *,const char *,...);
void perror(const char *prefix) {
    int saved=errno;
    if(prefix && *prefix) fprintf(stderr,"%s: %s\n",prefix,strerror(saved));
    else fprintf(stderr,"%s\n",strerror(saved));
    errno=saved;
}
