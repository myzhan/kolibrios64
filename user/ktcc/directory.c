/* KTCC libc.obj DIR snapshots backed by native UTF-8 directory descriptors. */
typedef unsigned long size_t;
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
