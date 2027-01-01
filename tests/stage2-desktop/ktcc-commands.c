/* Exercise the original Mesa option parser and MenuetLibC wildcard APIs. */
#include <unistd.h>
#include <getopt.h>
#include <fnmatch.h>
#include <glob.h>
#include <regex.h>
#include <stdio.h>
#include <string.h>
#include <errno.h>

#define CHECK(test) do { if (!(test)) { printf("command SDK line %d\n",__LINE__); return 1; } } while(0)

static int options(void) {
    char *a[]={"tool","-abarg","tail",NULL};
    CHECK(getopt(3,a,"ab:")=='a' && !optarg);
    CHECK(getopt(3,a,"ab:")=='b' && !strcmp(optarg,"arg"));
    CHECK(getopt(3,a,"ab:")==-1 && optind==2);
    int flag=0,index=-1;
    struct option opts[]={{"order",required_argument,NULL,'o'},
                          {"output",required_argument,NULL,'p'},
                          {"trace",optional_argument,NULL,'t'},
                          {"mark",no_argument,&flag,42},{NULL,0,NULL,0}};
    char *b[]={"tool","file","--out=x","-q","--trace","--mark","--","-v",NULL};
    optind=0;
    CHECK(getopt_long(8,b,"q",opts,&index)=='p' && index==1 && !strcmp(optarg,"x"));
    CHECK(getopt_long(8,b,"q",opts,&index)=='q');
    CHECK(getopt_long(8,b,"q",opts,&index)=='t' && !optarg);
    CHECK(getopt_long(8,b,"q",opts,&index)==0 && flag==42 && index==3);
    CHECK(getopt_long(8,b,"q",opts,&index)==-1 && optind==6);
    CHECK(!strcmp(b[6],"file") && !strcmp(b[7],"-v"));
    char *c[]={"tool","-order","up","--trace=2",NULL};
    optind=optreset=1;
    CHECK(getopt_long_only(4,c,"q",opts,NULL)=='o' && !strcmp(optarg,"up"));
    CHECK(getopt_long_only(4,c,"q",opts,NULL)=='t' && !strcmp(optarg,"2"));
    char *d[]={"tool","--o",NULL};
    opterr=optind=0;
    CHECK(getopt_long(2,d,"",opts,NULL)=='?' && optopt==0);
    char *e[]={"tool","-x",NULL};
    optind=0;
    CHECK(getopt(2,e,":x:")==':' && optopt=='x');
    char text[]="alpha,mode=wide,other=y", *p=text,*value;
    char *names[]={"alpha","mode",NULL};
    CHECK(getsubopt(&p,names,&value)==0 && !value && !strcmp(suboptarg,"alpha"));
    CHECK(getsubopt(&p,names,&value)==1 && !strcmp(value,"wide"));
    CHECK(getsubopt(&p,names,&value)==-1 && !strcmp(value,"other=y") && !*p);
    return 0;
}

static int reported;
static int report(const char *path,int cause) {
    reported=path && cause && !strcmp(path,"/none");
    return 1;
}

static int files(void) {
    CHECK(!fnmatch("*.C","name.c",FNM_CASEFOLD));
    CHECK(!fnmatch("[!0-9]?[a-z]","A7Z",FNM_NOCASE));
    CHECK(fnmatch("*","a/b",FNM_PATHNAME)==FNM_NOMATCH);
    CHECK(fnmatch("*x/*","abx/.a",FNM_PATHNAME|FNM_PERIOD)==FNM_NOMATCH);
    CHECK(!fnmatch("\\*","*",0));
    CHECK(fnmatch("\\*","*",FNM_NOESCAPE)==FNM_NOMATCH);
    glob_t g={0};
    g.gl_offs=2;
    CHECK(glob("/tree/*.txt",GLOB_DOOFFS,NULL,&g)==0 && g.gl_pathc==1);
    CHECK(!g.gl_pathv[0] && !g.gl_pathv[1] && !g.gl_pathv[3]);
    CHECK(!strcasecmp(g.gl_pathv[2],"/tree/root.txt"));
    CHECK(glob("/tree/s*/Long *.txt",GLOB_DOOFFS|GLOB_APPEND,NULL,&g)==0);
    CHECK(g.gl_pathc==2 && !g.gl_pathv[4]);
    CHECK(!strcasecmp(g.gl_pathv[3],"/tree/sub/Long 文件 name.txt"));
    CHECK(glob("/none/*",GLOB_DOOFFS|GLOB_APPEND,report,&g)==GLOB_ABORTED && reported);
    CHECK(g.gl_pathc==2 && !g.gl_pathv[4]);
    globfree(&g);
    CHECK(!g.gl_pathv && !g.gl_pathc);
    CHECK(!glob("/tree/.../*.txt",0,NULL,&g) && g.gl_pathc==2);
    CHECK(strcmp(g.gl_pathv[0],g.gl_pathv[1])<0);
    globfree(&g);
    CHECK(!glob("/tree/s*",GLOB_MARK|GLOB_NOSORT,NULL,&g) && g.gl_pathc==1);
    CHECK(!strcasecmp(g.gl_pathv[0],"/tree/sub/"));
    globfree(&g);
    CHECK(glob("/tree/missing.txt",0,NULL,&g)==GLOB_NOMATCH && !g.gl_pathv);
    CHECK(!glob("/tree/*.zzz",GLOB_NOCHECK,NULL,&g) && g.gl_pathc==1);
    CHECK(!strcmp(g.gl_pathv[0],"/tree/*.zzz"));
    globfree(&g);
    return 0;
}

