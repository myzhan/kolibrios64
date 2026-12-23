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
        "lib/gui.h","lib/fs.h","lib/patterns/rgb.h","lib/clipboard.h","lib/kolibri.h","lib/mouse.h","lib/window.h",
        "lib/keyboard.h","lib/obj/console.h","lib/timers.h",
        "lib/io.h","lib/strings.h","lib/list_box.h","lib/gui/menu.h","lib/array.h","lib/collection.h",NULL
    };
    for (int i=0;supported[i];i++) {
        if (strlen(supported[i])==(size_t)(end-s) && !memcmp(s,supported[i],end-s))
            return end+1;
    }
    tcc_error("C--: unsupported library include");
    return p;
}

static const char *cmm_skip(const char *p) {
    for (;;) {
        p=cmm_space(p);
        if (*p!='\n') return p;
        p++;
    }
}

static const char *cmm_name_end(const char *p) {
    while(cmm_ident(*p)) p++;
    return p;
}

static const char *cmm_skip_literal(const char *p) {
    int quote=*p++;
    while (*p && *p!=quote) {
        if (*p=='\\' && p[1]) p++;
        p++;
    }
    if (!*p) tcc_error("C--: unterminated literal");
    return p+1;
}

// Normalize comments once, preserving line numbers for diagnostics. This
// also lets declaration and condition lookahead ignore commented tokens.
static void cmm_strip_comments(char *p) {
    while(*p) {
        if (*p=='"' || *p=='\'') p=(char *)cmm_skip_literal(p);
        else if (*p=='/' && p[1]=='/') {
            while (*p && *p!='\n') *p++=' ';
        } else if (*p=='/' && p[1]=='*') {
            *p++=' '; *p++=' ';
            while (*p && !(*p=='*' && p[1]=='/')) {
                if (*p!='\n') *p=' ';
                p++;
            }
            if (!*p) tcc_error("C--: unterminated comment");
            *p++=' '; *p++=' ';
        } else p++;
    }
}

static const char *const cmm_objects[]={
    "window","Array","Dictionary","collection","collection_int","_rgb",NULL
};

static const char *cmm_object_type(const char *p) {
    for(int i=0;cmm_objects[i];i++)
        if(cmm_word(p,cmm_objects[i])) return cmm_objects[i];
    return NULL;
}

static int cmm_scalar(const char *p) {
    static const char *const types[]={"void","bool","byte","word","dword","qword","int","char","addr","_rgb",NULL};
    for(int i=0;types[i];i++) if(cmm_word(p,types[i])) return 1;
    return 0;
}

// A C-- function can declare locals between ')' and '{'. Only move the
// brace if all intervening statements are well-formed local declarations.
static const char *cmm_body(const char *p) {
    const char *q=cmm_skip(p);
    while(cmm_scalar(q) || cmm_object_type(q)) {
        q=cmm_skip(cmm_name_end(q));
        if(!cmm_letter(*q)) return NULL;
        q=cmm_skip(cmm_name_end(q));
        if(*q=='=') {
            q=cmm_skip(q+1);
            if(!cmm_ident(*q)) return NULL;
            q=cmm_skip(cmm_name_end(q));
        }
        if(*q!=';') return NULL;
        q=cmm_skip(q+1);
    }
    return *q=='{' ? q : NULL;
}

// SPHINX allows a parameter to inherit the previous scalar type.
// Normalize in both the prototype and the definition, never at call sites.
static void cmm_signature(CmmOutput *out,const char *type,const char *open,const char *end) {
    const char *first=cmm_skip(open+1),*start=type,*prev=NULL;
    while(first<end) {
        const char *comma=first;
        while(comma<end && *comma!=',') comma++;
        if(cmm_scalar(first)) prev=first;
        else if(prev && cmm_letter(*first) && cmm_skip(cmm_name_end(first))==comma) {
            cmm_copy(out,start,first-start);
            cmm_copy(out,prev,cmm_name_end(prev)-prev);
            cmm_put(out," ");
            start=first;
        } else prev=NULL;
        if(comma==end) break;
        first=cmm_skip(comma+1);
    }
    cmm_copy(out,start,end+1-start);
}

