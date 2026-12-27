// Small-C Compiler, cc1.c and GETARG.C
// Copyright 1982, 1983, 1985, 1988 J. E. Hendrix
// Copyright 1998 H T Walheim. All rights reserved.
// KolibriOS port 2008 by jacekm.pl@gmail.com.
// Keep the Small C source model and pass C, never i386 instructions, to KTCC.
#include <stdbool.h>
#include <stddef.h>

// Native x86-64 syscalls return RAX and RDX, the two SysV result words.
typedef struct { long value, extra; } Result;
extern Result scc_sys(long service,long op,long a,long b,long c,long d,long e);
#define os(service,op,a,b,c) scc_sys(service,op,(long)(a),(long)(b),(long)(c),0,0).value
enum { PROCESS=10, FILE_OP=11, SYSTEM=13, CONSOLE=14 };
enum { BLOCK_ALLOC=48, WAIT_CHILD=11, SPAWN_CONSOLE=10, SPAWN_FOREGROUND=30, SPAWN_CHECKED=26 };
enum { REMOVE=2, BEGIN_FILE=6, APPEND_FILE=7, COMMIT_FILE=8, ABORT_FILE=9, READ_AT=31, FILE_INFO=34 };
typedef struct {
    unsigned attributes,encoding;
    unsigned long created,accessed,modified,size;
} FileInfo;
_Static_assert(sizeof(FileInfo)==40,"K64 file metadata");

static char *allocate(unsigned long bytes) {
    long base=os(PROCESS,BLOCK_ALLOC,bytes,0,0);
    return base<0 ? NULL : (char *)base;
}
static unsigned long length(const char *s) {
    const char *p=s;
    while (*p) ++p;
    return p-s;
}

enum { PATH_SIZE=512, SOURCE_MAX=256*1024, TEXT_MAX=SOURCE_MAX*2+2048 };
static char *source,*translated,*storage;
enum { DECL_MAX=65536 };
static char input[PATH_SIZE],output[PATH_SIZE],temp[20],command[4096];
static char log_lines[12][71];
static int row,col,attached,verbose,compiled;

static void report(const char *s) {
    int n=(int)length(s);
    if (attached) {
        while (n) {
            long r=os(CONSOLE,1,s,n>512 ? 512 : n,0);
            if (r<=0) return;
            s+=r;
            n-=(int)r;
        }
        return;
    }
    while (*s) {
        char c=*s++;
        if (c==13) continue;
        if (c==10 || col==70) {
            col=0;
            if (row==11) {
                for (int i=0;i<11;i++) for (int j=0;j<71;j++) log_lines[i][j]=log_lines[i+1][j];
            } else ++row;
            log_lines[row][0]=0;
            if (c==10) continue;
        }
        log_lines[row][col++]=c;
        log_lines[row][col]=0;
    }
}
static int error_msg(const char *s) { report("SCC: "); report(s); report("\r\n"); return 1; }
static bool append(char *dst,const char *src,int cap) {
    int n=(int)length(dst);
    while (*src) {
        if (n+1>=cap || *src==34 || (unsigned char)*src<32) return false;
        dst[n++]=*src++;
        dst[n]=0;
    }
    return true;
}
static bool argument(const char *s) {
    int n=(int)length(command);
    if (n+length(s)+4>sizeof(command)) return false;
    command[n++]=' '; command[n++]=34;
    while (*s) {
        if (*s==34 || (unsigned char)*s<32) return false;
        command[n++]=*s++;
    }
    command[n++]=34;
    command[n]=0;
    return true;
}
static bool same(const char *a,const char *b) {
    while (*a && *a==*b) { ++a; ++b; }
    return *a==*b;
}
static bool starts(const char *a,const char *b) {
    while (*b) if (*a++!=*b++) return false;
    return true;
}
static bool space(char c) { return c==' ' || c==9 || c==13; }
static bool ident(char c) { return c=='_' || (c>='0' && c<='9') || ((c|32)>='a' && (c|32)<='z'); }