static int expressions(void) {
    regex_t re;
    regmatch_t match[4];
    char pattern[96], input[96], message[32];
    const char bounded[]="ab.cd(";
    CHECK(sizeof(regoff_t)==8 && sizeof(regmatch_t)==16 && sizeof(regex_t)==32);
    CHECK(!regcomp(&re,"^(file|doc)-([[:digit:]]{2,4})$",REG_EXTENDED|REG_ICASE|REG_NEWLINE));
    CHECK(re.re_nsub==2 && !regexec(&re,"skip\nFILE-123\nend",4,match,0));
    CHECK(match[0].rm_so==5 && match[0].rm_eo==13);
    CHECK(match[1].rm_so==5 && match[1].rm_eo==9);
    CHECK(match[2].rm_so==10 && match[2].rm_eo==13);
    CHECK(match[3].rm_so==-1 && match[3].rm_eo==-1);
    CHECK(regexec(&re,"doc-12",0,NULL,REG_NOTBOL)==REG_NOMATCH);
    regfree(&re);

    CHECK(!regcomp(&re,"^\\([a-z]*\\):\\1$",REG_BASIC));
    CHECK(!regexec(&re,"abc:abc",2,match,0) && match[1].rm_eo==3);
    CHECK(regexec(&re,"abc:def",0,NULL,0)==REG_NOMATCH);
    regfree(&re);

    re.re_endp=bounded+5;
    CHECK(!regcomp(&re,bounded,REG_EXTENDED|REG_PEND));
    match[0].rm_so=2;
    match[0].rm_eo=7;
    CHECK(!regexec(&re,"xxab\0cdyy",1,match,REG_STARTEND));
    CHECK(match[0].rm_so==2 && match[0].rm_eo==7);
    regfree(&re);

    /* A dot per state avoids the literal substring shortcut. Include
       exactly 64 states (two end markers) and the first large matcher. */
    for(int n=29;n<=70;n++) {
        memset(pattern,'.',n);
        memset(input,'x',n);
        pattern[n]=input[n]=0;
        CHECK(!regcomp(&re,pattern,REG_EXTENDED));
        CHECK(!regexec(&re,input,1,match,0) && match[0].rm_eo==n);
        CHECK(regexec(&re,input+1,0,NULL,0)==REG_NOMATCH);
        regfree(&re);
    }
    CHECK(!regcomp(&re,"[x]",REG_NOSPEC|REG_NOSUB));
    CHECK(!regexec(&re,"a[x]",0,NULL,0));
    CHECK(regexec(&re,"x",0,NULL,0)==REG_NOMATCH);
    regfree(&re);
    CHECK(regcomp(&re,"(",REG_EXTENDED)==REG_EPAREN);
    CHECK(regerror(REG_EPAREN|REG_ITOA,&re,NULL,0)==sizeof("REG_EPAREN"));
    CHECK(regerror(REG_EPAREN|REG_ITOA,&re,message,4)==sizeof("REG_EPAREN"));
    CHECK(!strcmp(message,"REG"));
    CHECK(regerror(REG_EPAREN|REG_ITOA,&re,message,sizeof(message))==sizeof("REG_EPAREN"));
    CHECK(!strcmp(message,"REG_EPAREN"));
    return 0;
}

int main(void) {
    if(options() || files() || expressions()) return 1;
    puts("KTCC command SDK OK");
    return 0;
}
