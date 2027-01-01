/* Link the installed archive with -nostdlib. Every traced call must also
   appear as an undefined reference in this separately compiled ELF64 unit. */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <assert.h>
#include <ctype.h>
#include <errno.h>
#include <setjmp.h>
#include <math.h>
#include <time.h>
#include <sys/dirent.h>
#include <sys/socket.h>

/* libgen.h normally inlines these functions. */
extern char *basename(char *);
extern char *dirname(char *);

#define CALL(fn) (puts("\nCALL " #fn), fn)
#define DATA(sym) (puts("\nDATA " #sym), &(sym))
#define CHECK(expr) do { if (!(expr)) { printf("FAIL %d: %s errno=%d\n",__LINE__,#expr,errno); return 1; } } while (0)

static int numeric_order(const void *a, const void *b) {
    return *(const int *)a - *(const int *)b;
}

static int numbers(void) {
    char buf[64], *end;
    CHECK(CALL(abs)(-73)==73 && CALL(labs)(-4294967301L)==4294967301L);
    CHECK(CALL(llabs)(-8589934597LL)==8589934597LL);
    CHECK(CALL(atoi)(" +73")==73 && CALL(atol)("-4294967301")==-4294967301L);
    CHECK(CALL(atoll)("8589934597")==8589934597LL);
    CHECK(CALL(atof)("12.75")==12.75);
    CALL(itoa)(-2147483647-1,buf);
    CHECK(!strcmp(buf,"-2147483648"));
    CHECK(CALL(strtol)("0x100000001!",&end,0)==4294967297L && *end=='!');
    CHECK(CALL(strtof)("-1.25f",&end)==-1.25f && *end=='f');
    CHECK(CALL(strtod)("1.125e2d",&end)==112.5 && *end=='d');
    CHECK(CALL(strtold)("0.25L",&end)==0.25L && *end=='L');
    CALL(srand)(301);
    int n=CALL(rand)();
    srand(301);
    CHECK(n==rand() && n>=0);
    int *v=CALL(calloc)(7,sizeof *v);
    CHECK(v && (unsigned long)v>0xffffffffUL && !v[0] && !v[6]);
    v[4]=42;
    v=CALL(realloc)(v,16*sizeof *v);
    CHECK(v && v[4]==42);
    v[0]=23; v[1]=-9; v[2]=0;
    CALL(qsort)(v,3,sizeof *v,numeric_order);
    CHECK(v[0]==-9 && v[1]==0 && v[2]==23);
    CALL(free)(v);
    return 0;
}

static int strings(void) {
    char *p=CALL(malloc)(80);
    char b[32], tokens[]="a,,b";
    CHECK(p && CALL(strcpy)(p,"abc")==p && CALL(strlen)(p)==3);
    CHECK(CALL(strcat)(p,"42")==p && CALL(strcmp)(p,"abc42")==0);
    CHECK(CALL(strncat)(p,"xx!",2)==p && !strcmp(p,"abc42xx"));
    CHECK(CALL(strncmp)(p,"abc0",3)==0);
    CHECK(CALL(strncpy)(b,p,12)==b && !b[7] && !b[11]);
    CHECK(CALL(memcmp)(p,b,7)==0 && CALL(memchr)(p,'4',4)==p+3);
    CHECK(CALL(memccpy)(b,"ABC/D",'/',5)==b+4 && b[3]=='/' && b[4]=='2');
    CHECK(CALL(memcpy)(b,p,8)==b && !strcmp(p,b));
    CHECK(CALL(strchr)(p,'x')==p+5 && CALL(strrchr)(p,'x')==p+6);
    CHECK(CALL(strspn)(p,"bca")==3 && CALL(strcspn)(p,"24")==3);
    CHECK(CALL(strstr)(p,"42")==p+3 && CALL(strcoll)("a","b")<0);
    CHECK(CALL(strxfrm)(b,p,sizeof b)==7 && !strcmp(b,p));
    CHECK(CALL(strtok)(tokens,",")==tokens && !strcmp(strtok(NULL,","),"b"));
    char *dup=CALL(strdup)(p);
    CHECK(dup && dup!=p && !strcmp(CALL(strrev)(dup),"xx24cba"));
    free(dup);
    free(p);
    CHECK(CALL(toupper)('e')=='E' && CALL(tolower)('R')=='r');
    unsigned short (*table)[257]=DATA(__is);
    CHECK((*table)['A'+1]&__UPPER);
    CHECK((*table)['9'+1]&__DIGIT);
    CHECK(DATA(__errno)==&errno);
    CHECK(!fopen("/absent.c","rb") && __errno==ENOENT);
    CHECK(!strcmp(CALL(strerror)(__errno),"File not found"));
    errno=ENOENT;
    CALL(perror)("sdk-missing");
    char left[]="/usr/bin/tool/", right[]="/usr/bin/tool/";
    CHECK(!strcmp(CALL(basename)(left),"tool") && !strcmp(CALL(dirname)(right),"/usr/bin"));
    return 0;
}