// Preserve quoted filenames in the native command tail. Like cc1.c ask(),
// support attached -dNAME definitions and -m function monitoring.
static char *getarg(char **cursor) {
    char *p=*cursor;
    while (space(*p)) ++p;
    if (!*p) return NULL;
    char *start=p,*q=p;
    int quote=0;
    while (*p && (quote || !space(*p))) {
        if (*p==34) quote=!quote;
        else *q++=*p;
        ++p;
    }
    *cursor=p+!!*p;
    *q=0;
    return quote ? (char *)"" : start;
}
static bool ask(char *args) {
    char *p;
    while ((p=getarg(&args))) {
        if (!*p) return false;
        if (same(p,"-m") || same(p,"-M")) verbose=1;
        else if (starts(p,"-o")) {
            p=p[2] ? p+2 : getarg(&args);
            if (!p || !*p || *output || !append(output,p,PATH_SIZE)) return false;
        } else if (starts(p,"-D") || starts(p,"-d") || starts(p,"-I")) {
            if (p[1]=='d') p[1]='D';
            if (!argument(p)) return false;
            if (!p[2]) {
                p=getarg(&args);
                if (!p || !*p || !argument(p)) return false;
            }
        } else if (*p=='-' || *input || !append(input,p,PATH_SIZE)) return false;
    }
    return *input;
}
static bool paths(void) {
    int slash=0,dot=-1;
    for (int i=0;input[i];i++) {
        if (input[i]=='/') { slash=i+1; dot=-1; }
        if (input[i]=='.') dot=i;
    }
    if (dot<0) {
        dot=(int)length(input);
        if (!append(input,".C",PATH_SIZE)) return false;
    }
    if ((input[dot+1]|32)!='c' || input[dot+2] || dot==slash) return false;
    if (!*output) {
        for (int j=0;j<dot;j++) output[j]=input[j];
        output[dot]=0;
        if (!append(output,".BIN",PATH_SIZE)) return false;
    }
    int n=(int)length(output);
    // The backend sees a staging file. Do not let -o target source files.
    if (n<5 || output[n-4]!='.' || (output[n-3]|32)!='b' ||
        (output[n-2]|32)!='i' || (output[n-1]|32)!='n') return false;
    if (slash) {
        char dir[PATH_SIZE];
        for (int j=0;j<slash;j++) dir[j]=input[j];
        dir[slash]=0;
        if (!argument("-I") || !argument(dir)) return false;
    }
    return argument("-I/KOLIBRIOS/DEVELOP/SCC/EXAMPLE") && argument("-w") &&
           argument("-o") && argument(output);
}

// SCC's supplied startup and I_END markers describe the legacy loader, not
// executable user logic. Accept only that scaffold. KTCC emits its own
// native header and startup. Reject other #asm instead of dropping code.
static bool legacy_header(const char *s,const char *end) {
    const char *startup="use32org0x0db'MENUET01'dd0x01dd_mainddI_ENDdd0x100000dd0x7fff0dd0x0,0x0include'INTRINS.ASM'";
    while (s<end && (space(*s) || *s==10)) ++s;
    const char *expected=starts(s,"I_END:") ? "I_END:" : startup;
    while (s<end) {
        char c=*s++;
        if (space(c) || c==10) continue;
        if (!*expected || c!=*expected++) return false;
    }
    return !*expected;
}
static char *put(char *q,const char *s) { while (*s) *q++=*s++; return q; }
// cc1.c admits a call before a K&R definition with an implicit int
// result. Emit declarations before the unit so TinyCC gives such calls
// external linkage even when their first use is inside another function.
static const char *skip_space(const char *p) {
    while (space(*p) || *p==10) ++p;
    return p;
}
static bool old_definition(const char *p) {
    if (*p!='(') return false;
    p=skip_space(p+1);
    if (*p!=')') {
        for (;;) {
            if (!ident(*p)) return false;
            while (ident(*p)) ++p;
            p=skip_space(p);
            if (*p!=',') break;
            p=skip_space(p+1);
        }
    }
    if (*p!=')') return false;
    p=skip_space(p+1);
    return *p=='{' || starts(p,"int ") || starts(p,"char ") || starts(p,"unsigned ");
}
static int translate_source(void) {
    FileInfo info;
    if (!source) source=allocate(SOURCE_MAX+1);
    if (!storage) storage=allocate(TEXT_MAX+DECL_MAX);
    if (!source || !storage) return error_msg("out of memory");
    if (os(FILE_OP,FILE_INFO,input,&info,sizeof(info)) || (info.attributes&0x18)) return error_msg("cannot open source");
    if (info.size>SOURCE_MAX) return error_msg("source exceeds 256 KiB");
    if (!info.size || os(FILE_OP,READ_AT,input,source,info.size)) return error_msg("cannot read source");
    source[info.size]=0;
    if (length(source)!=info.size) return error_msg("binary source");
    translated=storage+DECL_MAX;
    char *q=put(translated,"#define main scc_main\n#define __SMALL_C__ 1\n"
        "#define YES 1\n#define NO 0\n#define CR 13\n#define LF 10\n#define BELL 7\n"
        "#define SPACE 32\n#define NEWLINE 10\n#define ERR (-2)\n");
    q=put(q,"#line 1\n");
    const char *p=source;
    int depth=0;
    bool bol=true,void_main=false,empty_main=false;
    while (*p) {
        if (*p==10 || space(*p)) { if (*p==10) bol=true; *q++=*p++; continue; }
        if (starts(p,"//")) { while (*p && *p!=10) *q++=*p++; continue; }
        if (starts(p,"/*")) {
            *q++=*p++; *q++=*p++;
            while (*p && !starts(p,"*/")) { if (*p==10) bol=true; *q++=*p++; }
            if (!*p) return error_msg("unterminated comment");
            *q++=*p++; *q++=*p++;
            continue;
        }
        if (bol && starts(p,"#asm") && !ident(p[4])) {
            const char *begin=p+4;
            p=begin;
            while (*p && !starts(p,"#endasm")) { if (*p==10) *q++=10; p++; }
            if (!*p || !legacy_header(begin,p)) return error_msg("unsupported #asm block");
            p+=7;
            continue;
        }
        bool top=bol && depth==0;
        bol=false;
        if (*p=='{') ++depth;
        if (*p=='}') --depth;
        if (*p==34 || *p==39) {
            char quote=*p;
            *q++=*p++;
            while (*p && *p!=quote) {
                if (*p==92 && p[1]) *q++=*p++;
                *q++=*p++;
            }
            if (*p) *q++=*p++;
        } else if (ident(*p)) {
            const char *first=p;
            while (ident(*p)) ++p;
            const char *next=p;
            while (space(*next) || *next==10) ++next;
            if (p-first==4 && starts(first,"main") && *next=='(') {
                const char *params=skip_space(next+1);
                empty_main=*params==')' || (starts(params,"void") && *skip_space(params+4)==')');
            } else if (top && old_definition(next)) {
                int n=(int)(p-first);
                if (translated-storage<n+8) return error_msg("too many function names");
                translated-=n+8;
                char *d=put(translated,"int ");
                for (int j=0;j<n;j++) *d++=first[j];
                put(d,"();\n");
            }
            if (p-first==4 && starts(first,"void") && starts(next,"main") && !ident(next[4])) void_main=true;
            // Small C uses int as the word holding both pointers and values.
            // Widen user tokens only, leaving KTCC's own headers untouched.
            if (p-first==3 && starts(first,"int")) q=put(q,"long");
            else while (first<p) *q++=*first++;
        } else *q++=*p++;
    }
    q=put(q,"\n#undef main\nint main(int argc,char **argv){");
    if (!void_main) q=put(q,"return ");
    q=put(q,empty_main ? "scc_main();" : "scc_main(argc,argv);");
    if (void_main) q=put(q,"return 0;");
    q=put(q,"}\n");
    *q=0;
    return 0;
}