static int cmm_declarations(CmmOutput *out,char *src) {
    int pass_param=0;
    int depth=0;
    const char *p=src;
    while(*(p=cmm_skip(p))) {
        if(*p=='"' || *p=='\'') { p=cmm_skip_literal(p); continue; }
        if(*p=='{') { depth++; p++; continue; }
        if(*p=='}') { depth--; p++; continue; }
        if(!cmm_letter(*p)) { p++; continue; }
        const char *type=p;
        p=cmm_name_end(p);
        int local=!depth && cmm_word(type,"static");
        if(local) {
            type=cmm_skip(p);
            if(!cmm_scalar(type)) continue;
            p=cmm_name_end(type);
        }
        if(!depth && cmm_word(type,"struct")) {
            const char *tag=cmm_skip(p), *end=cmm_name_end(tag);
            if(cmm_letter(*tag) && *cmm_skip(end)=='{') {
                cmm_put(out,"typedef struct ");
                cmm_copy(out,tag,end-tag);
                cmm_put(out," ");
                cmm_copy(out,tag,end-tag);
                cmm_put(out,";\n");
            }
        }
        if(depth || !cmm_scalar(type)) continue;
        const char *name=cmm_skip(p);
        if(!cmm_letter(*name)) continue;
        const char *open=cmm_skip(cmm_name_end(name));
        if(*open!='(') continue;
        const char *end=cmm_skip(open+1);
        while(cmm_ident(*end) || *end==',' || *end=='*') end=cmm_skip(end+1);
        if(*end!=')') continue;
        const char *body=cmm_body(end+1);
        if(!body) continue;
        // Callbacks often precede the definition of the referenced function.
        if(!cmm_word(name,"main")) {
            if(local) cmm_put(out,"static ");
            cmm_signature(out,type,open,end);
            cmm_put(out,";\n");
        } else {
            // SPHINX programs can receive the entire command tail as char *.
            const char *arg=cmm_skip(open+1);
            pass_param=arg!=end && !cmm_word(arg,"void");
        }
        if(body!=cmm_skip(end+1)) {
            char *first=src+(end+1-src);
            memmove(first+1,first,body-end-1);
            *first='{';
        }
        p=end+1;
    }
    return pass_param;
}

typedef struct CmmObject {
    struct CmmObject *prev;
    const char *type,*name;
    unsigned len,scope;
} CmmObject;

static void cmm_pop_objects(CmmObject **list,unsigned scope) {
    while(*list && (*list)->scope>=scope) {
        CmmObject *old=*list;
        *list=old->prev;
        tcc_free(old);
    }
}

// Translate obj.method(args) to Type_method(&obj,args). Leave member
// accesses (including callback assignments) and ordinary C structs intact.
static const char *cmm_method(CmmOutput *out,const char *name,const char *dot,
                              CmmObject *list) {
    const char *method=cmm_skip(dot+1);
    const char *end=cmm_name_end(method),*args=cmm_skip(end);
    if(!cmm_letter(*method) || *args!='(') return NULL;
    unsigned n=cmm_name_end(name)-name;
    for(CmmObject *v=list;v;v=v->prev) {
        if(v->len!=n || memcmp(name,v->name,n)) continue;
        if(!v->type) return NULL;
        cmm_put(out,v->type);
        cmm_put(out,"_");
        cmm_copy(out,method,end-method);
        cmm_put(out,"(&");
        cmm_copy(out,name,n);
        if(*cmm_skip(args+1)!=')') cmm_put(out,",");
        return args+1;
    }
    return NULL;
}