static int directory(void) {
    char path[PATH_MAX];
    CHECK(!CALL(mkdir)("/sdkdir"));
    CALL(setcwd)("/sdkdir");
    CHECK(CALL(getcwd)(path,sizeof path)==path && strstr(path,"sdkdir"));
    FILE *f=fopen("sample","wb");
    CHECK(f && !fclose(f));
    DIR *dir=CALL(opendir)(".");
    CHECK(dir && CALL(telldir)(dir)==0);
    struct dirent *entry=CALL(readdir)(dir);
    CHECK(entry && !strcasecmp(entry->d_name,"sample"));
    unsigned mark=telldir(dir);
    CHECK(mark==1 && !readdir(dir));
    CALL(rewinddir)(dir);
    CHECK(!telldir(dir) && readdir(dir));
    CALL(seekdir)(dir,mark);
    CHECK(!readdir(dir) && !CALL(closedir)(dir));
    CHECK(!remove("sample"));
    setcwd("/");
    CHECK(!CALL(rmdir)("/sdkdir"));
    return 0;
}

static int write_args(FILE *f,const char *fmt,...) {
    char first[64], second[64];
    va_list args;
    va_start(args,fmt);
    int n=CALL(vfprintf)(f,fmt,args);
    va_end(args);
    va_start(args,fmt);
    int m=CALL(vsprintf)(first,fmt,args);
    va_end(args);
    va_start(args,fmt);
    int k=CALL(vsnprintf)(second,sizeof second,fmt,args);
    va_end(args);
    va_start(args,fmt);
    int j=CALL(vprintf)(fmt,args);
    va_end(args);
    CHECK(n==m && k==m && j==m && !strcmp(first,second) && !strcmp(first,"wide=4294967303\n"));
    return 0;
}

static int read_args(FILE *f,const char *fmt,...) {
    va_list args;
    va_start(args,fmt);
    int n=CALL(vfscanf)(f,fmt,args);
    va_end(args);
    CHECK(n==1);
    va_start(args,fmt);
    int m=CALL(vsscanf)("wide=4294967303",fmt,args);
    va_end(args);
    CHECK(m==1);
    return 0;
}

static int streams(void) {
    char path[L_tmpnam], buf[BUFSIZ], line[100];
    int n;
    long large=0;
    fpos_t pos;
    CHECK(CALL(tmpnam)(path)==path && path[0]);
    FILE *f=CALL(tmpfile)();
    CHECK(f && !CALL(setvbuf)(f,buf,_IOFBF,sizeof buf));
    CHECK(!write_args(f,"wide=%ld\n",4294967303L));
    CHECK(!CALL(fflush)(f) && CALL(ftell)(f)==16);
    CALL(rewind)(f);
    CHECK(CALL(fscanf)(f,"wide=%ld",&large)==1 && large==4294967303L);
    CHECK(!CALL(fseek)(f,0,SEEK_SET));
    large=0;
    CHECK(!read_args(f,"wide=%ld",&large) && large==4294967303L);
    CHECK(!CALL(fclose)(f));
    f=CALL(fopen)("/stream.txt","w+b");
    CHECK(f);
    CALL(setbuf)(f,NULL);
    CHECK(CALL(fputc)('A',f)=='A' && CALL(fputs)("BC\n",f)>=0);
    CHECK(!CALL(fgetpos)(f,&pos) && pos==4);
    CHECK(CALL(fprintf)(f,"%d",37)==2 && CALL(fwrite)("xyz",1,3,f)==3);
    CHECK(!CALL(fsetpos)(f,&pos) && CALL(fread)(line,1,5,f)==5 && !memcmp(line,"37xyz",5));
    CHECK(CALL(fgetc)(f)==EOF && CALL(feof)(f));
    CHECK(CALL(ungetc)('Z',f)=='Z' && !feof(f) && fgetc(f)=='Z');
    CHECK(CALL(freopen)("/stream.txt","rb",f)==f);
    CHECK(CALL(fgets)(line,sizeof line,f)==line && !strcmp(line,"ABC\n"));
    CHECK(fputc('!',f)==EOF && CALL(ferror)(f));
    CALL(clearerr)(f);
    CHECK(!ferror(f) && !feof(f) && !fclose(f));
    CHECK(!CALL(rename)("/stream.txt","/renamed.txt") && !CALL(remove)("/renamed.txt"));
    CHECK(CALL(snprintf)(line,4,"%s","abcdef")==6 && !strcmp(line,"abc"));
    CHECK(CALL(sprintf)(line,"val=%d",73)==6);
    CHECK(CALL(sscanf)(line,"val=%d",&n)==1 && n==73);
    CHECK(CALL(printf)("stdio %d\n",42)==9);
    CHECK(CALL(puts)("stdio OK")>=0);
    CALL(debug_printf)("KTCC SDK libc %d\n",42);
    return 0;
}

static int input(void) {
    char line[4096];
    int n=0;
    CHECK(CALL(getchar)()=='A');
    CHECK(CALL(gets)(line)==line && !strcmp(line,"sample"));
    CHECK(CALL(scanf)("%d",&n)==1 && n==431);
    return 0;
}

