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
static const char *cmm_include(const char *p,int final) {
    const char *s=cmm_space(p+1);
    if (!cmm_word(s,"include")) return p;
    s=cmm_space(s+7);
    if (*s!='"') return p;
    const char *end=strchr(++s,'"');
    if (!end) tcc_error("C--: missing closing quote in include");
    while (!strncmp(s,"../",3) || !strncmp(s,"..\\",3)) s+=3;
    if (strncmp(s,"lib/",4) && strncmp(s,"lib\\",4)) return p;
    static const char *const supported[]={
        "lib/gui.h","lib/fs.h","lib/patterns/rgb.h","lib/clipboard.h","lib/kolibri.h","lib/mouse.h","lib/window.h",
        "lib/keyboard.h","lib/obj/console.h","lib/timers.h",
        "lib/io.h","lib/strings.h","lib/list_box.h","lib/gui/menu.h","lib/array.h","lib/collection.h",NULL
    };
    for (int i=0;supported[i];i++) {
        const char *a=s,*b=supported[i];
        while(a<end && *b && (*a=='\\'?'/':*a)==*b) { a++; b++; }
        if(a==end && !*b) return end+1;
    }
    if(final) tcc_error("C--: unsupported library include");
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

typedef struct CmmMember {
    struct CmmMember *next;
    const char *name,*object;
    unsigned len;
    int method;
} CmmMember;

typedef struct CmmClass {
    struct CmmClass *next;
    CmmMember *members;
    char name[];
} CmmClass;

static CmmClass *cmm_class(CmmClass *types,const char *p) {
    for(;types;types=types->next) if(cmm_word(p,types->name)) return types;
    return NULL;
}

static const char *cmm_object_type(CmmClass *types,const char *p) {
    CmmClass *cl=cmm_class(types,p);
    if(cl) return cl->name;
    for(int i=0;cmm_objects[i];i++)
        if(cmm_word(p,cmm_objects[i])) return cmm_objects[i];
    return NULL;
}

static int cmm_scalar(const char *p) {
    static const char *const types[]={"void","bool","byte","word","dword","qword","int","char",
                                      "float","double","addr","_rgb",NULL};
    for(int i=0;types[i];i++) if(cmm_word(p,types[i])) return 1;
    return 0;
}

// A C-- function can declare locals between ')' and '{'. Only move the
// brace if all intervening statements are well-formed local declarations.
static const char *cmm_body(CmmClass *classes,const char *p) {
    const char *q=cmm_skip(p);
    while(cmm_scalar(q) || cmm_object_type(classes,q)) {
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

/* A dword parameter used as a DS/ES address in i386 sources needs
   pointer width on K64. Keep the width of its scalar siblings intact. */
typedef struct CmmParam {
    struct CmmParam *next;
    const char *open,*name;
    unsigned long addresses;
    unsigned count;
} CmmParam;

typedef struct CmmVar {
    struct CmmVar *next;
    const char *name,*type;
    unsigned len,position;
    int address;
} CmmVar;

static const char *cmm_group(const char *,char);

static const char *cmm_memory(const char *p) {
    if((*p!='D' && *p!='E') || p[1]!='S') return NULL;
    // ES and DS rows of id2 in upstream/toka.cpp. Both address the
    // same flat memory on K64. Preserve the SPHINX access widths from
    // tokc.cpp:typesize even though native int and long are wider.
    static const char id2[2][9][9]={
        {"ESCHAR","ESBYTE","ESINT","ESWORD","ESLONG","ESDWORD","ESFLOAT","ESQWORD","ESDOUBLE"},
        {"DSCHAR","DSBYTE","DSINT","DSWORD","DSLONG","DSDWORD","DSFLOAT","DSQWORD","DSDOUBLE"}
    };
    static const char *const types[]={
        "signed char","byte","short","word","int","dword","float","qword","double"
    };
    for(int i=0;i<9;i++)
        if(cmm_word(p,id2[*p=='D'][i])) return types[i];
    return NULL;
}

static CmmVar *cmm_variable(CmmVar *vars,const char *name) {
    unsigned len=cmm_name_end(name)-name;
    for(;vars;vars=vars->next)
        if(vars->len==len && !memcmp(vars->name,name,len)) return vars;
    return NULL;
}

static void cmm_track(CmmVar **vars,const char *type,const char *name,unsigned position) {
    CmmVar *v=tcc_mallocz(sizeof(*v));
    v->name=name;
    v->len=cmm_name_end(name)-name;
    v->type=type;
    v->position=position;
    v->next=*vars;
    *vars=v;
}

static void cmm_addresses(CmmParam **functions,const char *name,const char *open,
                          const char *close,const char *body) {
    CmmVar *vars=NULL;
    const char *p=cmm_skip(open+1), *kind=NULL;
    unsigned count=0;
    while(p<close) {
        const char *comma=p;
        while(comma<close && *comma!=',') comma++;
        if(cmm_scalar(p)) {
            kind=p;
            p=cmm_skip(cmm_name_end(p));
        }
        count++;
        if(functions && kind && cmm_word(kind,"dword") && cmm_letter(*p) &&
           cmm_skip(cmm_name_end(p))==comma) cmm_track(&vars,kind,p,count);
        if(comma==close) break;
        p=cmm_skip(comma+1);
    }
    const char *limit=cmm_group(body,'}')-1;
    int depth=0;
    /* Only rewrite a separate local declaration. Arrays, struct members,
       packed records and casts must keep the width of their stored data. */
    for(p=close+1;p<limit;) {
        if(*p=='"' || *p=='\'') { p=cmm_skip_literal(p); continue; }
        if(*p=='{') depth++;
        if(*p=='}') depth--;
        if(!cmm_letter(*p)) { p++; continue; }
        const char *word=p;
        p=cmm_name_end(p);
        if(depth<=1 && cmm_word(word,"dword")) {
            const char *var=cmm_skip(p), *tail=cmm_skip(cmm_name_end(var));
            if(*tail=='=') {
                const char *value=cmm_skip(tail+1);
                if(*value=='#' && cmm_letter(value[1])) value++;
                tail=cmm_skip(cmm_name_end(value));
            }
            if(cmm_letter(*var) && *tail==';') cmm_track(&vars,word,var,0);
        }
        if(cmm_memory(word) && *cmm_skip(p)=='[') {
            const char *base=cmm_skip(cmm_skip(p)+1);
            const char *op=cmm_skip(cmm_name_end(base));
            CmmVar *v=cmm_variable(vars,base);
            if(v && (*op==']' || *op=='+' || *op=='-')) v->address=1;
        }
    }
    if(!vars) return;
    /* A one-past-end cursor is often only compared with a dereferenced
       cursor. A pointer difference, unlike an offset addition, is numeric. */
    for(p=close+1;p<limit;) {
        if(*p=='"' || *p=='\'') { p=cmm_skip_literal(p); continue; }
        if(!cmm_letter(*p)) { p++; continue; }
        const char *lhs=p;
        p=cmm_name_end(p);
        const char *eq=cmm_skip(p);
        if(*eq!='=' || eq[1]=='=') continue;
        const char *rhs=cmm_skip(eq+1),*op=cmm_skip(cmm_name_end(rhs));
        if(*op!='+' && *op!=';') continue;
        CmmVar *from=cmm_variable(vars,rhs),*to=cmm_variable(vars,lhs);
        if(from && from->address && to) to->address=1;
    }
    unsigned long mask=0;
    while(vars) {
        CmmVar *v=vars;
        vars=v->next;
        if(v->address) {
            if(!v->position) memcpy((char *)v->type,"addr ",5);
            else if(count<=64) mask|=1UL<<(v->position-1);
        }
        tcc_free(v);
    }
    if(mask) {
        CmmParam *fn=tcc_malloc(sizeof(*fn));
        *fn=(CmmParam){*functions,open,name,mask,count};
        *functions=fn;
    }
}

/* The original callers can pass strings directly as well as numeric
   #buffer addresses. Cast each inferred address once at the call site.
   Parenthesize the function name in the definition to bypass this macro. */
static void cmm_address_calls(CmmOutput *out,CmmParam *functions) {
    for(CmmParam *f=functions;f;f=f->next) {
        unsigned n=cmm_name_end(f->name)-f->name;
        cmm_put(out,"#define ");
        cmm_copy(out,f->name,n);
        cmm_put(out,"(");
        for(unsigned i=0;i<f->count;i++) {
            char arg[24];
            snprintf(arg,sizeof(arg),"%s__a%u",i?",":"",i);
            cmm_put(out,arg);
        }
        cmm_put(out,") (");
        cmm_copy(out,f->name,n);
        cmm_put(out,")(");
        for(unsigned i=0;i<f->count;i++) {
            char arg[24];
            if(i) cmm_put(out,",");
            if((f->addresses>>i)&1) cmm_put(out,"(addr)");
            snprintf(arg,sizeof(arg),"(__a%u)",i);
            cmm_put(out,arg);
        }
        cmm_put(out,")\n");
    }
}

// SPHINX allows a parameter to inherit the previous scalar type.
// Normalize in both the prototype and the definition, never at call sites.
static void cmm_signature(CmmOutput *out,const char *type,const char *open,const char *end,
                          CmmParam *functions,int definition) {
    const char *first=cmm_skip(open+1),*start=type,*prev=NULL;
    while(functions && functions->open!=open) functions=functions->next;
    unsigned long mask=functions?functions->addresses:0;
    if(mask && definition) {
        cmm_copy(out,type,functions->name-type);
        cmm_put(out,"(");
        cmm_copy(out,functions->name,open-functions->name);
        cmm_put(out,")");
        start=open;
    }
    while(first<end) {
        const char *comma=first;
        while(comma<end && *comma!=',') comma++;
        if(cmm_scalar(first)) {
            prev=first;
            if(mask&1) {
                cmm_copy(out,start,first-start);
                cmm_put(out,"addr");
                start=cmm_name_end(first);
            }
        } else if(prev && cmm_letter(*first) && cmm_skip(cmm_name_end(first))==comma) {
            cmm_copy(out,start,first-start);
            if(mask&1) cmm_put(out,"addr");
            else cmm_copy(out,prev,cmm_name_end(prev)-prev);
            cmm_put(out," ");
            start=first;
        } else prev=NULL;
        if(comma==end) break;
        mask>>=1;
        first=cmm_skip(comma+1);
    }
    cmm_copy(out,start,end+1-start);
}

static int cmm_declarations(CmmOutput *out,char *src,CmmClass *classes,CmmParam **functions) {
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
        const char *body=cmm_body(classes,end+1);
        if(!body) continue;
        // Callbacks often precede the definition of the referenced function.
        if(!cmm_word(name,"main")) {
            if(local) cmm_put(out,"static ");
            cmm_addresses(functions,name,open,end,body);
            cmm_signature(out,type,open,end,*functions,0);
            cmm_put(out,";\n");
        } else {
            // SPHINX programs can receive the entire command tail as char *.
            const char *arg=cmm_skip(open+1);
            pass_param=arg!=end && !cmm_word(arg,"void");
            // Widen local DS/ES cursors in main, too. Its command tail
            // signature is fixed and must not acquire a call-site macro.
            cmm_addresses(NULL,name,open,end,body);
        }
        if(body!=cmm_skip(end+1)) {
            char *first=src+(end+1-src);
            memmove(first+1,first,body-end-1);
            *first='{';
        }
        p=end+1;
    }
    cmm_address_calls(out,*functions);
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

/* Skip one balanced group without interpreting quoted delimiters.
   Callers perform their own syntax checks on the token after the group. */
static const char *cmm_group(const char *p,char close) {
    char open=*p++;
    unsigned depth=1;
    while(*p) {
        if(*p=='"' || *p=='\'') { p=cmm_skip_literal(p); continue; }
        if(*p==close && !--depth) return p+1;
        if(*p==open) depth++;
        p++;
    }
    tcc_error("C--: unterminated '%c'",open);
    return p;
}

static void cmm_drop_classes(CmmClass *classes) {
    while(classes) {
        CmmClass *next=classes->next;
        while(classes->members) {
            CmmMember *m=classes->members;
            classes->members=m->next;
            tcc_free(m);
        }
        tcc_free(classes);
        classes=next;
    }
}

static CmmMember *cmm_member(CmmClass *cl,const char *p) {
    unsigned n=cmm_name_end(p)-p;
    for(CmmMember *m=cl->members;m;m=m->next)
        if(m->len==n && !memcmp(m->name,p,n)) return m;
    return NULL;
}

/* A C-- method prototype occupies no instance storage. Collect named,
   flat class members and omit only the method prototypes from the C
   struct. Leave ordinary C structs and function-pointer fields alone. */
static CmmClass *cmm_collect_classes(char *src) {
    CmmClass *classes=NULL;
    const char *p=src;
    while(*(p=cmm_skip(p))) {
        if(*p=='"' || *p=='\'') { p=cmm_skip_literal(p); continue; }
        if(!cmm_letter(*p)) { p++; continue; }
        const char *word=p;
        p=cmm_name_end(p);
        if(!cmm_word(word,"struct")) continue;
        const char *tag=cmm_skip(p), *end=cmm_name_end(tag), *body=cmm_skip(end);
        if(tag==end || *body!='{') continue;
        CmmClass *cl=tcc_mallocz(sizeof(*cl)+(end-tag)+1);
        memcpy(cl->name,tag,end-tag);
        int methods=0;
        p=cmm_skip(body+1);
        while(cmm_letter(*p)) {
            const char *decl=p, *type=cmm_object_type(classes,p);
            p=cmm_skip(cmm_name_end(p));
            for(;;) {
                while(*p=='*') p=cmm_skip(p+1);
                if(!cmm_letter(*p)) break;
                const char *field=p;
                p=cmm_name_end(p);
                CmmMember *m=tcc_mallocz(sizeof(*m));
                m->len=p-field;
                m->name=field;
                m->object=type;
                m->next=cl->members;
                cl->members=m;
                p=cmm_skip(p);
                if(*p=='(') {
                    p=cmm_skip(cmm_group(p,')'));
                    if(*p!=';') break;
                    m->method=1;
                    methods++;
                    /* Retain the name for lookup while erasing the prototype. */
                    char *name=tcc_malloc(m->len);
                    memcpy(name,field,m->len);
                    m->name=name;
                    for(char *q=(char *)decl;q<p;q++) if(*q!='\n') *q=' ';
                    break;
                }
                while(*p=='[') p=cmm_skip(cmm_group(p,']'));
                if(*p!=',') break;
                p=cmm_skip(p+1);
            }
            if(*p!=';') break;
            if(cl->members && cl->members->method) *(char *)p=' ';
            p=cmm_skip(p+1);
        }
        if(!methods) { cmm_drop_classes(cl); continue; }
        if(*p!='}') tcc_error("C--: unsupported class member in '%s'",cl->name);
        cl->next=classes;
        classes=cl;
    }
    return classes;
}

static void cmm_register(CmmObject **list,const char *name,const char *type,unsigned scope) {
    CmmObject *v=tcc_malloc(sizeof(*v));
    v->prev=*list; v->name=name; v->type=type;
    v->len=cmm_name_end(name)-name; v->scope=scope;
    *list=v;
}

/* Blank-parameter prototypes inside classes are completed from the
   qualified definitions. The normal forward-declaration pass then sees
   ordinary functions with a native pointer as the first argument. */
static char *cmm_lower_methods(char *src,CmmClass *classes) {
    CmmOutput out={0};
    CmmClass *owner=NULL;
    CmmObject *locals=NULL;
    int scope=0;
    const char *p=src,*start=src,*prev=src;
    while(*(p=cmm_skip(p))) {
        if(*p=='"' || *p=='\'') { prev=p; p=cmm_skip_literal(p); continue; }
        if(*p=='{') scope++;
        if(*p=='}' && scope) {
            cmm_pop_objects(&locals,scope);
            if(!--scope) owner=NULL;
        }
        if(!cmm_letter(*p)) { prev=p++; continue; }
        const char *word=p,*end=cmm_name_end(p),*op=cmm_skip(end);
        p=end;
        if(!scope && op[0]==':' && op[1]==':') {
            owner=cmm_class(classes,word);
            const char *name=cmm_skip(op+2), *open=cmm_skip(cmm_name_end(name));
            CmmMember *m=owner?cmm_member(owner,name):NULL;
            if(!m || !m->method || *open!='(') tcc_error("C--: undeclared method");
            const char *close=cmm_group(open,')')-1,*arg=cmm_skip(open+1);
            cmm_copy(&out,start,word-start);
            cmm_put(&out,owner->name);
            cmm_put(&out,"_");
            cmm_copy(&out,name,m->len);
            cmm_put(&out,"(");
            cmm_put(&out,owner->name);
            cmm_put(&out," *__cmm_self");
            if(arg!=close && !cmm_word(arg,"void")) {
                cmm_put(&out,",");
                cmm_copy(&out,arg,close-arg);
                /* Only the final identifier of each parameter is its name. */
                while(arg<close) {
                    const char *last=NULL;
                    while(arg<close && *arg!=',') {
                        if(cmm_letter(*arg)) { last=arg; arg=cmm_name_end(arg); }
                        else arg++;
                    }
                    if(last) cmm_register(&locals,last,NULL,1);
                    if(arg!=close) arg++;
                }
            }
            start=p=close;
        } else if(owner && *prev!='.' && !(prev>src && prev[-1]=='-' && *prev=='>')) {
            if(cmm_scalar(word) || cmm_object_type(classes,word)) {
                const char *local=op;
                while(*local=='*') local=cmm_skip(local+1);
                while(cmm_letter(*local)) {
                    cmm_register(&locals,local,NULL,scope?scope:1);
                    local=cmm_skip(cmm_name_end(local));
                    if(*local!=',') break;
                    local=cmm_skip(local+1);
                }
            }
            CmmMember *m=cmm_member(owner,word);
            for(CmmObject *v=locals;m && v;v=v->prev)
                if(v->len==m->len && !memcmp(v->name,word,m->len)) m=NULL;
            if(m) {
                cmm_copy(&out,start,word-start);
                if(m->method && *op=='(') {
                    cmm_put(&out,owner->name);
                    cmm_put(&out,"_");
                    cmm_copy(&out,word,m->len);
                    cmm_put(&out,"(__cmm_self");
                    if(*cmm_skip(op+1)!=')') cmm_put(&out,",");
                    start=p=op+1;
                } else if(m->object && *op=='.' && cmm_letter(*cmm_skip(op+1)) &&
                          *cmm_skip(cmm_name_end(cmm_skip(op+1)))=='(') {
                    const char *method=cmm_skip(op+1), *args=cmm_skip(cmm_name_end(method));
                    cmm_put(&out,m->object);
                    cmm_put(&out,"_");
                    cmm_copy(&out,method,cmm_name_end(method)-method);
                    cmm_put(&out,"(&__cmm_self->");
                    cmm_copy(&out,word,m->len);
                    if(*cmm_skip(args+1)!=')') cmm_put(&out,",");
                    start=p=args+1;
                } else {
                    cmm_put(&out,"__cmm_self->");
                    start=word;
                }
            }
        }
        prev=word;
    }
    cmm_pop_objects(&locals,0);
    cmm_copy(&out,start,p-start);
    return out.text;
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

/* SPHINX dword functions may return an explicit chain of accumulator
   computations. Do not infer an incoming register or cross branches. */
static int cmm_eax_result(const char *p) {
    int first=1;
    for(;;) {
        p=cmm_skip(p);
        if(*p=='}') return !first;
        if(!cmm_word(p,"EAX")) return 0;
        p=cmm_skip(p+3);
        if(!first) {
            if((*p=='<' || *p=='>') && p[1]==*p) p+=2;
            else if(*p && strchr("+-*/%&|^",*p)) p++;
        }
        if(*p!='=' || p[1]=='=') return 0;
        first=0;
        p++;
        while(*p && *p!=';') {
            if(*p=='{' || *p=='}') return 0;
            if(*p=='\'' || *p=='"') p=cmm_skip_literal(p);
            else p++;
        }
        if(!*p) return 0;
        p++;
    }
}

static const char *cmm_lvalue(const char *p) {
    if(!cmm_letter(*p)) return p;
    p=cmm_skip(cmm_name_end(p));
    for(;;) {
        if(*p=='[') p=cmm_skip(cmm_group(p,']'));
        else if(*p=='.' || (*p=='-' && p[1]=='>')) {
            p=cmm_skip(p+(*p=='.'?1:2));
            if(!cmm_letter(*p)) return p;
            p=cmm_skip(cmm_name_end(p));
        } else return p;
    }
}

static const char *cmm_token(CmmOutput *dst,const char *p,CmmObject **list,
                             unsigned scope,int *parens,CmmClass *classes,int *implicit,CmmParam *functions) {
    const char *end=p+1;
    while (cmm_ident(*end)) end++;
    const char *q=cmm_space(end);
    static const char *const words[][2]={
        {"IF","if"},{"ELSE","else"},{"WHILE","while"},{"RETURN","return"},
        {"BREAK","break"},{"CONTINUE","continue"},{"SWITCH","switch"},
        {"CASE","case"},{"FOR","for"},{"stdcall",""},{"cdecl",""},
        {"main","cmm_entry"},{NULL,NULL}
    };
    if (cmm_word(p,"calc") && *q=='(') return end;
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
                *implicit=cmm_word(p,"dword") && cmm_eax_result(cmm_skip(close+1)+1);
                cmm_signature(dst,p,open,close,functions,1);
                return close+1;
            }
        }
    }
    if(cmm_word(p,"io") && !strncmp(q,".dir.",5)) {
        cmm_put(dst,"cmm_dir_");
        return q+5;
    }
    const char *type=cmm_object_type(classes,p);
    const char *var=type?cmm_skip(q):q;
    if(type && *var=='{') var=cmm_skip(cmm_group(var,'}'));
    if(type || cmm_scalar(p)) {
        while(cmm_letter(*var)) {
            const char *tail=cmm_skip(cmm_name_end(var));
            if(*tail=='(') break;
            int array=*tail=='[';
            if(type || array) cmm_register(list,var,array?NULL:type,scope);
            if(type && !array && var==q && *tail=='=' && cmm_word(cmm_space(tail+1),"0")) {
                cmm_copy(dst,p,tail-p);
                cmm_put(dst,"={0}");
                return cmm_space(tail+1)+1;
            }
            while(*tail=='[') tail=cmm_skip(cmm_group(tail,']'));
            if(*tail!=',') break;
            var=cmm_skip(tail+1);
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
    cmm_strip_comments(src);
    CmmClass *classes=cmm_collect_classes(src);
    char *lowered=classes?cmm_lower_methods(src,classes):src;
    const char *p=lowered;
    // lib/patterns/rgb.h defines the global instance alongside its type.
    CmmObject *objects=tcc_malloc(sizeof(*objects));
    *objects=(CmmObject){NULL,"_rgb","rgb",3,0};
    unsigned scope=0;
    int depth=0, condition=0, invert=0, implicit=0;
    const char *exchanges=lowered;
    while((exchanges=strchr(exchanges,'>')) && exchanges[1]!='<') exchanges++;
    const char *exchange=NULL,*exchange_end=NULL;
    CmmOutput dst={0};
    if(cmm_class(classes,"_rgb")) cmm_put(&dst,"#define CMM_USER_RGB\n");
    cmm_put(&dst,cmm_bindings);
    cmm_put(&dst,"\n");
    CmmParam *functions=NULL;
    int pass_param=cmm_declarations(&dst,lowered,classes,&functions);
    cmm_put(&dst,"\n#line 1\n");
    int bol=1, brackets=0;
    char memory[128];
    while (*p) {
        if(p==exchange) { cmm_put(&dst,","); p+=2; continue; }
        if(p==exchange_end) {
            cmm_put(&dst,")");
            exchange=exchange_end=NULL;
        }
        if (*p=='\n') { bol=1; cmm_copy(&dst,p++,1); continue; }
        if (*p==' ' || *p=='\t' || *p=='\r') { cmm_copy(&dst,p++,1); continue; }
        if (*p=='"' || *p=='\'') p=cmm_literal(&dst,p);
        else if (*p=='?' && bol && cmm_word(p+1,"define")) {
            cmm_put(&dst,"#define");
            p+=7;
        } else if (*p=='#' && bol) {
            const char *after=cmm_include(p,1);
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
        else if (*p==':' && bol && cmm_letter(p[1])) {
            p++;
            /* A colon-prefixed string is an addressable byte table.
               Its #label denotes the bytes, not a pointer variable. */
            if(cmm_word(p,"dword")) {
                const char *name=cmm_skip(p+5), *eq=cmm_skip(cmm_name_end(name));
                if(cmm_letter(*name) && *eq=='=' && *cmm_skip(eq+1)=='"') {
                    cmm_register(&objects,name,NULL,scope);
                    cmm_put(&dst,"static char ");
                    cmm_copy(&dst,name,cmm_name_end(name)-name);
                    cmm_put(&dst,"[]");
                    p=eq;
                }
            }
        }
        else if (*p=='{') {
            scope++;
            cmm_copy(&dst,p++,1);
            if(scope==1 && implicit) cmm_put(&dst,"dword EAX;");
        } else if (*p=='}') {
            if(scope==1 && implicit) { cmm_put(&dst,"return EAX;"); implicit=0; }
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
        } else if (*p>='0' && *p<='9') {
            const char *digits=p;
            while(*digits=='0' || *digits=='1') digits++;
            if(digits!=p && (*digits=='b' || *digits=='B') && !cmm_ident(digits[1])) {
                cmm_put(&dst,"0b");
                cmm_copy(&dst,p,digits-p);
                p=digits+1;
            } else {
                const char *end=cmm_name_end(p);
                cmm_copy(&dst,p,end-p);
                p=end;
            }
        } else if (cmm_letter(*p)) {
            if(exchanges && !exchange) {
                const char *op=cmm_lvalue(p);
                if(op[0]=='>' && op[1]=='<') {
                    const char *rhs=cmm_skip(op+2);
                    exchange_end=cmm_lvalue(rhs);
                    if(rhs==exchange_end || *exchange_end!=';')
                        tcc_error("C--: expected writable exchange operands");
                    cmm_put(&dst,"CMM_EXCHANGE(");
                    exchange=op;
                }
            }
            const char *memory_type=cmm_memory(p);
            // IF (a) && (b) is a single short-circuit expression.
            if(!condition && (cmm_word(p,"IF") || cmm_word(p,"if") ||
               cmm_word(p,"WHILE") || cmm_word(p,"while")) &&
               *cmm_skip(cmm_name_end(p))=='(') {
                condition=depth+1;
                p=cmm_token(&dst,p,&objects,scope,&depth,classes,&implicit,functions);
                cmm_put(&dst,"(");
            } else if(!memory_type) p=cmm_token(&dst,p,&objects,scope,&depth,classes,&implicit,functions);
            else {
                const char *end=cmm_name_end(p);
                p=cmm_skip(end);
                if(*p!='[') tcc_error("C--: expected '[' after memory type");
                if(brackets==128) tcc_error("C--: subscript nesting too deep");
                memory[brackets++]=1;
                // All DS expressions are byte addresses, regardless of load width.
                cmm_put(&dst,"(*((volatile ");
                cmm_put(&dst,memory_type);
                cmm_put(&dst," *)(addr)(");
                cmm_copy(&dst,end,p-end);
                p++;
            }
        }
        else cmm_copy(&dst,p++,1);
        bol=0;
    }
    cmm_pop_objects(&objects,0);
    while(functions) {
        CmmParam *next=functions->next;
        tcc_free(functions);
        functions=next;
    }
    cmm_drop_classes(classes);
    if(lowered!=src) tcc_free(lowered);
    cmm_put(&dst,"\nint main(int argc,char **argv){cmm_args(argc,argv);cmm_entry(");
    if(pass_param) cmm_put(&dst,"param");
    cmm_put(&dst,");return 0;}\n");
    return dst.text;
}

/* File-local C-- fragments have to go through the same translator
   as their caller. TinyCC handles the remaining C includes and macros. */
static const char *canonical(const char *,char *);
enum { CMM_INCLUDE_DEPTH=16, CMM_SOURCE_LIMIT=1024*1024 };
typedef struct {
    TCCState *state;
    CmmOutput src;
    unsigned bytes;
    char *active[CMM_INCLUDE_DEPTH];
} CmmSources;

static char *cmm_read_source(CmmSources *files,int fd,const char *path) {
    CmmOutput src={0};
    char *piece=tcc_malloc(4096);
    for(;;) {
        long n=read(fd,piece,4096);
        if(n<0) tcc_error("cannot read '%s'",path);
        if(!n) break;
        files->bytes+=n;
        if(files->bytes>CMM_SOURCE_LIMIT) tcc_error("C-- source exceeds 1 MiB");
        cmm_copy(&src,piece,n);
    }
    close(fd);
    tcc_free(piece);
    if(!src.text) return tcc_strdup("");
    if(strlen(src.text)!=src.length) tcc_error("C--: NUL in '%s'",path);
    cmm_strip_comments(src.text);
    return src.text;
}

static void cmm_source(CmmSources *,int,const char *,unsigned);

static int cmm_local(CmmSources *files,const char *parent,const char *name,
                     unsigned n,unsigned depth) {
    const char *slash=strrchr(parent,'/');
    int absolute=*name=='/' || *name=='\\';
    char *path=tcc_malloc(4100);
    int found=0;
    for(int i=-1;i<files->state->nb_include_paths;i++) {
        const char *dir=i<0?parent:files->state->include_paths[i];
        unsigned prefix=i<0?(slash?slash-parent+1:0):strlen(dir);
        if(absolute) prefix=0;
        if(prefix+n+2>4096) tcc_error("C--: include path too long");
        memcpy(path,dir,prefix);
        if(prefix && path[prefix-1]!='/') path[prefix++]='/';
        for(unsigned j=0;j<n;j++) path[prefix+j]=name[j]=='\\'?'/':name[j];
        path[prefix+n]=0;
        int fd=open(path,O_RDONLY);
        if(fd>=0) {
            cmm_source(files,fd,path,depth+1);
            found=1;
            break;
        }
        if(absolute) break;
    }
    tcc_free(path);
    return found;
}

static void cmm_source(CmmSources *files,int fd,const char *path,unsigned depth) {
    if(depth==CMM_INCLUDE_DEPTH) tcc_error("C--: include nesting too deep");
    char *key=tcc_malloc(4100);
    canonical(path,key);
    for(unsigned i=0;i<depth;i++)
        if(!strcmp(files->active[i],key)) tcc_error("C--: recursive include '%s'",path);
    files->active[depth]=key;
    char *source=cmm_read_source(files,fd,path);
    const char *p=source,*start=p;
    while(*p) {
        if(*p=='\'' || *p=='"') { p=cmm_skip_literal(p); continue; }
        if(p==source || p[-1]=='\n') {
            const char *hash=cmm_space(p);
            if(*hash=='#' && cmm_word(cmm_space(hash+1),"include") &&
               cmm_include(hash,0)==hash) {
                const char *quote=cmm_space(cmm_space(hash+1)+7);
                if(*quote=='"') {
                    const char *end=quote+1;
                    while(*end && *end!='\n' && *end!='"') end++;
                    if(*end!='"' || end==quote+1) tcc_error("C--: invalid include");
                    cmm_copy(&files->src,start,p-start);
                    start=p;
                    if(cmm_local(files,path,quote+1,end-quote-1,depth)) {
                        cmm_put(&files->src,"\n");
                        start=p=end+1;
                        continue;
                    }
                }
            }
        }
        p++;
    }
    cmm_copy(&files->src,start,p-start);
    tcc_free(source);
    tcc_free(key);
}

static int cmm_compile(TCCState *s,const char *path) {
    int fd=open(path,O_RDONLY);
    if(fd<0) tcc_error("cannot open '%s'",path);
    CmmSources files={s};
    cmm_source(&files,fd,path,0);
    CmmOutput src=files.src;
    if(!src.length) tcc_error("invalid C-- source");
    char *translated=cmm_translate(src.text);
    tcc_free(src.text);
    int result=tcc_compile_string(s,translated);
    tcc_free(translated);
    return result;
}