static const char *cmm_token(CmmOutput *dst,const char *p,CmmObject **list,
                             unsigned scope,int *parens) {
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
    if(!scope && !*parens && cmm_scalar(p) && cmm_letter(*q) && !cmm_word(q,"main")) {
        const char *open=cmm_skip(cmm_name_end(q));
        if(*open=='(') {
            const char *close=cmm_skip(open+1);
            while(cmm_ident(*close) || *close==',' || *close=='*') close=cmm_skip(close+1);
            if(*close==')' && *cmm_skip(close+1)=='{') {
                cmm_signature(dst,p,open,close);
                return close+1;
            }
        }
    }
    if(cmm_word(p,"io") && !strncmp(q,".dir.",5)) {
        cmm_put(dst,"cmm_dir_");
        return q+5;
    }
    const char *type=cmm_object_type(p);
    if (type && *cmm_space(cmm_name_end(q))=='[') type=NULL;
    if (cmm_letter(*q) && (type || (cmm_scalar(p) && *cmm_space(cmm_name_end(q))=='['))) {
        CmmObject *v=tcc_malloc(sizeof(*v));
        v->prev=*list; v->name=q; v->type=type;
        v->len=cmm_name_end(q)-q; v->scope=scope;
        *list=v;
        if (!type) { cmm_copy(dst,p,end-p); return end; }
        const char *eq=q;
        while (cmm_ident(*eq)) eq++;
        eq=cmm_space(eq);
        if (*eq=='=' && cmm_word(cmm_space(eq+1),"0")) {
            cmm_copy(dst,p,eq-p);
            cmm_put(dst,"={0}");
            return cmm_space(eq+1)+1;
        }
    }
    if (*q=='.') {
        const char *args=cmm_method(dst,p,q,*list);
        if(args) { (*parens)++; return args; }
    }
    if (*q=='.' && ((cmm_word(p,"sc") && cmm_word(q+1,"get")) ||
                     (cmm_word(p,"mouse") && cmm_word(q+1,"get")) ||
                     (cmm_word(p,"Timer") && cmm_word(q+1,"revise")) ||
                     (cmm_word(p,"io") && (cmm_word(q+1,"run") || cmm_word(q+1,"read_path"))))) {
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

static char *cmm_translate(char *src) {
    const char *p=src;
    // lib/patterns/rgb.h defines the global instance alongside its type.
    CmmObject *objects=tcc_malloc(sizeof(*objects));
    *objects=(CmmObject){NULL,"_rgb","rgb",3,0};
    unsigned scope=0;
    int depth=0, condition=0, invert=0;
    cmm_strip_comments(src);
    CmmOutput dst={0};
    cmm_put(&dst,cmm_bindings);
    cmm_put(&dst,"\n");
    int pass_param=cmm_declarations(&dst,src);
    cmm_put(&dst,"\n#line 1\n");
    int bol=1, brackets=0;
    char memory[128];
    static const char *const types[][2]={
        {"DSBYTE","byte"},{"DSWORD","word"},{"DSDWORD","dword"},{"DSQWORD","qword"}
    };
    while (*p) {
        if (*p=='\n') { bol=1; cmm_copy(&dst,p++,1); continue; }
        if (*p==' ' || *p=='\t' || *p=='\r') { cmm_copy(&dst,p++,1); continue; }
        if (*p=='"' || *p=='\'') p=cmm_literal(&dst,p);
        else if (*p=='#' && bol) {
            const char *after=cmm_include(p);
            if (after!=p) p=after;
            else cmm_copy(&dst,p++,1);
        } else if (*p=='#' && cmm_letter(p[1])) {
            // A buffer address is a full-width C-- integer. Preserve typed
            // function pointers for callbacks and ordinary member references.
            const char *name=p+1,*end=cmm_name_end(name),*tail=cmm_space(end);
            CmmObject *v=objects;
            while(v && (v->len!=end-name || memcmp(v->name,name,v->len))) v=v->prev;
            if(v && !v->type && *tail!='[' && *tail!='.') {
                cmm_put(&dst,"((addr)&");
                cmm_copy(&dst,name,end-name);
                cmm_put(&dst,")");
                p=end;
            } else { cmm_put(&dst,"&"); p++; }
        }
        else if (*p=='@' && cmm_letter(p[1])) p++;
        else if (*p==':' && bol && cmm_letter(p[1])) p++;
        else if (*p=='{') {
            scope++;
            cmm_copy(&dst,p++,1);
        } else if (*p=='}') {
            if(scope) cmm_pop_objects(&objects,scope--);
            cmm_copy(&dst,p++,1);
        } else if (*p=='(') {
            depth++;
            cmm_copy(&dst,p++,1);
            if(depth==condition && *cmm_skip(p)=='!') {
                const char *var=cmm_skip(cmm_skip(p)+1);
                const char *eq=cmm_skip(cmm_name_end(var));
                if(cmm_letter(*var) && *eq=='=' && eq[1]!='=') {
                    cmm_put(&dst,"!(");
                    p=var; invert=1;
                }
            }
        } else if (*p==')') {
            if(depth==condition && condition) {
                if(invert) { cmm_put(&dst,")"); invert=0; }
                const char *op=cmm_skip(p+1);
                if(!((*op=='&' || *op=='|') && op[1]==*op && *cmm_skip(op+2)=='(')) {
                    cmm_put(&dst,")");
                    condition=0;
                }
            }
            if(depth) depth--;
            cmm_copy(&dst,p++,1);
        } else if (*p=='[') {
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
            // IF (a) && (b) is a single short-circuit expression.
            if(!condition && (cmm_word(p,"IF") || cmm_word(p,"if") ||
               cmm_word(p,"WHILE") || cmm_word(p,"while")) &&
               *cmm_skip(cmm_name_end(p))=='(') {
                condition=depth+1;
                p=cmm_token(&dst,p,&objects,scope,&depth);
                cmm_put(&dst,"(");
            } else if(i==4) p=cmm_token(&dst,p,&objects,scope,&depth);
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
    cmm_pop_objects(&objects,0);
    cmm_put(&dst,"\nint main(int argc,char **argv){cmm_args(argc,argv);cmm_entry(");
    if(pass_param) cmm_put(&dst,"param");
    cmm_put(&dst,");return 0;}\n");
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