#define CLOSE(x,v) CHECK(fabs((x)-(v))<1e-12)
static int math_tests(void) {
    int exponent;
    double whole;
    long double whole80;
    CHECK(CALL(fabs)(-33.5)==33.5 && CALL(fmod)(-7,3)==-1);
    CHECK(CALL(floor)(-0.5)==-1 && CALL(ceil)(-0.5)==0 && CALL(round)(-0.5)==-1);
    CHECK(CALL(modf)(-3.25,&whole)==-0.25 && whole==-3);
    CHECK(CALL(modfl)(7.125L,&whole80)==0.125L && whole80==7);
    CHECK(CALL(frexp)(10,&exponent)==0.625 && exponent==4);
    CHECK(CALL(ldexp)(0.625,exponent)==10);
    CLOSE(CALL(hypot)(3,4),5);
    CLOSE(CALL(sqrt)(81),9);
    CLOSE(CALL(cos)(M_PI),-1);
    CLOSE(CALL(sin)(M_PI_2),1);
    CLOSE(CALL(tan)(M_PI_4),1);
    CLOSE(CALL(acos)(-1),M_PI);
    CLOSE(CALL(asin)(1),M_PI_2);
    CLOSE(CALL(atan)(1),M_PI_4);
    CLOSE(CALL(atan2)(1,-1),3*M_PI_4);
    CLOSE(CALL(acosh)(CALL(cosh)(1.25)),1.25);
    CLOSE(CALL(asinh)(CALL(sinh)(-1.25)),-1.25);
    CLOSE(CALL(atanh)(CALL(tanh)(0.75)),0.75);
    CLOSE(CALL(log)(CALL(exp)(-1.5)),-1.5);
    CLOSE(CALL(log2)(CALL(pow2)(12.25)),12.25);
    CLOSE(CALL(log10)(CALL(pow10)(2.5)),2.5);
    CLOSE(CALL(pow)(-3,3),-27);
    return 0;
}

static int sockets(void) {
    int a,b;
    char data[8];
    int first=CALL(socketpair)(&a,&b);
    CHECK(first==a && a>0 && b>0 && a!=b);
    CHECK(CALL(send)(a,"pair",4,0)==4 && CALL(recv)(b,data,4,0)==4 && !memcmp(data,"pair",4));
    CHECK(!CALL(close)(a) && !close(b));
    int listener=CALL(socket)(AF_INET,SOCK_STREAM,IPPROTO_TCP);
    int client=socket(AF_INET,SOCK_STREAM,0);
    struct sockaddr local={AF_INET,htons(32003),0x0100007f,0};
    optstruct option={SOL_SOCKET,SO_NONBLOCK,1,1};
    CHECK(listener>0 && client>0 && !CALL(setsockopt)(listener,&option));
    CHECK(!CALL(bind)(listener,&local,sizeof local) && !CALL(listen)(listener,1));
    CHECK(CALL(accept)(listener,NULL,0)<0 && errno==EWOULDBLOCK);
    CHECK(!CALL(connect)(client,&local,sizeof local));
    int peer=accept(listener,NULL,0);
    CHECK(peer>0 && send(client,"tcp",3,0)==3);
    CHECK(recv(peer,data,sizeof data,0)==3 && !memcmp(data,"tcp",3));
    CHECK(!close(peer) && !close(client) && !close(listener));
    return 0;
}

static int calendar(void) {
    struct tm leap={56,34,12,29,1,124};
    time_t now, stamp=CALL(mktime)(&leap);
    CHECK(stamp==1709210096 && CALL(clock)()>=0);
    CHECK(CALL(time)(&now)>0 && CALL(difftime)(stamp,stamp-75)==75);
    struct tm *t=CALL(localtime)(&stamp);
    CHECK(t && t->tm_yday==59 && t->tm_wday==4);
    CHECK(!strcmp(CALL(asctime)(t),"Thu Feb 29 12:34:56 2024\n"));
    char buf[32];
    CHECK(CALL(strftime)(buf,sizeof buf,"%Y-%m-%d",t)==10 && !strcmp(buf,"2024-02-29"));
    return 0;
}

static jmp_buf saved;
static void resume(void) { CALL(longjmp)(saved,37); }
static int context(void) {
    switch (CALL(setjmp)(saved)) {
    case 0: resume(); return 1;
    case 37: return 0;
    default: return 2;
    }
}
static void cleanup(void) { puts("ran cleanup"); }

int main(int argc,char **argv) {
    if (argc!=2) return 3;
    switch (argv[1][0]) {
    case 'n': return numbers();
    case 's': return strings();
    case 'd': return directory();
    case 'f': return streams();
    case 'i': return input();
    case 'm': return math_tests();
    case 'p': return sockets();
    case 't': return calendar();
    case 'j': return context();
    }
    CHECK(!CALL(atexit)(cleanup));
    switch (argv[1][0]) {
    case 'e': CALL(exit)(21); break;
    case 'q': CALL(_exit)(22); break;
    case 'a': CALL(abort)(); break;
    case 'b': CALL(__assert_fail)("libc-probe","test.c",42,"main"); break;
    }
    return 4;
}
