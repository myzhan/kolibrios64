/* Shared by implicit linking and libc.a. tools/gen-ktcc.py supplies FILE,
   the stream flags and fcntl constants from the same sources as the CRT. */
FILE *__k64_open_stream(const char *,const char *,int);
FILE *__k64_descriptor(int);
int __k64_duplicate(FILE *);
long __k64_stream_io(FILE *,void *,size_t,int);
int fileno(FILE *), fclose(FILE *), fflush(FILE *), fseek(FILE *,long,int);
long ftell(FILE *), k64_call(long,long,long,long,long);
long k64_call6(long,long,long,long,long,long,long);
long k64_generation(void);
int __k64_absolute_path(char *,const char *);
size_t strlen(const char *);
long (*__k64_socket_io)(int,void *,size_t,int);

static int fd_error(int code) { errno=code; return -1; }
static int check_path(const char *path) {
    if(!path) return fd_error(EFAULT);
    if(!*path) return fd_error(ENOENT);
    size_t n=strlen(path);
    /* Resolve the final component as a directory before dropping a
       trailing slash or dot. In particular, never truncate "file/". */
    if(path[n-1]=='/' || (n>=2 && path[n-2]=='/' && path[n-1]=='.')) {
        unsigned long info[5];
        if(!k64_call(11,34,(long)path,(long)info,sizeof info) && (info[0]&(8|16)))
            return fd_error(EISDIR);
        return fd_error(ENOTDIR);
    }
    return 0;
}
int open(const char *path,int flags,...) {
    if((flags&~(O_ACCMODE|O_APPEND|O_BINARY|O_CREAT|O_TRUNC|O_EXCL)) ||
       (flags&O_ACCMODE)==O_ACCMODE || ((flags&O_EXCL) && !(flags&O_CREAT)) ||
       ((flags&O_TRUNC) && (flags&O_ACCMODE)==O_RDONLY)) return fd_error(EINVAL);
    if(check_path(path)) return -1;
    FILE *f=__k64_open_stream(path,0,flags);
    return f?fileno(f):-1;
}
int creat(const char *path,unsigned mode) {
    return open(path,O_WRONLY|O_CREAT|O_TRUNC,mode);
}
static int fd_access(FILE *f) {
    return (f->flags|(f->flags>>FD_SHIFT))&(RD|WR);
}

/* The kernel returns short counts on pipes. A stdio fread loop would
   wait for the rest of the buffer after consuming an available prefix. */
static long endpoint_io(int fd,void *buf,size_t n,int op) {
    if((unsigned)fd>=0x7e000000)
        return __k64_socket_io?__k64_socket_io(fd,buf,n,op):fd_error(EBADF);
    long access=k64_call(10,89,fd,0,0);
    if(access<=0) return fd_error(EBADF);
    if(op==3) return fd_error(ESPIPE);
    if(op!=2 && !(access&(op?WR:RD))) return fd_error(EBADF);
    long r=k64_call6(10,19+op,fd,(long)buf,n,0,0);
    if(r>=0) return r;
    return fd_error(r==-18?EPIPE:r==-12?EWOULDBLOCK:r==-11?EFAULT:r==-3?EBADF:EIO);
}
static long fd_io(int fd,void *buf,size_t n,int writing) {
    if(n>0x7fffffffffffffffUL) return fd_error(EINVAL);
    if(n && !buf) return fd_error(EFAULT);
    FILE *f=__k64_descriptor(fd);
    if(!f) return endpoint_io(fd,buf,n,writing);
    if(!(fd_access(f)&(writing?WR:RD))) return fd_error(EBADF);
    if(!n) return 0;
    if(f->flags&ENDPOINT)
        return fflush(f)?-1:endpoint_io(fd,buf,n,writing);
    return __k64_stream_io(f,buf,n,writing);
}
long read(int fd,void *buf,size_t n) { return fd_io(fd,buf,n,0); }
long write(int fd,const void *buf,size_t n) { return fd_io(fd,(void *)buf,n,1); }
int close(int fd) {
    FILE *f=__k64_descriptor(fd);
    if(!f) return endpoint_io(fd,0,0,2);
    return f->flags?fclose(f):fd_error(EBADF);
}
int dup(int fd) {
    FILE *f=__k64_descriptor(fd);
    if(f) {
        if(!f->flags) return fd_error(EBADF);
        if(f->flags&ENDPOINT) return fd_error(ENOTSUP);
        return __k64_duplicate(f);
    }
    /* An endpoint probe reports ESPIPE for live pipes and sockets and
       EBADF after close. The kernel supplies no second ownership token. */
    endpoint_io(fd,0,0,3);
    if(errno==ESPIPE) errno=ENOTSUP;
    return -1;
}
long lseek(int fd,long delta,int whence) {
    FILE *f=__k64_descriptor(fd);
    if(!f) return endpoint_io(fd,0,0,3);
    if(!f->flags) return fd_error(EBADF);
    if(f->flags&(CON|ENDPOINT)) return fd_error(ESPIPE);
    return fseek(f,delta,whence)?-1:ftell(f);
}
int ftruncate(int fd,long length) {
    FILE *f=__k64_descriptor(fd);
    if(!f || !(fd_access(f)&WR)) return fd_error(EBADF);
    if(length<0 || (f->flags&(CON|ENDPOINT))) return fd_error(EINVAL);
    if(fflush(f)) return -1;
    long rc=k64_call6(11,17|(1UL<<32),(long)f->path,length,0,f->generation,0);
    if(!rc) return 0;
    return fd_error(rc==-2?EDQUOT:rc==-10?EOVERFLOW:rc==-3?ENOENT:
                    rc==-5?EACCES:rc==-6?ENOTSUP:rc==-12?EBUSY:EIO);
}
int truncate(const char *path,long length) {
    if(length<0) return fd_error(EINVAL);
    int fd=open(path,O_WRONLY);
    if(fd<0) return -1;
    int rc=ftruncate(fd,length);
    int closed=close(fd);
    return rc?rc:closed;
}
int unlink(const char *path) {
    if(check_path(path)) return -1;
    /* FAT and NTFS operation 2 also accepts empty directories. Resolve
       once and pin the volume generation across the check and removal. */
    char absolute[4096];
    if(__k64_absolute_path(absolute,path)<0) return -1;
    long generation=k64_generation();
    unsigned long info[5];
    long status=k64_call6(11,34|(1UL<<32),(long)absolute,(long)info,sizeof info,generation,0);
    if(!status) {
        if(info[0]&(8|16)) return fd_error(EISDIR);
        status=k64_call6(11,2|(1UL<<32),(long)absolute,0,0,generation,0);
        if(!status) return 0;
    }
    return fd_error(status==-3?ENOENT:status==-5?EACCES:status==-6?ENOTSUP:
                    status==-10?EOVERFLOW:status==-12?EBUSY:EIO);
}
