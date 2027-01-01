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
    /* The separately built upstream TinyCC driver shares this writer,
       but its original TCCState only has -MD and -MF. */
#ifdef K64_DEP_OPTIONS
    if(!s->k64_target_count) make_name(&rule,dest);
    for(int i=0;i<s->k64_target_count;i++) {
        const char *target=s->k64_targets[i];
        if(i) cstr_ccat(&rule,' ');
        if(*target=='Q') make_name(&rule,target+1);
        else cstr_cat(&rule,target+1,-1);
    }
#else
    make_name(&rule,dest);
#endif
    cstr_ccat(&rule,':');
    /* Preserve discovery order and emit each prerequisite once. Filtering
       before lookup lets a later user include of the same file survive. */
    unsigned capacity=8;
    while(capacity<2U*s->nb_target_deps) capacity*=2;
    const char **seen=tcc_mallocz(capacity*sizeof(*seen));
    CString phony;
    cstr_new(&phony);
    for(int i=0;i<s->nb_target_deps;i++) {
#ifdef K64_DEP_OPTIONS
        int kind=i<s->k64_dep_capacity?s->k64_dep_kind[i]:DEP_INPUT;
        if(s->k64_user_deps && kind==DEP_SYSTEM) continue;
        int add_phony=s->k64_phony && kind!=DEP_INPUT;
#else
        int add_phony=0;
#endif
        const char *path=s->target_deps[i];
        unsigned hash=0;
        for(const unsigned char *p=(const unsigned char *)path;*p;p++) hash=hash*31+*p;
        unsigned slot=hash&(capacity-1);
        while(seen[slot] && strcmp(seen[slot],path)) slot=(slot+1)&(capacity-1);
        if(seen[slot]) continue;
        seen[slot]=path;
        cstr_cat(&rule," \\\n ",-1);
        make_name(&rule,path);
        if(add_phony) {
            make_name(&phony,path);
            cstr_cat(&phony,":\n",-1);
        }
        if(rule.size+phony.size>=OBJECT_LIMIT) tcc_error("dependency file too large");
    }
    tcc_free(seen);
    cstr_ccat(&rule,'\n');
    if(phony.size) cstr_cat(&rule,phony.data,phony.size);
    cstr_free(&phony);
    if(rule.size>OBJECT_LIMIT-all->size) tcc_error("dependency file too large");
    all->data=tcc_realloc(all->data,all->size+rule.size+1);
    memcpy(all->data+all->size,rule.data,rule.size);
    all->size+=rule.size;
    all->data[all->size]=0;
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
