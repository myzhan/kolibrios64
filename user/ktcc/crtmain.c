/* Default C startup, separate from the libc functions used by raw entries. */
long k64_call(long,long,long,long,long);
char *strcpy(char *,const char *);
void __run_atexit(void);
void __k64_close_streams(void);

/* The original __argv is writable parameter storage. The argv pointer
 * vector is separate. Explicit ELF startup objects own these buffers when
 * present, including when this runtime is pulled from libc.a. */
__attribute__((weak)) char __path[4096];
__attribute__((weak)) char __argv[4096];
__attribute__((weak)) int __argc;
int main(int argc,char **argv);
int __k64_start(char *args) {
    char *argv[130];
    int argc=1;
    if (k64_call(10,31,(long)__path,sizeof(__path),0)<0) __path[0]=0;
    argv[0]=__path;
    if(args) strcpy(__argv,args);
    args=__argv;
    while(args&&*args&&argc<129) {
        while(*args==' '||*args=='\t') args++;
        if(!*args) break;
        int quoted=0;
        char *d=args;
        argv[argc++]=d;
        while(*args&&(quoted||(*args!=' '&&*args!='\t'))) {
            if (*args=='"') quoted=!quoted;
            else *d++=*args;
            args++;
        }
        if (*args) args++;
        *d=0;
    }
    argv[argc]=0;
    __argc=argc;
    int status=main(argc,argv);
    __run_atexit();
    __k64_close_streams();
    return status;
}
