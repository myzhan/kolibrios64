/* Pass a length-delimited argv to the child in its private argument page.
 * There is no second shell parse, argv[0] keeps the source spelling and
 * the scratch executable contains neither arguments nor generated C from
 * the command line. Match __k64_start's shutdown and let the normal entry
 * template zero-extend the 32-bit return code. Loader errors are negative
 * 64-bit values, so WAIT can still distinguish them from main returning -1. */
static char *run_arguments(TCCState *s,char **argv) {
    char *args=tcc_malloc(4096);
    size_t pos=0;
    for(int i=0;argv[i];i++) {
        if(i>=129) tcc_error("too many -run arguments");
        size_t len=strlen(argv[i]);
        /* Two nonzero base-127 digits plus a writable terminator. */
        if(pos+len+3>=4096) tcc_error("-run arguments too long");
        args[pos++]=1+len/127;
        args[pos++]=1+len%127;
        memcpy(args+pos,argv[i],len);
        pos+=len;
        args[pos++]=' ';
    }
    args[pos]=0;
    if(tcc_compile_string(s,
            "int main(int,char **); void __run_atexit(void); void __k64_close_streams(void);"
            "extern int __argc; extern char __path[],__argv[];"
            "int __k64_run_start(char *p) {"
            " char *v[130],*d=__path; int n=0;"
            " while(p && *p) {"
            "  if(n==129 || !p[1]) return 1;"
            "  int len=((unsigned char)p[0]-1)*127+(unsigned char)p[1]-1;"
            "  p+=2; v[n++]=d;"
            "  while(len-- && *p) *d++=*p++;"
            "  if(*p++!=' ') return 1;"
            "  *d++=0; if(n==1) d=__argv;"
            " }"
            " if(!n) return 1;"
            " v[n]=0; __argc=n; int status=main(n,v);"
            " __run_atexit(); __k64_close_streams(); return status;"
            "}")) exit(1);
    return args;
}

static int run_native(const unsigned char *image,unsigned size,const char *args) {
#ifdef K64_HOST
    tcc_error("-run requires a KolibriOS64 guest");
    return 1;
#else
    /* SYS_MUTATE 5 is an atomic create-only write. Never overwrite a
     * previous run or a user file, even if the PID has been reused. */
    char path[24];
    unsigned pid=call(10,1,0,0,0);
    long rc=-4;
    for(unsigned i=0;i<64 && rc==-4;i++) {
        snprintf(path,sizeof(path),"KT%06X.TMP",(pid+i)&0xffffff);
        rc=call(11,5,path,image,size);
    }
    if(rc) tcc_error("-run cannot create temporary image (%ld)",rc);
    /* Foreground spawn loads lazily. Pin the directory entry until the
     * child exits, then release it before unlinking on every return path. */
    long fd=call(4,path,0,0,0);
    long child=fd<0?fd:call(10,30,path,args,0);
    NativeResult result={child,0};
    if(child>0) result=native_call(10,11,child,0,0);
    if(fd>=0) call(6,fd,0,0,0);
    if(call(11,2,path,0,0)) tcc_error("-run cannot remove '%s'",path);
    if(child<=0) tcc_error("-run cannot start program (%ld)",child);
    if(result.status) tcc_error("-run cannot wait for program (%ld)",result.status);
    if(result.value<0) tcc_error("-run program failed (%ld)",result.value);
    return (int)result.value;
#endif
}
