#include "document-runtime.h"
#define out manual_output
#define label manual_label
#include "defs.h"

void *xmalloc(size_t n) {
    void *p=malloc(n);
    if(!p) fail("Out of memory\n");
    return p;
}
void *xrealloc(void *p,size_t n) {
    if(!p) return xmalloc(n);
    size_t available=((Block *)p)[-1].size;
    if(available<10) available=16UL<<available;
    if(n<=available) return p;
    void *q=xmalloc(n);
    memcpy(q,p,available);
    free(p);
    return q;
}
char *xstrdup(const char *s) {return strcpy(xmalloc(strlen(s)+1),s);}
static int isspace(int c) {return c==' ' || (c>=9 && c<=13);}
static int isupper(int c) {return c>='A' && c<='Z';}
static int islower(int c) {return c>='a' && c<='z';}
static int isalpha(int c) {return isupper(c) || islower(c);}
static int isalnum(int c) {return isalpha(c) || isdigit(c);}
static int ispunct(int c) {return c>32 && c<127 && !isalnum(c);}
static char *strstr(const char *s,const char *t) {
    size_t len=strlen(t);
    if(!len) return (char *)s;
    while(*s) {
        if(!strncmp(s,t,len)) return (char *)s;
        s++;
    }
    return NULL;
}
static char *strncpy(char *d,const char *s,size_t n) {
    for(size_t i=0;i<n;i++) d[i]=*s?*s++:0;
    return d;
}

static char *read_page(const char *path, int included) {
    unsigned long info[16];
    if(OS(8,path,info,0,0)<0 || (info[1]&16) || info[0]>(8UL<<20)) return NULL;
    FILE *f=fopen(path,"r");
    if(!f) return NULL;
    size_t size=info[0],pos=0;
    char *buf=xmalloc(size+16);
    buf[0]='\n';
    while(pos<size) {
        size_t n=fread(buf+1+pos,1,size-pos,f);
        if(!n) fail("Short read\n");
        pos+=n;
    }
    fclose(f);
    pos=1;
    for(size_t i=1;i<=size;i++) {
        if(!buf[i]) fail("Expected plain text\n");
        if(buf[i]!='\r') buf[pos++]=buf[i];
    }
    /* The original .so reader terminates with a newline instead of
       appending an extra paragraph. Preserve a final non-newline byte. */
    if(!included || buf[pos-1]!='\n') buf[pos++]='\n';
    memset(buf+pos,0,14);
    return buf;
}
static void include_page(char *name);
#include "abbrev.c"
#include "cgibase.c"
#include "strdefs.c"
#include "man2html.c"

static void include_page(char *name) {
    static unsigned nesting;
    if(++nesting>16) fail("Too many nested includes\n");
    while(isspace(*name)) name++;
    size_t len=strlen(name);
    while(len && isspace(name[len-1])) name[--len]=0;
    if(!len) fail("Missing include path\n");
    char *parent=fname;
    size_t dir=0,prev=0;
    if(*name!='/') {
        for(size_t i=0;parent[i];i++) if(parent[i]=='/') {prev=dir;dir=i+1;}
        if(!strncmp(name,"man",3) && strchr(name,'/') &&
           dir>prev && !strncmp(parent+prev,"man",3)) dir=prev;
    }
    if(dir+len>=4096) fail("Include path too long\n");
    fname=xmalloc(dir+len+1);
    memcpy(fname,parent,dir);
    strcpy(fname+dir,name);
    char *page=read_page(fname,1);
    if(!page) fail("Cannot read included manual page\n");
    scan_troff(page+1,0,NULL);
    free(page);
    free(fname);
    fname=parent;
    nesting--;
}

static char args[4096],temp[4096]="/tmp0/1/";
_Noreturn void run_man2html(const char *raw) {
    char *paths[2]={0},*dst=args;
    int count=0;
    // Open forwards a single unquoted document path, including spaces.
    unsigned long stat[16];
    if(strchr(raw,' ') && !strchr(raw,'"') && OS(8,raw,stat,0,0)>=0) {
        paths[count++]=strcpy(args,raw);
        raw+=strlen(raw);
    }
    while(*raw) {
        while(isspace(*raw)) raw++;
        if(!*raw) break;
        if(count>=2) fail("Too many arguments\n");
        paths[count++]=dst;
        int quote=0;
        while(*raw && (quote || !isspace(*raw))) {
            if(*raw=='"') quote=!quote;
            else *dst++=*raw;
            raw++;
        }
        if(quote || !*paths[count-1]) fail("Invalid path\n");
        *dst++=0;
    }
    if(!count) fail("man2html 1.6f-1\nUsage: man2html input [output.html]\n");
    if(count==1) {
        char *base=paths[0];
        for(char *p=base;*p;p++) if(*p=='/') base=p+1;
        if(!*base || strlen(base)+14>sizeof temp) fail("Invalid filename\n");
        strcat(strcat(temp,base),".html");
        if(!(OS(13,73,0,0,0)&1) && OS(13,73,2,0,96)<0 && !(OS(13,73,0,0,0)&1))
            fail("Cannot mount temporary disk\n");
        unsigned long info[16];
        if(OS(8,"/tmp0/1",info,0,0)==-3 && OS(11,1,"/tmp0/1",0,0)<0)
            fail("Cannot create temporary directory\n");
        paths[1]=temp;
    }
    size_t i=0;
    while(paths[0][i] && tolower(paths[0][i])==tolower(paths[1][i])) i++;
    if(!paths[0][i] && !paths[1][i]) fail("Choose a different output path\n");
    out=stdout;
    out->path=paths[1];
    convert(paths[0]);
    fclose(out);
    out->path=NULL;
    if(count==1) {
        const char *viewer="/SYS/NETWORK/WEBVIEW";
        if(OS(8,viewer,stat,0,0)==-3) viewer="/PROGRAMS/WEBVIEW.BIN";
        if(OS(10,26,viewer,temp,0)<0) fail("Cannot launch WebView\n");
    }
    exit(0);
}
