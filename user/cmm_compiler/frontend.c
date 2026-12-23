/* Native C-- frontend for the K64 TinyCC backend. Token transformations
 * follow tools/cmm64.py. Never rewrite text inside a literal or comment. */
#include "bindings.inc"

typedef struct {
    char *text;
    unsigned length, capacity;
} CmmOutput;

static void cmm_copy(CmmOutput *dst,const char *s,unsigned n) {
    if (dst->length+n>=dst->capacity) {
        dst->capacity=(dst->length+n+1)*2;
        dst->text=tcc_realloc(dst->text,dst->capacity);
    }
    memcpy(dst->text+dst->length,s,n);
    dst->length+=n;
    dst->text[dst->length]=0;
}

static void cmm_put(CmmOutput *dst,const char *s) {
    cmm_copy(dst,s,strlen(s));
}

static int cmm_letter(int c) {
    return c=='_' || (c>='A' && c<='Z') || (c>='a' && c<='z');
}
static int cmm_ident(int c) {
    return cmm_letter(c) || (c>='0' && c<='9');
}
static const char *cmm_space(const char *p) {
    while (*p==' ' || *p=='\t' || *p=='\r') p++;
    return p;
}
static int cmm_word(const char *p,const char *s) {
    unsigned n=strlen(s);
    return !strncmp(p,s,n) && !cmm_ident(p[n]);
}
static const char *cmm_literal(CmmOutput *dst,const char *p) {
    int quote=*p;
    cmm_copy(dst,p++,1);
    while (*p && *p!=quote) {
        if (*p=='\\' && p[1]) { cmm_copy(dst,p,2); p+=2; }
        else if (*p=='\n') { cmm_put(dst,"\\n"); p++; }
        else if (*p=='\r') p++;
        else cmm_copy(dst,p++,1);
    }
    if (!*p) tcc_error("C--: unterminated literal");
    cmm_copy(dst,p++,1);
    return p;
}

// Library declarations come from the native bindings. Other includes
// remain visible to the preprocessor and use the caller's -I paths.
static const char *cmm_include(const char *p) {
    const char *s=cmm_space(p+1);
    if (!cmm_word(s,"include")) return p;
    s=cmm_space(s+7);
    if (*s!='"') return p;
    const char *end=strchr(++s,'"');
    if (!end) tcc_error("C--: missing closing quote in include");
    while (!strncmp(s,"../",3)) s+=3;
    if (strncmp(s,"lib/",4)) return p;
    static const char *const supported[]={
        "lib/gui.h","lib/fs.h","lib/kolibri.h","lib/mouse.h","lib/window.h",
        "lib/keyboard.h","lib/obj/console.h","lib/timers.h",NULL
    };
    for (int i=0;supported[i];i++) {
        if (strlen(supported[i])==(size_t)(end-s) && !memcmp(s,supported[i],end-s))
            return end+1;
    }
    tcc_error("C--: unsupported library include");
    return p;
}

static const char *cmm_token(CmmOutput *dst,const char *p) {
    const char *end=p+1;
    while (cmm_ident(*end)) end++;
    const char *q=cmm_space(end);
    static const char *const words[][2]={
        {"IF","if"},{"ELSE","else"},{"WHILE","while"},{"RETURN","return"},
        {"BREAK","break"},{"CONTINUE","continue"},{"SWITCH","switch"},
        {"CASE","case"},{"FOR","for"},{"stdcall",""},{"cdecl",""},
        {"main","cmm_entry"},{NULL,NULL}
    };
    if (cmm_word(p,"loop") && *q=='(' && *cmm_space(q+1)==')') {
        cmm_put(dst,"for(;;)");
        return cmm_space(q+1)+1;
    }
    if (cmm_word(p,"window") && cmm_letter(*q)) {
        const char *eq=q;
        while (cmm_ident(*eq)) eq++;
        eq=cmm_space(eq);
        if (*eq=='=' && cmm_word(cmm_space(eq+1),"0")) {
            cmm_copy(dst,p,eq-p);
            cmm_put(dst,"={0}");
            return cmm_space(eq+1)+1;
        }
    }
    if (*q=='.' && ((cmm_word(p,"sc") && cmm_word(q+1,"get")) ||
                     (cmm_word(p,"mouse") && cmm_word(q+1,"get")) ||
                     (cmm_word(p,"Timer") && cmm_word(q+1,"revise")))) {
        cmm_copy(dst,p,end-p);
        cmm_put(dst,"_");
        return q+1;
    }
    for (int i=0;words[i][0];i++) {
        if (cmm_word(p,words[i][0])) {
            cmm_put(dst,words[i][1]);
            return end;
        }
    }
    cmm_copy(dst,p,end-p);
    return end;
}

