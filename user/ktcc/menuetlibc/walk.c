/* K64 adaptation of DJ Delorie's glob.c. The build inserts the original
   Save list, duplicate suppression and comparator above this code. Replace
   DOS findfirst/findnext with snapshots preserving the full UTF-8 name. */
static int list_error(GlobSearch *s,int error) {
    int abort=s->error && s->error(*s->path?s->path:".",error);
    errno=error;
    if(error==ENOMEM) return GLOB_NOSPACE;
    return abort || (s->flags & GLOB_ERR) ? GLOB_ABORTED : 0;
}

static int save_match(GlobSearch *s,size_t len,int directory) {
    if(directory && (s->flags&GLOB_MARK) && len && s->path[len-1]!='/') {
        if(len+1>=PATH_MAX) return list_error(s,ENAMETOOLONG);
        s->path[len]='/';
        s->path[len+1]=0;
    }
    int rc=add(s,*s->path?s->path:".");
    s->path[len]=0;
    return rc?GLOB_NOSPACE:0;
}

/* '...' is the MenuetLibC recursive directory component. Never keep an
   entry pointer after closing its DIR, or descend through . and ... */
static int glob2(GlobSearch *s,const char *pattern,size_t len,unsigned depth) {
    if(depth>=256) return list_error(s,ENAMETOOLONG);
    while(*pattern=='/') ++pattern;
    if(!*pattern) return save_match(s,len,1);
    const char *end=pattern;
    int wildcard=0;
    while(*end && *end!='/') {
        if(*end=='*' || *end=='?' || *end=='[' || *end=='\\') wildcard=1;
        ++end;
    }
    size_t n=end-pattern;
    const char *rest=end+(*end!=0);
    int recursive=n==3 && !strncmp(pattern,"...",3);
    size_t base=len+(len && s->path[len-1]!='/');
    if(n>=PATH_MAX || base>=PATH_MAX) return list_error(s,ENAMETOOLONG);
    if(!wildcard && !recursive) {
        if(n>=PATH_MAX-base) return list_error(s,ENAMETOOLONG);
        if(base>len) s->path[len]='/';
        memcpy(s->path+base,pattern,n);
        s->path[base+n]=0;
        struct stat st;
        int rc=0;
        if(!stat(s->path,&st)) {
            int dir=S_ISDIR(st.st_mode);
            if(!*end) rc=save_match(s,base+n,dir);
            else if(dir) rc=glob2(s,rest,base+n,depth+1);
            else rc=list_error(s,ENOTDIR);
        } else if(*end || errno!=ENOENT) rc=list_error(s,errno);
        s->path[len]=0;
        return rc;
    }
    if(recursive) {
        int rc=glob2(s,rest,len,depth+1);
        if(rc) return rc;
    }
    DIR *dir=opendir(len?s->path:".");
    if(!dir) return list_error(s,errno);
    char *segment=malloc(n+1);
    if(!segment) { closedir(dir); return GLOB_NOSPACE; }
    memcpy(segment,pattern,n);
    segment[n]=0;
    int match_flags=FNM_PERIOD|FNM_NOCASE|FNM_PATHNAME;
    if(s->flags&GLOB_NOESCAPE) match_flags|=FNM_NOESCAPE;
    struct dirent *entry;
    int result=0;
    while(!result && (entry=readdir(dir))!=NULL) {
        const char *name=entry->d_name;
        int folder=entry->d_type==IS_FOLDER;
        if(!strcmp(name,".") || !strcmp(name,"..")) continue;
        if(recursive) {
            if(!folder || *name=='.') continue;
        } else if((*end && !folder) || fnmatch(segment,name,match_flags)) continue;
        size_t size=strlen(name);
        if(size>=PATH_MAX-base) { result=list_error(s,ENAMETOOLONG); continue; }
        if(base>len) s->path[len]='/';
        memcpy(s->path+base,name,size+1);
        if(recursive || *end)
            result=glob2(s,recursive?pattern:rest,base+size,depth+1);
        else result=save_match(s,base+size,folder);
        s->path[len]=0;
    }
    free(segment);
    closedir(dir);
    return result;
}

int glob(const char *pattern,int flags,int (*error)(const char *,int),glob_t *out) {
    GlobSearch search={0};
    search.error=error;
    search.flags=flags;
    size_t offset=(flags&GLOB_DOOFFS)?out->gl_offs:0;
    size_t old=0;
    if(flags&GLOB_APPEND) old=out->gl_pathc;
    else {
        out->gl_pathv=NULL;
        out->gl_pathc=0;
        out->gl_offs=offset;
    }
    int rc=0;
    size_t root=0;
    if(*pattern=='/') root=1;
    else if(*pattern>='0' && *pattern<='9' && pattern[1]==':' && pattern[2]=='/') root=3;
    memcpy(search.path,pattern,root);
    if(strlen(pattern)>=PATH_MAX) { errno=ENAMETOOLONG; return GLOB_ABORTED; }
    if(*pattern) rc=glob2(&search,pattern+root,root,0);
    if(!rc && !search.count) {
        if(!(flags&GLOB_NOCHECK)) return GLOB_NOMATCH;
        if(add(&search,pattern)) rc=GLOB_NOSPACE;
    }
    /* gl_pathc excludes the leading NULL slots. Append only commits after
       allocation succeeds, leaving any previous vector valid on failure. */
    size_t limit=(size_t)-1/sizeof(char *);
    if(offset>=limit || old>=limit-offset || search.count>=limit-offset-old)
        rc=GLOB_NOSPACE;
    char **v=NULL;
    if(!rc && !(v=realloc(out->gl_pathv,(offset+old+search.count+1)*sizeof(char *))))
        rc=GLOB_NOSPACE;
    size_t i=search.count;
    while(search.head) {
        Save *node=search.head;
        search.head=node->prev;
        if(rc) free(node->entry);
        else v[offset+old+--i]=node->entry;
        free(node);
    }
    if(rc) return rc;
    if(!old && offset) memset(v,0,offset*sizeof(char *));
    if(!(flags&GLOB_NOSORT)) qsort(v+offset+old,search.count,sizeof(char *),str_compare);
    out->gl_pathv=v;
    out->gl_pathc=old+search.count;
    v[offset+out->gl_pathc]=NULL;
    return 0;
}
