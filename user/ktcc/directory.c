/* KTCC libc.obj DIR snapshots backed by native UTF-8 directory descriptors. */
long k64_call6(long,long,long,long,long,long,long);
int __k64_absolute_path(char *,const char *);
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

int stat(const char *name,struct stat *out) {
    char path[PATH_MAX];
    if(!name || !out) { errno=EFAULT; return -1; }
    if(!*name) { errno=ENOENT; return -1; }
    if(__k64_absolute_path(path,name)<0) return -1;

    /* One read obtains size, attributes and timestamps for the same
       directory entry. R9=0 omits the optional volume label. */
    struct {
        unsigned attributes,encoding;
        unsigned char created[8],accessed[8],modified[8];
        unsigned long size;
    } info;
    long rc=k64_call6(11,34,(long)path,(long)&info,sizeof info,0,0);
    if(rc) return fs_error(rc);
    int dir=info.attributes&(16|8); /* directories and volume roots */
    if(!dir) {
        size_t n=strlen(name);
        if(name[n-1]=='/' || (n>=2 && name[n-2]=='/' && name[n-1]=='.')) {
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
