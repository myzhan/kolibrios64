// Native C environment for Damian Gareth Walker's Tiny BASIC 1.0.4.
// Each process reads one source file and optionally emits a listing, C or a native program.
#include "document-runtime.h"
extern long load_bounded(const char *,void *,size_t);
extern int main(int,char **);

enum { SOURCE_LIMIT=65536, LINE_LIMIT=1024, ARGUMENT_BYTES=4096 };
static char source[SOURCE_LIMIT+2], argument[ARGUMENT_BYTES];
static size_t position, length;
static char *arguments[34];
static FILE transformed;

void *tb_malloc(size_t n) {
    if (n>4*1024*1024) fail("Program too large.\n");
    void *p=malloc(n+16);
    if (!p) fail("Out of memory.\n");
    memset(p,0,n+16);
    return p;
}
void tb_free(void *p) {free(p);}
void *tb_realloc(void *p,size_t n) {
    if (!p) return tb_malloc(n);
    size_t old=((Block *)p)[-1].size;
    if (old<10) old=16UL<<old;
    if (n<=old-16) return p;
    size_t size=old;
    while (size<n) size*=2;
    void *q=tb_malloc(size);
    memcpy(q,p,old);
    free(p);
    return q;
}
size_t tb_strlen(const char *s) {return strlen(s);}
char *tb_strcat(char *s,const char *t) {return strcat(s,t);}
char *tb_strcpy(char *s,const char *t) {return strcpy(s,t);}
char *tb_strchr(const char *s,int c) {return strchr(s,c);}
int tb_strcmp(const char *s,const char *t) {return strcmp(s,t);}
int tb_strncmp(const char *s,const char *t,size_t n) {return strncmp(s,t,n);}
int tb_toupper(int c) {return toupper(c);}
int tb_atoi(const char *s) {
    int n=0;
    for (;isdigit(*s);s++) {
        if (n>65535) return 65536;
        n=n*10+*s-'0';
    }
    return n;
}
int tb_sscanf(const char *s,const char *fmt,int *n) {
    if (!isdigit(*s) || strcmp(fmt,"%d")) return 0;
    *n=tb_atoi(s);
    while (isdigit(*s)) ++s;
    return !*s && *n<=65535;
}

void tb_printf(const char *fmt,...) {
    va_list ap;
    va_start(ap,fmt);format_to(stdout,fmt,ap);va_end(ap);
}
void tb_sprintf(char *dst,const char *fmt,...) {
    FILE sink={.str=dst};
    va_list ap;
    va_start(ap,fmt);format_to(&sink,fmt,ap);va_end(ap);
    *sink.str=0;
    if (!strcmp(fmt,"%5d ")) {
        for (int i=0;i<4 && dst[i]=='0';++i) dst[i]=' ';
    }
}
void tb_escape(char **s,const char *literal) {
    size_t at=strlen(*s);
    *s=tb_realloc(*s,at+2*strlen(literal)+1);
    char *out=*s+at;
    for (;*literal;++literal) {
        if (*literal=='%') *out++='%';
        if (*literal=='\\' || *literal=='"') *out++='\\';
        *out++=*literal;
    }
    *out=0;
}

FILE *tb_fopen(const char *path,const char *mode) {
    if (*mode=='w') {
        transformed.path=path;
        return &transformed;
    }
    long bytes=load_bounded(path,source,SOURCE_LIMIT);
    if (bytes==-10) fail("BASIC source exceeds 64 KiB.\n");
    if (bytes<0) return NULL;
    size_t cols=0;
    int depth=0,quoted=0;
    for (long i=0;i<bytes;i++) {
        char ch=source[i];
        if (!ch) fail("NUL in source.\n");
        if (ch=='\r') {
            if (i+1<bytes && source[i+1]=='\n') ++i;
            ch='\n';
        }
        if (ch=='\n') {cols=0;depth=quoted=0;}
        else if (++cols>LINE_LIMIT) fail("Line exceeds 1024 bytes.\n");
        if (ch=='"') quoted=!quoted;
        if (!quoted && ch=='(' && ++depth>24) fail("Too many nested parentheses.\n");
        if (!quoted && ch==')' && depth) --depth;
        source[length++]=ch;
    }
    if (length && source[length-1]!='\n') source[length++]='\n';
    return &input_file;
}
int tb_fgetc(FILE *f) {
    return position<length ? (unsigned char)source[position++] : EOF;
}
int tb_ungetc(int c,FILE *f) {
    if (c==EOF || !position) return EOF;
    source[--position]=c;
    return c;
}
void tb_fprintf(FILE *f,const char *fmt,const char *data) {
    if (f!=&transformed || strcmp(fmt,"%s")) fail("Invalid output stream.\n");
    if (OS(11,0,f->path,data,strlen(data))<0) fail("Cannot save output file.\n");
    tb_printf("Saved %s\n",f->path);
}
void tb_fclose(FILE *f) {
    if (f==&transformed) *f=(FILE){0};
}
_Noreturn void tb_exit(int status) {
    flush_console();
    quit(status);
}

