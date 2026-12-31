/* GETARG.C uses integer slots for argv and expects an eight-byte stride. */
#include "GETARG.C"
#undef int
#undef inline
#undef main
#undef fopen
#undef fclose
#undef fputs
#undef fputc
#undef fgetc
#undef fgets
#undef calloc
#include "cc.h"

#include <kolibri.h>

extern int __k64_absolute_path(char *, const char *);
extern long errflag, filearg;
static int failed, writing;
static char **inputs;
static char target[FILENAME_MAX];
enum { ASM_OUT = 10 };
static unsigned char buffer[16384];
static size_t used;

/* SCC writes individual characters. Submit complete blocks to one native
   transaction and leave the previous assembly intact after diagnostics. */
static void cancel_output(void) {
    if (writing) k64_call(11,9,0,0,0);
    writing = 0;
}

static void flush_output(void) {
    if (!failed && used && k64_call(11,7,(long)buffer,used,0)) failed = 1;
    used = 0;
}

static FILE *stream(long fd) {
    if (fd == 0) return stdin;
    if (fd == 1) return stdout;
    if (fd == 2) return stderr;
    if (fd <= ASM_OUT) exit(ERRCODE);
    return (FILE *)fd;
}

long scc_open(const char *path, const char *mode) {
    if (*mode == 'w') {
        if (k64_call(11,6,(long)target,0,0)) return 0;
        writing = 1;
        return ASM_OUT;
    }
    /* cc1 advances filearg before opening the next translation unit.
       Resolve quoted includes relative to that file, even after a switch. */
    const char *source = inputs[filearg];
    const char *slash = strrchr(source,'/');
    if (*path != '/' && slash) {
        size_t n = slash-source+1;
        char resolved[FILENAME_MAX];
        if (n+strlen(path)>=sizeof(resolved)) return 0;
        memcpy(resolved,source,n);
        strcpy(resolved+n,path);
        return (long)fopen(resolved,mode);
    }
    return (long)fopen(path,mode);
}

long scc_close(long fd) {
    if (fd == ASM_OUT) {
        flush_output();
        if (!failed && !k64_call(11,8,0,0,0)) {
            writing = 0;
            return 0;
        }
        failed = 1;
        cancel_output();
        return EOF;
    }
    FILE *f = stream(fd);
    if (f == stdout || f == stderr || f == stdin) return 0;
    if (ferror(f)) failed = 1;
    if (fclose(f)) failed = 1;
    return failed ? EOF : 0;
}

long scc_get(long fd) {
    return fgetc(stream(fd));
}

long scc_put(long c, long fd) {
    if (fd == ASM_OUT) {
        buffer[used++] = c;
        if (used == sizeof(buffer)) flush_output();
        return failed ? EOF : c;
    }
    int result = fputc(c,stream(fd));
    if (result == EOF) failed = 1;
    return result;
}

long scc_write(const char *s, long fd) {
    if (fd == ASM_OUT) {
        while (*s) scc_put((unsigned char)*s++,fd);
        return failed ? EOF : 0;
    }
    if (errflag && stream(fd) == stderr) failed = 1;
    int result = fputs(s,stream(fd));
    if (result == EOF) failed = 1;
    return result;
}

char *scc_line(char *s, long n, long fd) {
    FILE *f = stream(fd);
    if (!fgets(s,n,f)) return NULL;
    size_t len = strlen(s);
    if (len == n-1 && s[len-1] != '\n' && !feof(f)) {
        fprintf(stderr,"SCC: source line too long\n");
        exit(ERRCODE);
    }
    if (len >= 2 && s[len-2]=='\r' && s[len-1]=='\n') {
        s[len-2]='\n';
        s[len-1]=0;
    }
    /* doinclude copies the include name to a 30-byte array. */
    char *p = s+strspn(s," \t");
    if (!strncmp(p,"#include",8)) {
        p+=8;
        p+=strspn(p," \t");
        if (*p=='\"' || *p=='<') p++;
        if (strcspn(p,"\">\n")>=30) {
            fprintf(stderr,"SCC: include name too long\n");
            exit(ERRCODE);
        }
    }
    return s;
}

void *scc_buffer(long count, long size) {
    /* Allocate through cc1's actual end pointers, in host words. */
    if (count == STAGESIZE && size == 2*INTSIZE)
        size = 2*INTSIZE*sizeof(long);
    else if ((count == WQTABSZ && size == INTSIZE) ||
             (count == SWTABSZ && size == 1))
        size = sizeof(long);
    void *mem = calloc(count,size);
    if (!mem) exit(ERRCODE);
    return mem;
}

int main(int argc, char **argv) {
    /* The original parser treats '/' as a DOS option. Give it only the
       basename and retain full paths by argument number for scc_open. */
    int count = 1;
    const char *output_path = NULL;
    char automatic[LINESIZE+5], absolute[FILENAME_MAX];
    inputs = calloc(argc,sizeof(*inputs));
    if (!inputs || atexit(cancel_output)) return ERRCODE;
    automatic[0] = 0;
    for (int i=1;i<argc;i++) {
        char *arg = argv[i];
        if (!strcmp(arg,"-o")) {
            if (output_path || ++i == argc || !*argv[i]) goto usage;
            output_path = argv[i];
        } else if (*arg=='-') {
            if (strlen(arg)>=LINESIZE-3) goto usage;
            argv[count++] = arg;
        } else {
            char *leaf = strrchr(arg,'/');
            leaf = leaf ? leaf+1 : arg;
            size_t n = strcspn(leaf,".");
            if (!n || *leaf=='-' || strlen(leaf)>=LINESIZE-3 ||
                strlen(arg)>=FILENAME_MAX-3) goto usage;
            if (!automatic[0]) {
                memcpy(automatic,leaf,n);
                strcpy(automatic+n,".ASM");
            }
            inputs[count] = arg;
            argv[count++] = leaf;
        }
    }
    if (!automatic[0] || __k64_absolute_path(target,output_path ? output_path : automatic)<0)
        goto usage;
    for (int i=1;i<count;i++) if (inputs[i]) {
        char path[FILENAME_MAX];
        strcpy(path,inputs[i]);
        if (!strchr(argv[i],'.')) strcat(path,".C");
        if (__k64_absolute_path(absolute,path)<0 || !strcasecmp(absolute,target))
            goto usage;
    }
    scc_compile(count,(long *)argv);
    return failed || writing ? ERRCODE : 0;
usage:
    fprintf(stderr,"usage: scc file.c [more.c ...] [-o file.asm] [-m] [-a] [-no] [-d<id>]\n");
    return ERRCODE;
}
