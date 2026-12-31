/* KTCC libc.obj DIR snapshots backed by native UTF-8 directory descriptors. */
long k64_call6(long,long,long,long,long,long,long);
int __k64_resolve_path(char *,const char *,int *);
size_t strlen(const char *);
long k64_call(long,long,long,long,long);
void *malloc(size_t);
void *realloc(void *,size_t);
void free(void *);
char *strcpy(char *,const char *);

static int fs_error(long status) {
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
    default: errno=EIO;
    }
    return -1;
}

char *getcwd(char *buf,unsigned size) {
    long needed=k64_call(10,75,0,0,0);
    if(needed<=0) { fs_error(needed); return NULL; }
    if(!buf && !size) size=needed;
    if(size<needed) { errno=ERANGE; return NULL; }
    char *out=buf?buf:malloc(needed);
    if(!out) { errno=ENOMEM; return NULL; }
    long r=k64_call(10,75,(long)out,buf?size:needed,0);
    if(r<0) {
        if(!buf) free(out);
        fs_error(r);
        return NULL;
    }
    return out;
}

int chdir(const char *path) {
    long r=k64_call(10,74,(long)path,0,0);
    return r<0?fs_error(r):0;
}
void setcwd(const char *path) { chdir(path); }
int mkdir(const char *path) {
    long r=k64_call(11,1,(long)path,0,0);
    return r?fs_error(r):0;
}
int rmdir(const char *path) {
    long r=k64_call(11,15,(long)path,0,0);
    return r?fs_error(r):0;
}

DIR *opendir(const char *path) {
    if(!path || !*path) { errno=EINVAL; return NULL; }
    long fd=k64_call(4,(long)path,0,0,0);
    if(fd<0) { fs_error(fd); return NULL; }
    DIR *list=malloc(sizeof(DIR));
    unsigned cap=0;
    long error=-2;
    if(!list) goto fail;
    list->pos=list->num_objs=0;
    list->objs=NULL;
    for(;;) {
        Dirent entries[4];
        long n=k64_call(13,105,fd,(long)entries,sizeof(entries));
        if(n<0) { error=n; goto fail; }
        if(!n) break;
        for(unsigned i=0;i<n/sizeof(Dirent);i++) {
            if(list->num_objs==cap) {
                if(cap>=0x80000000U) { error=-10; goto fail; }
                cap=cap?cap*2:4;
                struct dirent *items=realloc(list->objs,cap*sizeof(*items));
                if(!items) goto fail;
                list->objs=items;
            }
            Dirent *src=&entries[i];
            struct dirent *dest=&list->objs[list->num_objs];
            dest->d_ino=list->num_objs++;
            dest->d_type=src->attr&IS_FOLDER;
            if(src->name[0]) strcpy(dest->d_name,src->name);
            else alias_name(dest->d_name,src->raw_name);
        }
    }
    k64_call(6,fd,0,0,0);
    return list;
fail:
    k64_call(6,fd,0,0,0);
    if(list) closedir(list);
    fs_error(error);
    return NULL;
}

/* Function 70.5 packs binary civil time, unlike the BCD clock. The
   calendar code already implements UTC conversion and leap years. */
static time_t bdfe_time(const unsigned char *p) {
    if(!p[4] || !p[5]) return 0;
    struct tm t={0};
    t.tm_year=(p[6]+256*p[7])-1900;
    t.tm_mon=p[5]-1;
    t.tm_mday=p[4];
    t.tm_hour=p[2];
    t.tm_min=p[1];
    t.tm_sec=p[0];
    return mktime(&t);
}

static int stat_path(const char *path,int directory,int pinned,long generation,struct stat *out) {
    /* One read obtains size, attributes and timestamps for the same
       directory entry. R9=0 omits the optional volume label. */
    struct {
        unsigned attributes,encoding;
        unsigned char created[8],accessed[8],modified[8];
        unsigned long size;
    } info;
    long rc=k64_call6(11,34|((long)pinned<<32),(long)path,(long)&info,sizeof info,generation,0);
    if(rc) return fs_error(rc);
    int dir=info.attributes&(16|8); /* directories and volume roots */
    if(!dir) {
        if(directory) {
            errno=ENOTDIR;
            return -1;
        }
        if((long)info.size<0) { errno=EOVERFLOW; return -1; }
    }

    /* As in the KTCC compiler, compare case-folded absolute names.
       An explicit 0:/ prefix denotes the same volume as /. */
    const unsigned char *p=(const unsigned char *)path;
    dev_t device=0;
    if(p[1]==':' && *p>='0' && *p<='9') {
        device=*p-'0';
        p+=2;
    }
    ino_t key=5381;
    while(*p) {
        unsigned c=*p++;
        if(c>='A' && c<='Z') c+='a'-'A';
        key=key*33+c;
    }
    out->st_dev=device;
    out->st_ino=key;
    out->st_mode=dir ? S_IFDIR|0555 : S_IFREG|0444;
    if(!(info.attributes&1)) out->st_mode|=0222;
    out->st_attr=info.attributes;
    out->st_size=dir?0:(long)info.size;
    out->st_ctime=bdfe_time(info.created);
    out->st_atime=bdfe_time(info.accessed);
    out->st_mtime=bdfe_time(info.modified);
    return 0;
}