int tb_getchar(void) {
    static unsigned char line[256];
    static int at,end;
    if (at==end) {
        at=end=0;
        flush_console();
        for (;;) {
            unsigned char ch;
            if (OS(14,0,&ch,1,0)!=1 || ch==4) tb_exit(1);
            if (ch=='\r') ch='\n';
            if (ch==8) {
                if (end) {--end;write_string(stdout,"\b \b");}
            } else if (ch=='\n' || (ch>=32 && end<255)) {
                line[end++]=ch;
                write_char(stdout,ch);
            }
            flush_console();
            if (ch=='\n') break;
        }
    }
    return line[at++];
}

// Drop only the final filename extension. Never overwrite a sibling
// file or a previous build through the automatically derived path.
void save_image(const char *path,const unsigned char *payload,unsigned bytes) {
    char *name=tb_malloc(strlen(path)+5);
    strcpy(name,path);
    char *component=name,*dot=NULL;
    for (char *p=name; *p; ++p) {
        if (*p=='/') {component=p+1;dot=NULL;}
        if (*p=='.' && p!=component) dot=p;
    }
    if (dot) *dot=0;
    else strcat(name,".out");
    if (strlen(name)>=ARGUMENT_BYTES || OS(11,5,name,payload,bytes)<0)
        fail("Cannot create executable. Check the destination and remove any previous build.\n");
    tb_printf("Saved %s\n", name);
}

// The upstream parser expects joined short options. Accept the spaced
// forms from the manual too, leaving the filename after a bare -O intact.
static int normalize_options(int argc) {
    int out=1;
    for (int i=1;i<argc;i++) {
        char *arg=arguments[i];
        if (!strcmp(arg,"--output")) {
            arguments[out++]="-Olst";
            continue;
        }
        if (arg[0]=='-' && arg[1] && !arg[2] && i+1<argc) {
            char *value=arguments[i+1];
            if (strchr("gnNo",arg[1]) ||
                (arg[1]=='O' && (!strcmp(value,"exe") || !strcmp(value,"lst") ||
                                 !strcmp(value,"c")))) {
                // Both tokens are in argument[]. Copy toward the start,
                // using the space formerly occupied by their separator.
                strcpy(arg+2,value);
                ++i;
            }
        }
        arguments[out++]=arg;
    }
    arguments[out]=NULL;
    return out;
}

int tb_main(const char *raw) {
    if (OS(14,2,0,0,0)!=1) {
        // Re-open the actual installation path, including the original
        // extensionless executable under /KOLIBRIOS/DEVELOP/TINYBASIC.
        const char prefix[]="--exec \"";
        strcpy(argument,prefix);
        long length=OS(10,31,argument+sizeof prefix-1,sizeof argument-sizeof prefix,0);
        if (length<0 || length+strlen(raw)+sizeof prefix+2>sizeof argument) return 1;
        strcpy(argument+sizeof prefix-1+length,"\" ");
        strcat(argument,raw);
        return OS(10,26,"/PROGRAMS/TERM.BIN",argument,0)<0;
    }
    strcpy(argument,raw);
    int argc=1;
    arguments[0]="tinybas";
    char *p=argument;
    unsigned long info[8];
    if ((*p=='/' || (isdigit(*p) && p[1]==':')) && !OS(8,p,info,0,0)) {
        arguments[argc++]=p;
        p+=strlen(p);
    }
    while (*p) {
        while (*p==' ' || *p=='\t') ++p;
        if (!*p) break;
        if (argc>=33) fail("Too many options.\n");
        int quote=*p=='"';
        if (quote) p++;
        arguments[argc++]=p;
        while (*p && (quote ? *p!='"' : *p!=' ' && *p!='\t')) p++;
        if (quote && !*p) fail("Unterminated path.\n");
        if (*p) *p++=0;
    }
    int status=main(normalize_options(argc),arguments);
    flush_console();
    return status;
}
