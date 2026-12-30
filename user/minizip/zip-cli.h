/* Shared command-line boundary for the two programs/fs/minizip C tools.
   The desktop passes one bounded command string. The terminal consumes the
   executable token and forwards the rest of the string to its child. */
extern long native_call(long,long,long,long,long);
#define OS(n,a,b,c,d) native_call(n,(long)(a),(long)(b),(long)(c),(long)(d))
enum { SYS_PROCESS=10, SYS_CONSOLE=14, CON_INFO=2, CON_ATTACHED=1,
       SPAWN_CHECKED=26, EXEC_PATH=31, GET_CWD=75, PATH_BYTES=4096 };

static int length(const char *s)
{
    int n=0;
    while(s[n]) ++n;
    return n;
}

static void copy(char *to, const char *from)
{
    while((*to++=*from++)) {}
}

static int launch(char *line, const char *command)
{
    const char prefix[]="--exec \"";
    int head=sizeof(prefix)-1;
    copy(line,prefix);
    long n=OS(SYS_PROCESS,EXEC_PATH,line+head,PATH_BYTES-head,0);
    if(n<=0 || head+n+2+length(command)>=PATH_BYTES) return 1;
    for(int i=0;i<n;i++) if(line[head+i]=='"') return 1;
    line[head+n]='"';
    line[head+n+1]=' ';
    copy(line+head+n+2,command);
    return OS(SYS_PROCESS,SPAWN_CHECKED,"/PROGRAMS/TERM.BIN",line,0)<=0;
}

static int space(char c) { return c==' ' || c=='\t'; }

/* Compact complete tokens. Removing a separator or a pair of quotes pays
   for each terminator, so storage never exceeds the input argument page. */
static char *next_arg(const char **command, char **dst, int *option)
{
    const char *p=*command;
    while(space(*p)) p++;
    *command=p;
    if(!*p) return 0;
    char *word=*dst;
    int quoted=*p=='"';
    *option=*p=='-';
    if(quoted) p++;
    while(*p && *p!='"' && (quoted || !space(*p))) *(*dst)++=*p++;
    if(word==*dst || (quoted && *p++!='"') || (*p && !space(*p))) return 0;
    *(*dst)++=0;
    *command=p;
    return word;
}

/* Resolve the caller's paths once. ZIP member names remain relative to
   the input spelling, never to the working directory's absolute prefix. */
static int native_path(char *out, const char *name)
{
    int used=0;
    if(!*name) return 0;
    if(name[0]=='/' || name[1]==':') {
        if(name[0]!='/') {
            if(name[2]!='/') return 0;
            out[used++]=*name++;
            out[used++]=*name++;
        }
        out[used++]='/';
    } else {
        long bytes=OS(SYS_PROCESS,GET_CWD,out,PATH_BYTES,0);
        if(bytes<2 || bytes>PATH_BYTES) return 0;
        used=bytes-1;
    }
    int root=used>=3 && out[1]==':' ? 3 : 1;
    while(used>root && out[used-1]=='/') used--;
    while(*name) {
        if(*name=='/') { name++; continue; }
        const char *part=name;
        while(*name && *name!='/') name++;
        int n=name-part;
        if(n==1 && *part=='.') continue;
        if(n==2 && part[0]=='.' && part[1]=='.') {
            if(used==root) return 0;
            while(used>root && out[used-1]!='/') used--;
            if(used>root) used--;
            continue;
        }
        if(used+(used>root)+n>=PATH_BYTES) return 0;
        if(used>root) out[used++]='/';
        while(n--) out[used++]=*part++;
    }
    out[used]=0;
    return used;
}