int stat(const char *name,struct stat *out) {
    char path[PATH_MAX];
    if(!name || !out) { errno=EFAULT; return -1; }
    if(!*name) { errno=ENOENT; return -1; }
    int directory;
    if(__k64_resolve_path(path,name,&directory)<0) return -1;
    return stat_path(path,directory,0,0,out);
}

/* The BDFE time ABI stores a binary UTC date and time, with years in
   the FAT range. Pack both before submitting a single masked update. */
static int bdfe_store_time(unsigned char *out,time_t stamp) {
    struct tm tm;
    if(!gmtime_r(&stamp,&tm) || tm.tm_year<80 || tm.tm_year>207) {
        errno=EOVERFLOW;
        return -1;
    }
    out[0]=tm.tm_sec;
    out[1]=tm.tm_min;
    out[2]=tm.tm_hour;
    out[4]=tm.tm_mday;
    out[5]=tm.tm_mon+1;
    out[6]=tm.tm_year+1900;
    out[7]=(tm.tm_year+1900)>>8;
    return 0;
}

int utime(const char *name,const struct utimbuf *times) {
    char path[PATH_MAX];
    unsigned char info[32]={0};
    if(!name) { errno=EFAULT; return -1; }
    if(!*name) { errno=ENOENT; return -1; }
    int directory;
    if(__k64_resolve_path(path,name,&directory)<0) return -1;
    if(directory) {
        struct stat s;
        if(stat_path(path,1,0,0,&s)<0) return -1;
    }
    time_t at=times?times->actime:time(NULL);
    time_t mt=times?times->modtime:at;
    if(bdfe_store_time(info+16,at)<0 || bdfe_store_time(info+24,mt)<0) return -1;
    /* SET_BDFE, accessed and modified only. Keep attributes and creation. */
    long rc=k64_call6(11,35,(long)path,(long)info,sizeof info,0,4|8);
    return rc?fs_error(rc):0;
}

/* Newlib's KolibriOS access() uses existence for X_OK. DOS entries have
   no separate execute bit. Check the writable flag without opening a file
   for output, truncating it, or changing the caller's working directory. */
int access(const char *name,int mode) {
    if(mode&~(R_OK|W_OK|X_OK)) { errno=EINVAL; return -1; }
    struct stat s;
    if(stat(name,&s)<0) return -1;
    if(!S_ISDIR(s.st_mode) && (mode&W_OK) && !(s.st_mode&S_IWUSR)) {
        errno=EACCES;
        return -1;
    }
    return 0;
}

/* Standard descriptors may have been redirected to regular files.
   The kernel's endpoint query and the socket layer's seek probe check
   liveness without dequeuing data, flushing streams or seeking files. */
extern FILE *__k64_descriptor(int);
extern unsigned k64_terminal_pid(void);
extern long (*__k64_socket_io)(int,void *,size_t,int);
static int descriptor_mode(int fd,FILE *f) {
    if(f && f->flags) {
        if((f->flags&CON) || !(f->flags&ENDPOINT)) {
            unsigned rw=(f->flags>>FD_SHIFT)&(RD|WR);
            if(!rw) rw=f->flags&(RD|WR);
            return ((f->flags&CON)?S_IFCHR:S_IFREG) |
                   (rw&RD?S_IRUSR:0) | (rw&WR?S_IWUSR:0);
        }
    } else if((unsigned)fd>=0x7e000000) {
        if(__k64_socket_io) {
            int previous=errno;
            if(__k64_socket_io(fd,0,0,3)<0 && errno==ESPIPE) {
                errno=previous;
                return S_IFSOCK|S_IRUSR|S_IWUSR;
            }
        }
        errno=EBADF;
        return -1;
    }
    long rw=k64_call(10,89,fd,0,0);
    if(rw<=0) { errno=EBADF; return -1; }
    return (rw==3?S_IFSOCK:S_IFIFO) | (rw&RD?S_IRUSR:0) | (rw&WR?S_IWUSR:0);
}

int fstat(int fd,struct stat *out) {
    if(!out) { errno=EFAULT; return -1; }
    FILE *f=__k64_descriptor(fd);
    int mode=descriptor_mode(fd,f);
    if(mode<0) return -1;
    if(S_ISREG(mode)) return stat_path(f->path,0,1,f->generation,out);
    struct stat s={0};
    s.st_mode=mode;
    *out=s;
    return 0;
}

int isatty(int fd) {
    int mode=descriptor_mode(fd,__k64_descriptor(fd));
    if(mode<0) return 0;
    if(S_ISCHR(mode) && k64_terminal_pid()) return 1;
    errno=ENOTTY;
    return 0;
}