static char *cmm_translate(const char *p) {
    CmmOutput dst={0};
    cmm_put(&dst,cmm_bindings);
    cmm_put(&dst,"\n#line 1\n");
    int bol=1, brackets=0;
    char memory[128];
    static const char *const types[][2]={
        {"DSBYTE","byte"},{"DSWORD","word"},{"DSDWORD","dword"},{"DSQWORD","qword"}
    };
    while (*p) {
        if (*p=='\n') { bol=1; cmm_copy(&dst,p++,1); continue; }
        if (*p==' ' || *p=='\t' || *p=='\r') { cmm_copy(&dst,p++,1); continue; }
        if (*p=='/' && p[1]=='/') { while (*p && *p!='\n') p++; continue; }
        if (*p=='/' && p[1]=='*') {
            p+=2;
            cmm_put(&dst," ");
            while (*p && !(*p=='*' && p[1]=='/')) {
                if (*p=='\n') { cmm_put(&dst,"\n"); bol=1; }
                p++;
            }
            if (!*p) tcc_error("C--: unterminated comment");
            p+=2;
            continue;
        }
        if (*p=='"' || *p=='\'') p=cmm_literal(&dst,p);
        else if (*p=='#' && bol) {
            const char *after=cmm_include(p);
            if (after!=p) p=after;
            else cmm_copy(&dst,p++,1);
        } else if (*p=='#' && cmm_letter(p[1])) { cmm_put(&dst,"&"); p++; }
        else if (*p=='@' && cmm_letter(p[1])) p++;
        else if (*p==':' && bol && cmm_letter(p[1])) p++;
        else if (*p=='[') {
            if(brackets==128) tcc_error("C--: subscript nesting too deep");
            memory[brackets++]=0;
            cmm_copy(&dst,p++,1);
        } else if (*p==']' && brackets) {
            if(memory[--brackets]) cmm_put(&dst,")))");
            else cmm_copy(&dst,p,1);
            p++;
        } else if (cmm_letter(*p)) {
            int i;
            for(i=0;i<4;i++) if(cmm_word(p,types[i][0])) break;
            if(i==4) p=cmm_token(&dst,p);
            else {
                p=cmm_space(p+strlen(types[i][0]));
                if(*p!='[') tcc_error("C--: expected '[' after memory type");
                if(brackets==128) tcc_error("C--: subscript nesting too deep");
                memory[brackets++]=1;
                // All DS expressions are byte addresses, regardless of load width.
                cmm_put(&dst,"(*((volatile ");
                cmm_put(&dst,types[i][1]);
                cmm_put(&dst," *)(addr)(");
                p++;
            }
        }
        else cmm_copy(&dst,p++,1);
        bol=0;
    }
    cmm_put(&dst,"\nint main(int argc,char **argv){cmm_entry();return 0;}\n");
    return dst.text;
}

static int cmm_compile(TCCState *s,const char *path) {
    int fd=open(path,O_RDONLY);
    if (fd<0) tcc_error("cannot open '%s'",path);
    CmmOutput src={0};
    char piece[4096];
    for (;;) {
        long n=read(fd,piece,sizeof(piece));
        if (n<0) tcc_error("cannot read '%s'",path);
        if (!n) break;
        if (src.length+n>1024*1024) tcc_error("C-- source exceeds 1 MiB");
        cmm_copy(&src,piece,n);
    }
    close(fd);
    if (!src.length || strlen(src.text)!=src.length) tcc_error("invalid C-- source");
    char *translated=cmm_translate(src.text);
    tcc_free(src.text);
    int result=tcc_compile_string(s,translated);
    tcc_free(translated);
    return result;
}
