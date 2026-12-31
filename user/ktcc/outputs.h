/* Common K64 image, definition and dependency file publication. */
static char *with_suffix(const char *src,const char *suffix) {
    char *out=tcc_malloc(strlen(src)+strlen(suffix)+1);
    strcpy(out,src);
    char *dot=strrchr(out,'.'),*slash=strrchr(out,'/');
    if(dot&&(!slash||slash<dot)) *dot=0;
    return strcat(out,suffix);
}

static void make_name(CString *rule,const char *name) {
    for(;*name;name++) {
        if(*name=='$') cstr_ccat(rule,'$');
        if(strchr(" \t#:\\",*name)) cstr_ccat(rule,'\\');
        cstr_ccat(rule,*name);
    }
}

/* CString storage belongs to one TinyCC instance. Keep combined -MF
 * output in a separate buffer across tcc_delete() calls. */
typedef struct { unsigned char *data; size_t size; } DependencyFile;

static void append_dependencies(TCCState *s,const char *dest,DependencyFile *all) {
    CString rule;
    cstr_new(&rule);
    make_name(&rule,dest);
    cstr_ccat(&rule,':');
    for(int i=0;i<s->nb_target_deps;i++) {
        cstr_cat(&rule," \\\n ",-1);
        make_name(&rule,s->target_deps[i]);
    }
    cstr_ccat(&rule,'\n');
    if(rule.size>OBJECT_LIMIT-all->size) tcc_error("dependency file too large");
    all->data=tcc_realloc(all->data,all->size+rule.size);
    memcpy(all->data+all->size,rule.data,rule.size);
    all->size+=rule.size;
    cstr_free(&rule);
}

typedef struct {
    const char *path;
    unsigned char *data,*old;
    unsigned bytes,old_bytes;
} OutputFile;

static void save_sidecar(OutputFile *out) {
    struct stat st;
    if(stat(out->path,&st)<0) {
        if(errno==ENOENT) return;
        tcc_error("cannot check '%s'",out->path);
    }
    if(S_ISDIR(st.st_mode) || st.st_size<0 || st.st_size>OBJECT_LIMIT)
        tcc_error("cannot preserve '%s'",out->path);
    out->old_bytes=st.st_size;
    out->old=tcc_malloc(st.st_size+1);
    int fd=open(out->path,O_RDONLY);
    if(fd<0) tcc_error("cannot open '%s'",out->path);
    unsigned pos=0;
    while(pos<out->old_bytes) {
        unsigned left=out->old_bytes-pos;
        long n=read(fd,out->old+pos,left>4096?4096:left);
        if(n<=0) { close(fd); tcc_error("cannot read '%s'",out->path); }
        pos+=n;
    }
    close(fd);
}

/* A stream commit is atomic for one file. Prepare all sidecars first and
 * publish the executable last. Restore committed sidecars if a later write
 * fails. A device failure during rollback gets a separate diagnostic. */
static void publish_files(OutputFile *files,int count,const char *path,
                          unsigned char *image,unsigned len) {
    for(int i=0;i<count;i++) save_sidecar(&files[i]);
    files[count++]=(OutputFile){path,image,NULL,len};
    for(int i=0;i<count;i++) {
        if(!publish(files[i].path,files[i].data,files[i].bytes)) continue;
        for(int j=i-1;j>=0;j--) {
            OutputFile *out=&files[j];
            if(out->old?publish(out->path,out->old,out->old_bytes):call(11,2,out->path,0,0))
                fprintf(stderr,"tcc: cannot restore '%s'\r\n",out->path);
        }
        tcc_error("cannot save '%s'",files[i].path);
    }
}

static void publish_link(TCCState *s,const char *path,unsigned char *image,unsigned len,
                         const char *sidecar,unsigned char *data,unsigned bytes) {
    OutputFile files[3]={{sidecar,data,NULL,bytes}};
    int count=sidecar?1:0;
    if(s->gen_deps) {
        DependencyFile dep={0};
        append_dependencies(s,path,&dep);
        files[count++]=(OutputFile){s->deps_outfile,dep.data,NULL,dep.size};
    }
    publish_files(files,count,path,image,len);
}