// Create a private, exclusive source file. Commit only after the complete
// translation has been written, then remove it after the child terminates.
static int stage_source(void) {
    unsigned id=(unsigned)os(PROCESS,1,0,0,0);
    for (int trial=0;trial<32;trial++) {
        temp[0]='/'; temp[1]='S'; temp[2]='C';
        for (int j=0;j<6;j++) temp[3+j]="0123456789ABCDEF"[((id+trial)>>(4*j))&15];
        put(temp+9,".C")[0]=0;
        long rc=os(FILE_OP,BEGIN_FILE,temp,1,0);
        if (rc==-4) continue;
        if (rc) break;
        int n=(int)length(translated);
        for (int pos=0;pos<n && !rc;pos+=16384)
            rc=os(FILE_OP,APPEND_FILE,(translated+pos),n-pos>16384 ? 16384 : n-pos,0);
        if (!rc) rc=os(FILE_OP,COMMIT_FILE,temp,0,0);
        if (!rc) return 0;
        os(FILE_OP,ABORT_FILE,0,0,0);
        if (rc!=-4) break;
    }
    return error_msg("cannot create temporary source");
}
static int compile(void) {
    compiled=0;
    if (!paths()) return error_msg("expected .C input and .BIN output");
    if (verbose) { report("Compiling "); report(input); report("\r\n"); }
    if (translate_source() || stage_source()) return 1;
    long pid=-1;
    if (argument(temp)) pid=os(PROCESS,attached ? SPAWN_FOREGROUND : SPAWN_CONSOLE,"/PROGRAMS/TCC.BIN",command,0);
    if (pid>=0 && !attached) {
        char chunk[513];
        for (;;) {
            long n=os(CONSOLE,0,chunk,512,0);
            if (n<=0) break;
            chunk[n]=0;
            report(chunk);
        }
    }
    long result=-1;
    if (pid>=0) {
        Result wait=scc_sys(PROCESS,WAIT_CHILD,pid,0,0,0,0);
        if (!wait.value) result=wait.extra;
    }
    if (os(FILE_OP,REMOVE,temp,0,0)) report("SCC: cannot remove temporary source\r\n");
    if (result<0) return error_msg("cannot run TinyCC");
    if (result) return error_msg("compilation failed");
    report("SCC: "); report(output); report("\r\n");
    compiled=1;
    return 0;
}
