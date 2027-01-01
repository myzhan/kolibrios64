/* Exercise the original Mesa option parser and MenuetLibC wildcard APIs. */
#include <unistd.h>
#include <getopt.h>
#include <fnmatch.h>
#include <glob.h>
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

int main(void) {
    if(options() || files()) return 1;
    puts("KTCC command SDK OK");
    return 0;
}
