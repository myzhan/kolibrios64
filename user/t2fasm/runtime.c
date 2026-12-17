// Native console/file adapters for the original Borland TASM source filter.
#include "document-runtime.h"
#define stdin (&input_file)
#define fputs(s,f) write_string(f,s)
#define fputc(c,f) write_char(f,c)

static int isspace(int c) { return c==' ' || (c>=9 && c<=13); }
static void *memmove(void *dest,const void *src,size_t n) {
    char *d=dest;
    const char *s=src;
    if(d<s) return memcpy(dest,src,n);
    while(n) { --n; d[n]=s[n]; }
    return dest;
}

// Buffer each segment separately. Uninitialized data is emitted after
// I_END even when BSS and code were interleaved in the source.
static void emit_segment(FILE *segment) {
    for(Chunk *p=segment->first;p;) {
        for(int i=0;i<p->n;i++) write_char(stdout,p->data[i]);
        Chunk *next=p->next;
        free(p);
        p=next;
    }
}

static unsigned char buffer[4096];
static int pos,input_end,finished,skip_lf;
static int getch(void) {
    if(finished) return EOF;
    if(pos==input_end) {
        long n=stdin->path ? OS(5,stdin->fd,buffer,sizeof buffer,0) :
                             OS(14,0,buffer,sizeof buffer,0);
        if(n<0) fail("T2FASM: read failed\n");
        if(!n) { finished=1; return EOF; }
        input_end=n;
        pos=0;
    }
    int ch=buffer[pos++];
    if(!ch) fail("T2FASM: NUL in input\n");
    if(!stdin->path && (ch==4 || ch==26)) { finished=1; return EOF; }
    return ch;
}
static char *fgets(char *out,int cap,FILE *stream) {
    (void)stream;
    int n=0;
    for(;;) {
        int ch=getch();
        if(skip_lf) {
            skip_lf=0;
            if(ch=='\n') continue;
        }
        if(ch==EOF) {
            if(!n) return NULL;
            ch='\n';
        }
        if(ch=='\r') { ch='\n'; skip_lf=1; }
        if(!stdin->path) {
            if(ch==8) {
                if(n) { --n; write_string(stderr,"\b \b"); flush_console(); }
                continue;
            }
            write_char(stderr,ch);
            flush_console();
        }
        if(n>=cap-1) fail("T2FASM: line too long\n");
        out[n++]=ch;
        if(ch=='\n') break;
    }
    out[n]=0;
    return out;
}

// Preserve quoted constants. Only x87 ST(n) operands have their parentheses
// removed. In particular HIGH(expr), DUP(...) and a trailing "st(" are safe.
static void normalize(char *line) {
    int quote=0;
    char *out=line;
    for(char *s=line;*s;s++) {
        if(quote) {
            if(*s==quote) quote=0;
        } else if(*s=='\'' || *s=='"') quote=*s;
        else if(*s==';') {
            if(out==line) { *line=0; return; }
            *out++='\n';
            break;
        } else if((s==line || isspace(s[-1]) || s[-1]==',') &&
                  tolower(s[0])=='s' && tolower(s[1])=='t' && s[2]=='(' &&
                  s[3]>='0' && s[3]<='7' && s[4]==')') {
            *out++=s[0]; *out++=s[1]; *out++=s[3]; s+=4; continue;
        }
        *out++=*s;
    }
    *out=0;
}

static int convert(void);
static char args[4096];
int run_t2fasm(const char *raw) {
    const char *paths[2]={0};
    int count=0;
    if(raw && strlen(raw)>=sizeof args) fail("T2FASM: path too long\n");
    strcpy(args,raw?raw:"");
    char *p=args;
    for(;;) {
        while(isspace(*p)) p++;
        if(!*p) break;
        if(count==2) fail("Usage: t2fasm [input.asm|-] [output.asm|-]\n");
        int quoted=*p=='"';
        if(quoted) p++;
        paths[count++]=p;
        while(*p && (quoted?*p!='"':!isspace(*p))) p++;
        if(p==paths[count-1] || (quoted && !*p)) fail("T2FASM: invalid path\n");
        if(*p) *p++=0;
        if(quoted && *p && !isspace(*p)) fail("T2FASM: invalid path\n");
    }
    if(paths[0] && !strcmp(paths[0],"--help")) {
        write_string(stderr,"Usage: t2fasm [input.asm|-] [output.asm|-]\n"
                            "Console input ends with Ctrl+D. Output uses segment and define macros.\n");
        return 0;
    }
    if(paths[0] && strcmp(paths[0],"-")) {
        if(!fopen(paths[0],"r")) fail("T2FASM: cannot open input\n");
        stdin->path=paths[0];
    }
    if(!stdin->path) write_string(stderr,"T2FASM: enter source, Ctrl+D to finish\n");
    if(paths[1] && strcmp(paths[1],"-")) {
        if(stdin->path) {
            int i=0;
            while(paths[0][i] && tolower(paths[0][i])==tolower(paths[1][i])) i++;
            if(!paths[0][i] && !paths[1][i]) fail("T2FASM: choose another output path\n");
        }
        stdout->path=paths[1];
    }
    int rc=convert();
    if(stdin->path) fclose(stdin);
    if(stdout->path && !rc) {
        fclose(stdout);
        write_string(stderr,"Saved ");
        write_string(stderr,stdout->path);
        write_char(stderr,'\n');
    }
    flush_console();
    return rc;
}

// FASM instruction names and size specifiers are not available as symbols.
#define word t2_word
#define str t2_str
#define segment t2_segment
