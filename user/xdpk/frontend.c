/* XD Pascal for KolibriOS64. The language and sample programs follow
 * programs/develop/XDPascal/xdpk. Generate typed C for the embedded
 * x86-64 TinyCC backend. Nothing is written until the native link succeeds. */
#include "xp_runtime.inc"

typedef struct XPType XPType;
typedef struct XPParam XPParam;
typedef struct XPProc XPProc;
typedef struct XPSym XPSym;
typedef struct XPRef XPRef;
typedef struct { XPType *type; const char *code; int writable,known; long value; const char *extent,*literal; } XPExpr;
typedef struct { char *s; unsigned len,cap; } XPBuf;
enum { XP_END,XP_ID,XP_INT,XP_REAL,XP_LITERAL,XP_OP };
enum { XT_VOID,XT_INT,XT_BOOL,XT_CHAR,XT_REAL,XT_STR,XT_ARRAY,XT_OPEN,XT_RECORD,XT_FUNC,XT_ENUM,XT_POINTER,XT_FILE,XT_SET,XT_INTERFACE };
enum { XS_TYPE,XS_VAR,XS_CONST,XS_PROC };

struct XPParam {
    const char *name,*cname;
    XPType *type;
    int byref;
    const char *default_code;
    XPParam *next;
};
struct XPType {
    int kind;
    const char *cname;
    XPType *item;
    long low,high;
    XPParam *fields;
    const char *forward_name;
    XPType *unresolved;
};
struct XPRef { XPProc *target; XPRef *next; };
struct XPProc {
    const char *name,*cname,*signature;
    XPType *type;
    XPBuf body;
    XPRef *calls;
    XPProc *next;
    XPProc *parent;
    XPBuf bindings,temps;
    int live,forward,has_children,slots;
};
struct XPSym {
    const char *name;
    XPExpr expr;
    XPExpr *native_wrapper;
    XPProc *owner,*proc;
    XPSym *next;
    int kind,imported,slot,file_api;
    XPType *receiver;
    const char *method,*self;
};
typedef struct XPUnit {
    const char *name;
    XPSym *exports,*stop;
    int ready;
    struct XPUnit *next;
} XPUnit;
typedef struct {
    char *source;
    TCCState *compiler;
    XPUnit *units;
    XPSym *system;
    int interface,uses_mask,files,sets;
    const char *path,*cur,*word,*label;
    int token,line,token_line,depth,loops,gui,serial,crt,ini,network,dialog,libimg,tinygl;
    long number;
    XPBuf decls,storage,init;
    XPSym *symbols;
    XPProc *procs,*current,*program;
    XPType *integer,*byte,*boolean,*character,*real,*string,*nothing;
    XPType *filetype,*pointer,*pchar,*pstring,*unresolved,*paddr,*request,*keycb,*sectioncb;
} XPState;
static XPState *xp;

static void xp_error(const char *msg) {
    tcc_error("%s(%d): %s near '%.36s'",xp->path,xp->token_line,msg,xp->word?xp->word:"");
}
static void xp_enter(void) {
    if(++xp->depth>48) xp_error("nesting limit exceeded");
}
static void xp_add(XPBuf *b,const char *s,unsigned n) {
    if(n>3000000-b->len) xp_error("generated code too large");
    if(b->len+n>=b->cap) {
        b->cap=2*(b->len+n+32);
        b->s=tcc_realloc(b->s,b->cap);
    }
    memcpy(b->s+b->len,s,n);
    b->len+=n;
    b->s[b->len]=0;
}
static void xp_put(XPBuf *b,const char *s) { xp_add(b,s,strlen(s)); }
static const char *xp_fmt(const char *format,...) {
    va_list ap;
    va_start(ap,format);
    char small[128];
    int n=vsnprintf(small,sizeof small,format,ap);
    va_end(ap);
    if(n<0 || n>1048576) xp_error("expression too large");
    if(n<(int)sizeof small) return tcc_strdup(small);
    char *s=tcc_malloc(n+1);
    va_start(ap,format);
    vsnprintf(s,n+1,format,ap);
    va_end(ap);
    return s;
}
static const char *xp_unique(void) { return xp_fmt("xp_u%d",++xp->serial); }
static int xp_digit(int ch) { return ch>='0' && ch<='9'; }
static int xp_letter(int ch) { return (ch>='a' && ch<='z') || (ch>='A' && ch<='Z') || ch=='_'; }
static int xp_is(const char *s) { return !strcmp(xp->word,s); }
static char *xp_span(const char *s,const char *end) {
    char *a=tcc_malloc(end-s+1);
    memcpy(a,s,end-s);
    a[end-s]=0;
    return a;
}

// A single lookahead distinguishes real literals from Pascal subranges.
static void xp_next(void) {
    const char *p=xp->cur;
    for(;;) {
        while(*p && (unsigned char)*p<=32) if(*p++=='\n') xp->line++;
        xp->token_line=xp->line;
        if(*p=='/' && p[1]=='/') { while(*p && *p!='\n') p++; continue; }
        if(*p!='{' && !(*p=='(' && p[1]=='*')) break;
        int brace=*p=='{';
        p+=brace?1:2;
        while(*p && !(brace?*p=='}':(*p=='*' && p[1]==')')))
            if(*p++=='\n') xp->line++;
        if(!*p) xp_error("unterminated comment");
        p+=brace?1:2;
    }
    const char *start=p;
    xp->number=0;
    if(!*p) { xp->word="<eof>"; xp->token=XP_END; xp->cur=p; return; }
    if(xp_letter(*p)) {
        while(xp_letter(*p)||xp_digit(*p)) p++;
        if(p-start>127) xp_error("identifier too long");
        char *s=xp_span(start,p);
        for(char *q=s;*q;q++) if(*q>='A' && *q<='Z') *q+=32;
        xp->word=s;
        xp->token=XP_ID;
    } else if(xp_digit(*p)||*p=='$') {
        int hex=*p=='$';
        if(hex) p++;
        const char *first=p;
        while(xp_digit(*p) || (hex && ((*p|32)>='a' && (*p|32)<='f'))) p++;
        if(p==first) xp_error("missing hexadecimal digits");
        xp->token=XP_INT;
        if(!hex && *p=='.' && xp_digit(p[1])) {
            xp->token=XP_REAL;
            do p++; while(xp_digit(*p));
        }
        if(!hex && (*p=='e'||*p=='E')) {
            xp->token=XP_REAL;
            p++;
            if(*p=='-' || *p=='+') p++;
            if(!xp_digit(*p)) xp_error("missing exponent");
            while(xp_digit(*p)) p++;
        }
        if(p-first>64) xp_error("number too long");
        xp->word=xp_span(first,p);
        if(xp->token==XP_INT) {
            unsigned long value=0;
            for(const char *q=first;q<p;q++) {
                value=value*(hex?16:10)+(xp_digit(*q)?*q-'0':(*q|32)-'a'+10);
                if(value>0xffffffffUL) xp_error("integer outside 32-bit range");
            }
            xp->number=value;
        }
    } else if(*p=='\'' || *p=='#') {
        XPBuf b={0};
        int size=0;
        xp_put(&b,"\"");
        do {
            int quoted=*p++=='\'';
            for(;;) {
                unsigned ch=0;
                if(quoted) {
                    if(!*p || *p=='\n' || *p=='\r') xp_error("unterminated string");
                    ch=(unsigned char)*p++;
                    if(ch=='\'') { if(*p!='\'') break; p++; }
                } else {
                    if(!xp_digit(*p)) xp_error("expected character code");
                    while(xp_digit(*p)) {
                        ch=ch*10+*p++-'0';
                        if(ch>255) xp_error("character out of range");
                    }
                }
                if(++size>255) xp_error("string exceeds 255 characters");
                xp->number=ch;
                xp_put(&b,xp_fmt("\\%03o",ch));
                if(!quoted) break;
            }
        } while(*p=='#' || *p=='\'');
        xp_put(&b,"\"");
        xp->word=b.s;
        xp->token=XP_LITERAL;
        if(size!=1) xp->number=-1;
    } else {
        char ch=*p++;
        if(((ch==':'||ch=='<'||ch=='>') && *p=='=') || (ch=='<' && *p=='>') ||
           (ch=='.' && *p=='.')) p++;
        xp->word=xp_span(start,p);
        xp->token=XP_OP;
    }
    xp->cur=p;
}
static int xp_take(const char *s) {
    if(!xp_is(s)) return 0;
    xp_next();
    return 1;
}
static void xp_need(const char *s) {
    if(!xp_take(s)) xp_error(xp_fmt("expected '%s'",s));
}
static const char *xp_id(void) {
    if(xp->token!=XP_ID) xp_error("identifier expected");
    const char *name=xp->word;
    xp_next();
    return name;
}
static XPType *xp_type(int kind,const char *cname) {
    XPType *t=tcc_mallocz(sizeof *t);
    t->kind=kind; t->cname=cname;
    return t;
}
static XPExpr xp_value(XPType *type,const char *code) {
    XPExpr v={type,code};
    return v;
}
static XPExpr xp_constant(XPType *type,long n) {
    XPExpr v={type,xp_fmt("%ld",n),0,1,n};
    return v;
}
static XPSym *xp_find(const char *name) {
    for(XPSym *s=xp->symbols;s;s=s->next)
        if(!strcmp(s->name,name)) return s;
    return NULL;
}
static XPSym *xp_define(const char *name,int kind,XPExpr value) {
    XPSym *old=xp_find(name);
    if(old && !old->imported && old->owner==xp->current) xp_error(xp_fmt("duplicate identifier '%s'",name));
    XPSym *s=tcc_mallocz(sizeof *s);
    s->kind=kind; s->name=name; s->expr=value; s->owner=xp->current;
    s->next=xp->symbols;
    xp->symbols=s;
    return s;
}
static void xp_typename(const char *name,XPType *t) {
    xp_define(name,XS_TYPE,xp_value(t,t->cname));
}
static void xp_builtin(const char *name,XPType *type) {
    xp_define(name,XS_CONST,xp_value(type,xp_fmt("xp_%s",name)));
}
static XPType *xp_pointer(XPType *item) {
    if(item==xp->character && xp->pchar) return xp->pchar;
    if(item==xp->string && xp->pstring) return xp->pstring;
    XPType *t=xp_type(XT_POINTER,xp_fmt("%s *",item->cname));
    t->item=item;
    return t;
}
/* A declaration such as PNode = ^TNode can precede the record it names.
 * Its C storage uses a generic pointer until the Pascal target is known. */
static void xp_resolve_pointers(void) {
    while(xp->unresolved) {
        XPType *p=xp->unresolved;
        XPSym *sym=xp_find(p->forward_name);
        if(!sym || sym->kind!=XS_TYPE) xp_error(xp_fmt("unknown type '%s'",p->forward_name));
        p->item=sym->expr.type;
        xp->unresolved=p->unresolved;
    }
}
static int xp_char_array(XPType *t) {
    return (t->kind==XT_ARRAY || t->kind==XT_OPEN) && t->item==xp->character;
}
static int xp_textual(XPExpr v) {
    return v.type==xp->string || v.type==xp->character || xp_char_array(v.type);
}
static const char *xp_as_string(XPExpr v) {
    if(v.type==xp->string) return v.code;
    if(v.type==xp->character) return xp_fmt("xp_chrstr(%s)",v.code);
    if(xp_char_array(v.type)) {
        if(v.type->kind==XT_OPEN) return xp_fmt("xp_bytes((const char *)%s,%s)",v.code,v.extent);
        return xp_fmt("xp_bytes((const char *)(%s).v,%ld)",v.code,v.type->high-v.type->low+1);
    }
    xp_error("string or character expected");
    return "";
}
static const char *xp_bind_interface(XPType *t,XPExpr v);
static int xp_same_signature(XPType *a,XPType *b);
static const char *xp_cast(XPType *t,XPExpr v) {
    if(t->kind==XT_FUNC && v.type->kind==XT_FUNC && !xp_same_signature(t,v.type))
        xp_error("incompatible routine signature");
    if(t->kind==XT_INTERFACE && v.type!=t) return xp_bind_interface(t,v);
    if(t->kind==XT_SET && v.type->kind!=XT_SET) xp_error("set value expected");
    if(t==xp->string) return xp_as_string(v);
    if(t==xp->pchar && xp_textual(v)) {
        if(v.literal) return v.literal;
        if(xp_char_array(v.type)) {
            if(v.type->kind==XT_OPEN) return xp_fmt("((char *)%s)",v.code);
            return xp_fmt("((char *)(%s).v)",v.code);
        }
        return xp_fmt("((char *)(%s).data)",xp_as_string(v));
    }
    if(t->kind==XT_POINTER) {
        if(v.type->kind!=XT_POINTER && !(v.known && !v.value))
            xp_error("pointer expected");
        if(t!=xp->pointer && v.type!=xp->pointer && v.type->kind==XT_POINTER && t->item!=v.type->item)
            xp_error("incompatible pointer types");
        return v.code;
    }
    if(t->kind==XT_OPEN) {
        if(v.type->item!=t->item || (v.type->kind!=XT_OPEN && v.type->kind!=XT_ARRAY))
            xp_error("incompatible open array");
        if(v.type->kind==XT_OPEN) {
            if(!v.extent) xp_error("missing open array length");
            return xp_fmt("%s,%s",v.code,v.extent);
        }
        return xp_fmt("(%s).v,%ld",v.code,v.type->high-v.type->low+1);
    }
    if(v.type->kind==XT_VOID || v.type==xp->string) xp_error("incompatible expression");
    return v.code;
}
static XPExpr xp_expression(int min);
static XPType *xp_read_type(void);
static void xp_statement(void);
static void xp_emit(const char *s) { xp_put(&xp->current->body,s); }
static void xp_link(XPProc *p) {
    if(!xp->current) { p->live=1; return; }
    XPRef *ref=tcc_malloc(sizeof *ref);
    ref->target=p; ref->next=xp->current->calls; xp->current->calls=ref;
}

static XPParam *xp_group(int params) {
    int ref=params && xp_take("var");
    if(params && !ref) xp_take("const");
    XPParam *head=NULL,**tail=&head;
    do {
        XPParam *p=tcc_mallocz(sizeof *p);
        p->name=xp_id();
        p->cname=params?xp_unique():xp_fmt("f_%s",p->name);
        *tail=p; tail=&p->next;
    } while(xp_take(","));
    XPType *t=xp->nothing;
    if(!ref || xp_is(":")) {
        xp_need(":");
        t=xp_read_type();
    }
    if(params && !ref && xp_take("=")) {
        if(head->next) xp_error("default value needs a single parameter");
        head->default_code=xp_cast(t,xp_expression(1));
    }
    if(!params && t->kind==XT_OPEN) xp_error("open array requires a parameter");
    for(XPParam *p=head;p;p=p->next) {
        p->type=t;
        p->byref=ref && t->kind!=XT_OPEN;
    }
    return head;
}
static const char *xp_signature(XPType *fn) {
    XPBuf args={0};
    XPParam **tail=&fn->fields;
    if(xp_take("(") && !xp_take(")")) {
        do {
            *tail=xp_group(1);
            while(*tail) {
                XPParam *a=*tail;
                if(args.len) xp_put(&args,",");
                xp_put(&args,xp_fmt("%s %s%s",a->type->cname,a->byref?"*":"",a->cname));
                if(a->type->kind==XT_OPEN) xp_put(&args,xp_fmt(",int %s_len",a->cname));
                tail=&a->next;
            }
        } while(xp_take(";"));
        xp_need(")");
    }
    return args.s?args.s:"void";
}
/* All variants occupy one anonymous union. Keep each arm in its own
 * struct so sibling fields have sequential offsets and arms overlap. */
static XPParam **xp_record_fields(XPParam **tail,XPBuf *out,const char *end) {
    xp_enter();
    while(!xp_is(end)) {
        if(xp_take("case")) {
            const char *tag=xp_id();
            if(xp_take(":")) {
                XPParam *f=tcc_mallocz(sizeof *f);
                f->name=tag;
                f->cname=xp_fmt("f_%s",tag);
                f->type=xp_read_type();
                *tail=f; tail=&f->next;
                xp_put(out,xp_fmt("%s %s;",f->type->cname,f->cname));
            } else {
                XPSym *type=xp_find(tag);
                if(!type || type->kind!=XS_TYPE) xp_error("variant selector type expected");
            }
            xp_need("of");
            xp_put(out,"union{");
            do {
                do {
                    XPExpr label=xp_expression(1);
                    if(!label.known) xp_error("constant variant label expected");
                } while(xp_take(","));
                xp_need(":"); xp_need("(");
                xp_put(out,"struct{");
                tail=xp_record_fields(tail,out,")");
                xp_put(out,"};");
                xp_need(")");
            } while(xp_take(";") && !xp_is(end));
            xp_put(out,"};");
            break;
        }
        *tail=xp_group(0);
        while(*tail) {
            xp_put(out,xp_fmt("%s %s;",(*tail)->type->cname,(*tail)->cname));
            tail=&(*tail)->next;
        }
        if(!xp_take(";")) break;
    }
    xp->depth--;
    return tail;
}

static XPType *xp_read_type(void) {
    xp_enter();
    XPType *t;
    int packed=xp_take("packed");
    if(xp_take("^")) {
        const char *target=xp_id();
        XPSym *symbol=xp_find(target);
        if(symbol && symbol->kind==XS_TYPE) t=xp_pointer(symbol->expr.type);
        else {
            t=xp_type(XT_POINTER,"void *");
            t->forward_name=target;
            t->unresolved=xp->unresolved;
            xp->unresolved=t;
        }
    } else if(xp_take("array")) {
        if(xp_take("[")) {
            int dims=0;
            long lo[8],hi[8];
            do {
                if(dims>=8) xp_error("too many array dimensions");
                XPSym *name=xp_find(xp->word);
                if(name && name->kind==XS_TYPE && name->expr.type->kind==XT_ENUM) {
                    lo[dims]=0; hi[dims]=name->expr.type->high;
                    xp_next();
                } else {
                    XPExpr low=xp_expression(1);
                    xp_need("..");
                    XPExpr high=xp_expression(1);
                    if(!low.known || !high.known) xp_error("constant bounds expected");
                    lo[dims]=low.value; hi[dims]=high.value;
                }
                if(hi[dims]<lo[dims] || (unsigned long)hi[dims]-(unsigned long)lo[dims]>=KT_OBJECT_LIMIT) xp_error("invalid array bounds");
                dims++;
            } while(xp_take(","));
            xp_need("]");
            xp_need("of");
            t=xp_read_type();
            while(dims--) {
                XPType *outer=xp_type(XT_ARRAY,xp_unique());
                outer->item=t;
                outer->low=lo[dims]; outer->high=hi[dims];
                xp_put(&xp->decls,xp_fmt("typedef struct{%s v[%ld];} %s;\n",t->cname,
                    outer->high-outer->low+1,outer->cname));
                t=outer;
            }
        } else {
            xp_need("of");
            XPType *item=xp_read_type();
            t=xp_type(XT_OPEN,xp_fmt("%s *",item->cname));
            t->item=item;
        }
    } else if(xp_take("set")) {
        xp->sets=1;
        xp_need("of");
        t=xp_type(XT_SET,"xp_set");
        t->item=xp_read_type();
        int k=t->item->kind;
        if(k!=XT_ENUM && k!=XT_CHAR && k!=XT_INT && k!=XT_BOOL) xp_error("ordinal set type expected");
    } else if(xp_take("interface")) {
        /* A method table travels with the receiver. A single erased
         * receiver parameter keeps the C prototypes identical across
         * implementations, including record and array return values. */
        t=xp_type(XT_INTERFACE,xp_unique());
        XPParam **tail=&t->fields;
        XPBuf fields={0};
        while(!xp_take("end")) {
            XPParam *f=tcc_mallocz(sizeof *f);
            f->name=xp_id();
            f->cname=xp_unique();
            xp_need(":");
            int function=xp_take("function");
            if(!function) xp_need("procedure");
            XPType *fn=f->type=xp_type(XT_FUNC,NULL);
            const char *args=xp_signature(fn);
            if(function) { xp_need(":"); fn->item=xp_read_type(); }
            else fn->item=xp->nothing;
            xp_need(";");
            for(XPParam *a=t->fields;a;a=a->next)
                if(!strcmp(a->name,f->name)) xp_error("duplicate interface method");
            xp_put(&fields,xp_fmt("%s (*%s)(void *%s%s);",fn->item->cname,f->cname,
                                  fn->fields?",":"",fn->fields?args:""));
            *tail=f; tail=&f->next;
        }
        if(!t->fields) xp_error("empty interface");
        xp_put(&xp->decls,xp_fmt("typedef struct{void *self;%s} %s;\n",fields.s,t->cname));
    } else if(xp_take("record")) {
        t=xp_type(XT_RECORD,xp_unique());
        XPBuf fields={0};
        xp_record_fields(&t->fields,&fields,"end");
        xp_need("end");
        if(!fields.len) xp_error("empty record");
        if(packed) xp_put(&xp->decls,"\n#pragma pack(push,1)\n");
        xp_put(&xp->decls,xp_fmt("typedef struct{%s} %s;\n",fields.s,t->cname));
        if(packed) xp_put(&xp->decls,"#pragma pack(pop)\n");
    } else if(xp_take("(")) {
        t=xp_type(XT_ENUM,"int");
        long n=0;
        do { xp_define(xp_id(),XS_CONST,xp_constant(t,n++)); } while(xp_take(","));
        t->high=n-1;
        xp_need(")");
    } else if(xp_is("function") || xp_is("procedure")) {
        int function=xp_is("function"); xp_next();
        t=xp_type(XT_FUNC,xp_unique());
        const char *args=xp_signature(t);
        if(function) { xp_need(":"); t->item=xp_read_type(); }
        else t->item=xp->nothing;
        if(!xp_take("stdcall")) xp_take("cdecl");
        xp_put(&xp->decls,xp_fmt("typedef %s (*%s)(%s);\n",t->item->cname,t->cname,args));
    } else {
        XPSym *s=xp_find(xp->word);
        if(!s || s->kind!=XS_TYPE) xp_error("type expected");
        t=s->expr.type;
        if(t==xp->filetype) xp->files=1;
        xp_next();
    }
    xp->depth--;
    return t;
}

static XPParam *xp_field(XPType *t,const char *name) {
    if(t->kind==XT_RECORD || t->kind==XT_INTERFACE)
        for(XPParam *p=t->fields;p;p=p->next) if(!strcmp(p->name,name)) return p;
    xp_error(xp_fmt("unknown field '%s'",name));
    return NULL;
}
/* Each expression site owns a local temporary. Evaluate receivers and
 * aggregate arguments once, in the active invocation, including recursion. */
static const char *xp_temp(XPType *t) {
    const char *name=xp_unique();
    XPProc *p=xp->current?xp->current:xp->program;
    xp_put(&p->temps,xp_fmt("%s %s;",t->cname,name));
    return name;
}
static const char *xp_address(XPExpr v) {
    if(v.writable) return xp_fmt("&(%s)",v.code);
    const char *temp=xp_temp(v.type);
    return xp_fmt("((%s=(%s)),&%s)",temp,v.code,temp);
}
static const char *xp_method_key(XPType *type,const char *name) {
    return xp_fmt("@%s.%s",type->cname,name);
}
static XPExpr xp_invoke(XPExpr v,XPProc *proc,const char *self);
static XPExpr xp_postfix(XPExpr v) {
    while(xp_is("[") || xp_is(".") || xp_is("^")) {
        if(xp_take("^")) {
            XPType *t=v.type;
            if(t->kind!=XT_POINTER || !t->item || t->item==xp->nothing) xp_error("typed pointer expected");
            v=xp_value(t->item,xp_fmt("(*((%s *)(%s)))",t->item->cname,v.code));
            v.writable=1;
        } else if(xp_take("[")) {
            do {
                XPExpr i=xp_expression(1);
                XPType *t=v.type;
                if(t==xp->string) {
                    v.code=xp_fmt("(%s).data[xp_index(%s,1,256)]",v.code,i.code);
                    v.type=xp->character;
                } else if(t->kind==XT_OPEN || t->kind==XT_ARRAY) {
                    if(t->kind==XT_ARRAY && i.known && (i.value<t->low || i.value>t->high))
                        xp_error("constant array subscript out of bounds");
                    if(t->kind==XT_OPEN && !v.extent) xp_error("missing open array length");
                    v.code=t->kind==XT_OPEN ? xp_fmt("(%s)[xp_index(%s,0,%s-1)]",v.code,i.code,v.extent) :
                        xp_fmt("(%s).v[xp_index(%s,%ld,%ld)]",v.code,i.code,t->low,t->high);
                    v.type=t->item;
                } else xp_error("array or string expected");
            } while(xp_take(","));
            xp_need("]");
        } else {
            xp_need(".");
            const char *name=xp_id();
            XPSym *method=xp_find(xp_method_key(v.type,name));
            if(method) {
                if(method->proc) xp_link(method->proc);
                v=xp_invoke(method->expr,method->proc,xp_address(v));
            } else {
                XPParam *f=xp_field(v.type,name);
                if(v.type->kind==XT_INTERFACE) {
                    const char *ptr=xp_unique();
                    XPProc *caller=xp->current?xp->current:xp->program;
                    xp_put(&caller->temps,xp_fmt("%s *%s;",v.type->cname,ptr));
                    XPExpr fn=xp_value(f->type,xp_fmt("%s->%s",ptr,f->cname));
                    XPExpr call=xp_invoke(fn,NULL,xp_fmt("%s->self",ptr));
                    v=xp_value(call.type,xp_fmt("((%s=%s),%s)",ptr,xp_address(v),call.code));
                } else {
                    v.code=xp_fmt("(%s).%s",v.code,f->cname);
                    v.type=f->type;
                    if(f->type->kind==XT_FUNC && xp_is("(")) v=xp_invoke(v,NULL,NULL);
                }
            }
        }
        v.known=0;
    }
    return v;
}
/* A direct call to a nested routine carries its lexical parent's frame.
 * Slot zero is the link to the next outer scope. Remaining slots hold
 * addresses, so a write to an enclosing local reaches the right activation
 * even when an outer routine or its children are recursive. */
static const char *xp_frame_for(XPProc *owner) {
    XPProc *cur=xp->current;
    if(cur==owner) return "xp_frame";
    const char *frame="xp_parent";
    for(cur=cur->parent;cur!=owner;cur=cur->parent) {
        if(!cur) xp_error("invalid enclosing scope");
        frame=xp_fmt("((void **)%s[0])",frame);
    }
    return frame;
}
static XPExpr xp_capture(XPSym *s) {
    XPProc *owner=s->owner;
    XPExpr v=s->expr;
    if(!s->slot) {
        s->slot=++owner->slots;
        xp_put(&owner->bindings,xp_fmt("xp_frame[%d]=&(%s);",s->slot,v.code));
        if(v.extent) xp_put(&owner->bindings,xp_fmt("xp_frame[%d]=&(%s);",++owner->slots,v.extent));
    }
    const char *frame=xp_frame_for(owner);
    v.code=xp_fmt("(*((%s *)%s[%d]))",v.type->cname,frame,s->slot);
    if(v.extent) v.extent=xp_fmt("(*(int *)%s[%d])",frame,s->slot+1);
    return v;
}
static XPExpr xp_invoke(XPExpr v,XPProc *proc,const char *self) {
    XPBuf args={0};
    if(self) xp_put(&args,self);
    if(proc && proc->parent) xp_put(&args,xp_frame_for(proc->parent));
    XPParam *a=v.type->fields;
    if(xp_take("(") && !xp_take(")")) {
        do {
            if(!a) xp_error("too many arguments");
            XPExpr input=xp_expression(1);
            if(args.len) xp_put(&args,",");
            if(a->byref) {
                int aggregate=input.type->kind==XT_RECORD || input.type->kind==XT_ARRAY;
                if((!input.writable && !aggregate) || (a->type!=xp->nothing && input.type!=a->type))
                    xp_error("var argument has incompatible type");
                xp_put(&args,xp_address(input));
            } else xp_put(&args,xp_cast(a->type,input));
            a=a->next;
        } while(xp_take(","));
        xp_need(")");
    }
    for(;a;a=a->next) {
        if(!a->default_code) xp_error("missing argument");
        if(args.len) xp_put(&args,",");
        xp_put(&args,a->default_code);
    }
    return xp_value(v.type->item,xp_fmt("%s(%s)",v.code,args.s?args.s:""));
}
static XPExpr xp_primary(void) {
    const char *tok=xp->word;
    long n=xp->number;
    if(xp_take("[")) {
        xp->sets=1;
        const char *set="xp_empty()";
        if(!xp_take("]")) {
            do {
                XPExpr first=xp_expression(1);
                if(xp_take("..")) {
                    XPExpr last=xp_expression(1);
                    set=xp_fmt("xp_add_range(%s,%s,%s)",set,first.code,last.code);
                } else set=xp_fmt("xp_add_element(%s,%s)",set,first.code);
            } while(xp_take(","));
            xp_need("]");
        }
        return xp_value(xp_type(XT_SET,"xp_set"),set);
    }
    if(xp->token==XP_INT) { xp_next(); return xp_constant(xp->integer,n); }
    if(xp->token==XP_REAL) { xp_next(); return xp_value(xp->real,tok); }
    if(xp->token==XP_LITERAL) {
        xp_next();
        XPExpr literal=n>=0?xp_constant(xp->character,n):xp_value(xp->string,xp_fmt("xp_bytes(%s,sizeof(%s)-1)",tok,tok));
        literal.literal=tok;
        return literal;
    }
    if(xp_take("(")) {
        XPExpr v=xp_expression(1);
        xp_need(")");
        return xp_postfix(v);
    }
    if(xp_take("@")) {
        XPSym *s=xp_find(xp->word);
        if(s && s->native_wrapper) {
            xp_next();
            return *s->native_wrapper;
        }
        if(s && s->kind==XS_PROC) {
            if(s->proc->parent) xp_error("cannot take address of nested routine");
            xp_link(s->proc);
            xp_next();
            return s->expr;
        }
        if(!s || s->kind!=XS_VAR) xp_error("variable or routine expected");
        XPExpr arg=xp_primary();
        if(!arg.writable) xp_error("addressable variable expected");
        return xp_value(xp_pointer(arg.type),xp_fmt("(&(%s))",arg.code));
    }
    if(xp_is("not") || xp_is("-") || xp_is("+")) {
        xp_next();
        XPExpr a=xp_expression(4);
        const char *op=!strcmp(tok,"not")?(a.type==xp->boolean?"!":"~"):tok;
        if(a.known) return xp_constant(a.type,*op=='-'?-a.value:*op=='!'?!a.value:*op=='~'?~a.value:a.value);
        return xp_value(a.type,xp_fmt("(%s(%s))",op,a.code));
    }
    const char *name=xp_id();
    if(!strcmp(name,"sizeof")) {
        xp_need("(");
        XPSym *type=xp_find(xp->word);
        const char *value;
        if(type && type->kind==XS_TYPE) { value=type->expr.type->cname; xp_next(); }
        else value=xp_expression(1).code;
        xp_need(")");
        return xp_value(xp->integer,xp_fmt("((int)sizeof(%s))",value));
    }
    XPSym *s=xp_find(name);
    if(s) {
        XPExpr v=s->expr;
        if(s->file_api || v.type==xp->filetype) xp->files=1;
        if(s->self && s->proc) xp_link(s->proc);
        if(s->kind==XS_VAR && s->owner && s->owner!=xp->current)
            v=xp_capture(s);
        if(s->kind==XS_TYPE) {
            xp_need("(");
            XPExpr arg=xp_expression(1);
            xp_need(")");
            if(arg.type==v.type) return xp_postfix(arg);
            if(v.type->kind==XT_FUNC && arg.type->kind==XT_FUNC)
                return xp_value(v.type,xp_cast(v.type,arg));
            /* C APIs can return a shorter ASCIIZ buffer than a Pascal
             * string object. Copy only through the first terminator. */
            if(v.type==xp->pstring && arg.type==xp->pchar && xp_take("^"))
                return xp_postfix(xp_value(xp->string,xp_fmt("xp_str((char *)%s)",arg.code)));
            if(v.type==xp->integer && arg.type->kind==XT_POINTER)
                return xp_value(xp_find("nativeint")->expr.type,xp_fmt("((long)(%s))",arg.code));
            if(v.type==xp->pchar && xp_textual(arg))
                return xp_postfix(xp_value(v.type,xp_cast(v.type,arg)));
            return xp_postfix(xp_value(v.type,xp_fmt("((%s)(%s))",v.type->cname,arg.code)));
        }
        if(s->kind==XS_PROC) {
            if(s->proc==xp->current && v.type->item!=xp->nothing && !xp_is("(")) {
                XPExpr ret=xp_value(v.type->item,"xp_result");
                ret.writable=1;
                return xp_postfix(ret);
            }
            xp_link(s->proc);
        }
        if(s->kind==XS_PROC || (v.type->kind==XT_FUNC && (s->kind==XS_CONST || xp_is("(")))) v=xp_invoke(v,s->proc,s->self);
        return xp_postfix(v);
    }
    if(!strcmp(name,"random") && !xp_is("(")) return xp_value(xp->real,"xp_randomreal()");
    if(!strcmp(name,"nil")) return xp_constant(xp->integer,0);
    if(!strcmp(name,"paramcount")) {
        if(xp_take("(")) xp_need(")");
        return xp_value(xp->integer,"xp_paramcount()");
    }
    if(!strcmp(name,"randomize")) {
        if(xp_take("(")) xp_need(")");
        return xp_value(xp->nothing,"xp_randomize()");
    }
    if(!xp_take("(")) xp_error(xp_fmt("unknown identifier '%s'",name));
    XPExpr a=xp_expression(1);
    if(!strcmp(name,"copy")) {
        xp_need(","); XPExpr b=xp_expression(1);
        xp_need(","); XPExpr c=xp_expression(1);
        xp_need(")");
        return xp_value(xp->string,xp_fmt("xp_copy(%s,%s,%s)",xp_as_string(a),b.code,c.code));
    }
    xp_need(")");
    if(!strcmp(name,"low") || !strcmp(name,"high") || !strcmp(name,"length")) {
        if(a.type->kind==XT_OPEN && a.extent) {
            if(!strcmp(name,"low")) return xp_constant(xp->integer,0);
            return xp_value(xp->integer,!strcmp(name,"high")?xp_fmt("(%s-1)",a.extent):a.extent);
        }
        if(strcmp(name,"length")) {
            if(a.type->kind!=XT_ARRAY) xp_error("array expected");
            return xp_constant(xp->integer,!strcmp(name,"low")?a.type->low:a.type->high);
        }
        if(a.type->kind==XT_ARRAY) return xp_constant(xp->integer,a.type->high-a.type->low+1);
        return xp_value(xp->integer,xp_fmt("xp_strlen(%s)",xp_as_string(a)));
    }
    if(!strcmp(name,"upcase")) return xp_value(xp->character,xp_fmt("xp_upcase(%s)",a.code));
    if(!strcmp(name,"exp") || !strcmp(name,"sin") || !strcmp(name,"cos") || !strcmp(name,"sqrt") ||
       !strcmp(name,"ln") || !strcmp(name,"arctan")) {
        const char *fn=!strcmp(name,"ln")?"log":!strcmp(name,"arctan")?"atan":name;
        return xp_value(xp->real,xp_fmt("%s((double)(%s))",fn,a.code));
    }
    if(!strcmp(name,"paramstr")) return xp_value(xp->string,xp_fmt("xp_paramstr(%s)",a.code));
    if(!strcmp(name,"round")) return xp_value(xp->integer,xp_fmt("xp_round(%s)",a.code));
    if(!strcmp(name,"abs")) return xp_value(a.type,xp_fmt("((%s)xp_abs(%s))",a.type->cname,a.code));
    if(!strcmp(name,"sqr")) return xp_value(a.type,xp_fmt("%s(%s)",a.type->kind==XT_REAL?"xp_sqr_r":"xp_sqr_i",a.code));
    if(!strcmp(name,"random")) return xp_value(xp->integer,xp_fmt("xp_random(%s)",a.code));
    if(!strcmp(name,"odd")) return xp_value(xp->boolean,xp_fmt("((%s)&1)",a.code));
    if(!strcmp(name,"ord") || !strcmp(name,"trunc")) return xp_value(xp->integer,xp_fmt("((int)(%s))",a.code));
    if(!strcmp(name,"chr")) return xp_value(xp->character,xp_fmt("((unsigned char)(%s))",a.code));
    xp_error(xp_fmt("unknown function '%s'",name));
    return a;
}

static int xp_prec(void) {
    if(xp_is("in")||xp_is("=")||xp_is("<>")||xp_is(">")||xp_is("<")||xp_is("<=")||xp_is(">=")) return 1;
    if(xp_is("+")||xp_is("-")||xp_is("or")||xp_is("xor")) return 2;
    if(xp_is("*")||xp_is("/")||xp_is("div")||xp_is("mod")||xp_is("and")||xp_is("shl")||xp_is("shr")) return 3;
    return 0;
}
static XPExpr xp_expression(int min) {
    xp_enter();
    XPExpr a=xp_primary();
    int prec;
    while((prec=xp_prec())>=min) {
        const char *op=xp->word;
        xp_next();
        XPExpr b=xp_expression(prec+1);
        if(!strcmp(op,"in")) {
            if(b.type->kind!=XT_SET) xp_error("set expected");
            a=xp_value(xp->boolean,xp_fmt("xp_in(%s,%s)",a.code,b.code));
            continue;
        }
        if(a.type->kind==XT_SET || b.type->kind==XT_SET) {
            if(a.type->kind!=XT_SET || b.type->kind!=XT_SET) xp_error("set operands expected");
            if(!strcmp(op,"+") || !strcmp(op,"-") || !strcmp(op,"*"))
                a=xp_value(a.type,xp_fmt("xp_combine(%s,%s,'%s')",a.code,b.code,op));
            else if(!strcmp(op,"<=")) a=xp_value(xp->boolean,xp_fmt("xp_subset(%s,%s)",a.code,b.code));
            else if(!strcmp(op,">=")) a=xp_value(xp->boolean,xp_fmt("xp_subset(%s,%s)",b.code,a.code));
            else if(!strcmp(op,"=") || !strcmp(op,"<>"))
                a=xp_value(xp->boolean,xp_fmt("(%sxp_equal_sets(%s,%s))",*op=='='?"":"!",a.code,b.code));
            else xp_error("invalid set operator");
            continue;
        }
        if(!strcmp(op,"+") && xp_textual(a) && xp_textual(b)) {
            a=xp_value(xp->string,xp_fmt("xp_concat(%s,%s)",xp_as_string(a),xp_as_string(b)));
            continue;
        }
        int logical=a.type==xp->boolean && b.type==xp->boolean;
        XPType *t=(a.type->kind==XT_REAL || b.type->kind==XT_REAL)?xp->real:xp->integer;
        if(!strcmp(op,"=")) op="==";
        else if(!strcmp(op,"<>")) op="!=";
        else if(!strcmp(op,"and")) op=logical?"&&":"&";
        else if(!strcmp(op,"or")) op=logical?"||":"|";
        else if(!strcmp(op,"xor")) op="^";
        else if(!strcmp(op,"div")) op="/";
        else if(!strcmp(op,"mod")) op="%";
        else if(!strcmp(op,"shl")) op="<<";
        else if(!strcmp(op,"shr")) op=">>";
        else if(!strcmp(op,"/")) {
            t=xp->real;
            a=xp_value(t,xp_fmt("((double)(%s))",a.code));
        }
        if(prec==1 || logical) t=xp->boolean;
        if(a.type==xp->string || b.type==xp->string) {
            if(prec!=1) xp_error("invalid string operation");
            a=xp_value(t,xp_fmt("(xp_cmp(%s,%s)%s0)",xp_as_string(a),xp_as_string(b),op));
        } else if(a.known && b.known && t==xp->integer && (!strcmp(op,"+")||!strcmp(op,"-")||!strcmp(op,"*"))) {
            unsigned long x=a.value,y=b.value;
            a=xp_constant(t,(int)(*op=='+'?x+y:*op=='-'?x-y:x*y));
        } else a=xp_value(t,xp_fmt("((%s)%s(%s))",a.code,op,b.code));
    }
    xp->depth--;
    return a;
}

static void xp_block(const char *terminator) {
    while(!xp_is(terminator)) {
        if(xp->token==XP_END) xp_error("unfinished statement block");
        xp_statement();
        if(!xp_take(";") && !xp_is(terminator)) xp_error("expected ';'");
    }
    xp_next();
}
static void xp_io(int reading,int newline) {
    const char *file=NULL;
    int first=1;
    if(xp_take("(") && !xp_take(")")) {
        do {
            XPExpr v=xp_expression(1);
            if(v.type==xp->filetype) {
                if(!first || !v.writable) xp_error("first argument must be a file variable");
                first=0;
                file=xp_unique();
                xp->files=1;
                if(reading) xp_emit(xp_fmt("{xp_file *%s=&(%s);",file,v.code));
                else xp_emit(xp_fmt("{xp_file *%s=xp_output;xp_output=&(%s);",file,v.code));
                continue;
            }
            first=0;
            if(reading) {
                if(!v.writable) xp_error("read requires a variable");
                if(file) {
                    const char *fn=v.type==xp->string?"str":v.type==xp->character?"char":
                                   v.type==xp->boolean?"bool":v.type->kind==XT_REAL?"real":
                                   v.type->kind==XT_INT?"int":NULL;
                    if(!fn) xp_error("invalid file read type");
                    xp_emit(xp_fmt("%s=xp_file_read%s(%s);",v.code,fn,file));
                    continue;
                }
                const char *fn=v.type==xp->string?"xp_readstr":v.type==xp->character?"xp_readchar":
                               v.type->kind==XT_INT?"xp_readint":NULL;
                if(!fn) xp_error("invalid read type");
                xp_emit(xp_fmt("%s=%s();",v.code,fn));
            } else {
                const char *width="0",*precision="-1";
                if(xp_take(":")) {
                    width=xp_expression(1).code;
                    if(xp_take(":")) precision=xp_expression(1).code;
                }
                if(xp_char_array(v.type)) v=xp_value(xp->string,xp_as_string(v));
                if(v.type->kind==XT_REAL) xp_emit(xp_fmt("xp_putreal(%s,%s,%s);",v.code,width,precision));
                else {
                    const char *fn=v.type==xp->string?"xp_putstr":v.type==xp->character?"xp_putchar":
                        v.type==xp->boolean?"xp_putbool":v.type->kind==XT_INT||v.type->kind==XT_ENUM?"xp_putint":NULL;
                    if(!fn) xp_error("invalid write type");
                    xp_emit(xp_fmt("%s(%s,%s);",fn,v.code,width));
                }
            }
        } while(xp_take(","));
        xp_need(")");
    }
    if(newline) {
        if(!reading) xp_emit("xp_newline();");
        else xp_emit(file?xp_fmt("xp_file_readln(%s);",file):"xp_readln();");
    }
    if(file) xp_emit(reading?"}":xp_fmt("xp_flush_text();xp_output=%s;}",file));
}
static void xp_case(void) {
    XPExpr key=xp_expression(1);
    xp_need("of");
    const char *id=xp_unique();
    xp_emit(xp_fmt("{long %s=%s;",id,key.code));
    int first=1;
    while(!xp_is("end") && !xp_is("else")) {
        if(!first) xp_emit("else ");
        xp_emit("if(");
        do {
            XPExpr a=xp_expression(1);
            if(xp_take("..")) {
                XPExpr b=xp_expression(1);
                xp_emit(xp_fmt("(%s>=(%s)&&%s<=(%s))",id,a.code,id,b.code));
            } else xp_emit(xp_fmt("%s==(%s)",id,a.code));
            if(xp_is(",")) xp_emit("||");
        } while(xp_take(","));
        xp_need(":");
        xp_emit("){"); xp_statement(); xp_emit("}");
        first=0;
        if(!xp_take(";")) break;
    }
    if(xp_take("else")) {
        if(first) xp_error("case label expected");
        xp_emit("else{"); xp_block("end"); xp_emit("}");
    } else xp_need("end");
    xp_emit("}");
}
static void xp_statement(void) {
    xp_enter();
    const char *tok=xp->word;
    xp_emit(xp_fmt("\n#line %d \"%s\"\n",xp->token_line,xp->label));
    if(xp_take("begin")) {
        xp_emit("{"); xp_block("end"); xp_emit("}");
    } else if(xp_take("if")) {
        XPExpr cond=xp_expression(1);
        xp_need("then");
        xp_emit(xp_fmt("if(%s){",cond.code));
        xp_statement();
        xp_emit("}");
        if(xp_take("else")) { xp_emit("else{"); xp_statement(); xp_emit("}"); }
    } else if(xp_take("case")) xp_case();
    else if(xp_take("with")) {
        XPSym *before=xp->symbols;
        xp_emit("{");
        do {
            XPExpr v=xp_expression(1);
            if(v.type->kind!=XT_RECORD) xp_error("record expected");
            const char *name=xp_unique();
            if(v.writable) xp_emit(xp_fmt("%s *%s=&(%s);",v.type->cname,name,v.code));
            else xp_emit(xp_fmt("%s %s=%s;",v.type->cname,name,v.code));
            for(XPSym *m=xp->symbols;m;m=m->next) {
                if(m->receiver!=v.type) continue;
                XPSym *alias=tcc_mallocz(sizeof *alias);
                alias->name=m->method; alias->kind=XS_CONST;
                alias->expr=m->expr; alias->proc=m->proc;
                alias->self=v.writable?name:xp_fmt("&%s",name);
                alias->next=xp->symbols; xp->symbols=alias;
            }
            for(XPParam *f=v.type->fields;f;f=f->next) {
                /* Later records shadow earlier fields inside the with. */
                XPSym *field=tcc_mallocz(sizeof *field);
                field->name=f->name; field->kind=XS_VAR;
                field->owner=xp->current; field->next=xp->symbols;
                field->expr=xp_value(f->type,xp_fmt("%s%s%s",name,v.writable?"->":".",f->cname));
                field->expr.writable=v.writable;
                xp->symbols=field;
            }
        } while(xp_take(","));
        xp_need("do");
        xp_statement();
        xp->symbols=before;
        xp_emit("}");
    } else if(xp_take("for")) {
        XPExpr v=xp_primary();
        if(!v.writable) xp_error("loop variable expected");
        xp_need(":=");
        XPExpr begin=xp_expression(1);
        int down=xp_take("downto");
        if(!down) xp_need("to");
        XPExpr last=xp_expression(1);
        xp_need("do");
        const char *i=xp_unique(),*bound=xp_unique();
        xp_emit(xp_fmt("{long %s=%s,%s=%s;for(;%s%s%s;%s%s){%s=%s;",i,begin.code,bound,last.code,
            i,down?">=":"<=",bound,i,down?"--":"++",v.code,i));
        xp->loops++; xp_statement(); xp->loops--;
        xp_emit("}}");
    } else if(xp_take("while")) {
        XPExpr cond=xp_expression(1);
        xp_need("do");
        xp_emit(xp_fmt("while(%s){",cond.code));
        xp->loops++; xp_statement(); xp->loops--;
        xp_emit("}");
    } else if(xp_take("repeat")) {
        xp_emit("do{");
        xp->loops++; xp_block("until"); xp->loops--;
        xp_emit(xp_fmt("}while(!(%s));",xp_expression(1).code));
    } else if(xp_take("break") || xp_take("continue")) {
        if(!xp->loops) xp_error("not in a loop");
        xp_emit(xp_fmt("%s;",tok));
    } else if(xp_take("exit")) {
        xp_emit(xp->current==xp->program?"return 0;":xp->current->type->item==xp->nothing?"return;":"return xp_result;");
    } else if(xp_take("istr") || xp_take("str")) {
        xp_need("(");
        XPExpr number=xp_expression(1);
        xp_need(",");
        XPExpr dest=xp_expression(1);
        if(!dest.writable || dest.type!=xp->string) xp_error("string variable expected");
        if(*tok=='i') xp_emit(xp_fmt("%s=xp_integer_text(%s);",dest.code,number.code));
        else {
            const char *width=xp_take(",")?xp_expression(1).code:"0";
            const char *precision=xp_take(",")?xp_expression(1).code:"0";
            xp_emit(xp_fmt("%s=xp_real_text(%s,%s,%s);",dest.code,number.code,width,precision));
        }
        xp_need(")");
    } else if(xp_take("new") || xp_take("dispose") || xp_take("getmem") || xp_take("freemem")) {
        xp_need("(");
        XPExpr dest=xp_expression(1);
        if(!dest.writable || dest.type->kind!=XT_POINTER) xp_error("pointer variable expected");
        if(*tok=='d'||*tok=='f') xp_emit(xp_fmt("free(%s);%s=0;",dest.code,dest.code));
        else {
            const char *size;
            if(*tok=='g') { xp_need(","); size=xp_expression(1).code; }
            else {
                if(dest.type->item==xp->nothing) xp_error("typed pointer expected");
                size=xp_fmt("sizeof(%s)",dest.type->item->cname);
            }
            xp_emit(xp_fmt("%s=xp_allocate(%s);",dest.code,size));
        }
        xp_need(")");
    } else if(xp_take("move") || xp_take("fillchar")) {
        xp_need("(");
        XPExpr first=xp_expression(1);
        xp_need(",");
        XPExpr second=xp_expression(1);
        xp_need(",");
        XPExpr last=xp_expression(1);
        xp_need(")");
        if(*tok=='m') {
            if(!second.writable) xp_error("Move needs a destination");
            xp_emit(xp_fmt("memmove(&(%s),&(%s),%s);",second.code,first.code,last.code));
        } else {
            if(!first.writable) xp_error("FillChar needs a destination");
            xp_emit(xp_fmt("memset(&(%s),%s,%s);",first.code,last.code,second.code));
        }
    } else if(xp_take("halt")) {
        const char *value="0";
        if(xp_take("(")) { value=xp_expression(1).code; xp_need(")"); }
        xp_emit(xp_fmt("xp_halt(%s);",value));
    } else if(xp_take("inc") || xp_take("dec")) {
        xp_need("(");
        XPExpr v=xp_expression(1);
        if(!v.writable) xp_error("inc/dec requires a variable");
        const char *step=xp_take(",")?xp_expression(1).code:"1";
        xp_need(")");
        xp_emit(xp_fmt("%s%s=(%s);",v.code,*tok=='i'?"+":"-",step));
    } else if(xp_take("write") || xp_take("writeln") || xp_take("read") || xp_take("readln")) {
        xp_io(*tok=='r',tok[strlen(tok)-1]=='n');
    } else if(!xp_is(";") && !xp_is("else") && !xp_is("end") && !xp_is("until")) {
        XPExpr lhs=xp_primary();
        if(xp_take(":=")) {
            if(!lhs.writable || lhs.type->kind==XT_OPEN) xp_error("assignment target is not writable");
            XPExpr rhs=xp_expression(1);
            xp_emit(xp_fmt("%s=%s;",lhs.code,xp_cast(lhs.type,rhs)));
        } else {
            if(lhs.writable || lhs.known) xp_error("assignment or procedure expected");
            xp_emit(xp_fmt("%s;",lhs.code));
        }
    }
    xp->depth--;
}

/* Some Pascal programs take the address of a typed byte constant containing
 * an i386 stdcall wrapper around int 40h. Match the entire constant, keeping
 * its data available for normal array access. Only the known wrappers get a
 * callable native address. Their procedure signatures are checked on use. */
static XPType *xp_api_type(const char *cname,XPType *result,const char *args);
static XPExpr *xp_native_wrapper(const unsigned char *bytes,long len) {
    static const unsigned char notes[]={
        0x56,0xb8,55,0,0,0,0x53,0x89,0xc3,0x8b,0x74,0x24,12,0xcd,0x40,0x5b,0x5e,0xc2,4,0
    };
    static const unsigned char mode[]={
        0x53,0xb8,66,0,0,0,0xbb,1,0,0,0,0x8b,0x4c,0x24,8,0xcd,0x40,0x5b,0xc2,4,0
    };
    XPExpr fn;
    if(len==sizeof notes && !memcmp(bytes,notes,len))
        fn=xp_value(xp_api_type(NULL,xp->nothing,"p"),"xp_beepnotes");
    else if(len==sizeof mode && !memcmp(bytes,mode,len))
        fn=xp_value(xp_api_type(NULL,xp->nothing,"i"),"xp_setkeyboardinputmode");
    else return NULL;
    XPExpr *wrapper=tcc_malloc(sizeof *wrapper);
    *wrapper=fn;
    return wrapper;
}
static const char *xp_literal(XPType *t,XPExpr **wrapper) {
    if(t->kind==XT_SET && xp_take("[")) {
        unsigned bits[8]={0};
        if(!xp_take("]")) {
            do {
                XPExpr first=xp_expression(1);
                XPExpr last=xp_take("..")?xp_expression(1):first;
                if(!first.known || !last.known || (unsigned long)first.value>255 ||
                   (unsigned long)last.value>255) xp_error("constant set element outside 0..255");
                for(int i=first.value;i<=last.value;i++) bits[i>>5]|=1u<<(i&31);
            } while(xp_take(","));
            xp_need("]");
        }
        return xp_fmt("{{%uu,%uu,%uu,%uu,%uu,%uu,%uu,%uu}}",bits[0],bits[1],bits[2],bits[3],
                      bits[4],bits[5],bits[6],bits[7]);
    }
    if(t==xp->string && xp->token==XP_LITERAL) {
        const char *value=xp_fmt("{%s}",xp->word);
        xp_next();
        return value;
    }
    if(t->kind!=XT_ARRAY && t->kind!=XT_RECORD) return xp_cast(t,xp_expression(1));
    XPBuf init={0};
    xp_need("(");
    if(t->kind==XT_ARRAY) {
        unsigned char bytes[21];
        long len=t->high-t->low+1;
        int candidate=wrapper && xp->gui && t->item==xp->byte && len<=sizeof bytes;
        xp_put(&init,"{{");
        for(long i=t->low;i<=t->high;i++) {
            if(i>t->low) { xp_need(","); xp_put(&init,","); }
            if(candidate) {
                XPExpr v=xp_expression(1);
                if(v.known && (unsigned long)v.value<=255) bytes[i-t->low]=v.value;
                else candidate=0;
                xp_put(&init,xp_cast(t->item,v));
            } else xp_put(&init,xp_literal(t->item,NULL));
        }
        xp_put(&init,"}}");
        if(candidate) *wrapper=xp_native_wrapper(bytes,len);
    } else {
        xp_put(&init,"{");
        for(XPParam *f=t->fields;f;f=f->next) {
            if(f!=t->fields) { xp_need(";"); xp_put(&init,","); }
            xp_need(f->name); xp_need(":");
            xp_put(&init,xp_literal(f->type,NULL));
        }
        xp_put(&init,"}");
    }
    xp_need(")");
    return init.s;
}
static void xp_declarations(void);
static int xp_same_signature(XPType *a,XPType *b) {
    if(a->item!=b->item) return 0;
    XPParam *l=a->fields,*r=b->fields;
    for(;l && r;l=l->next,r=r->next) {
        if(l->byref!=r->byref) return 0;
        if(l->type!=r->type && !(l->type->kind==XT_OPEN && r->type->kind==XT_OPEN &&
                                 l->type->item==r->type->item)) return 0;
    }
    return !l && !r;
}
static const char *xp_bind_interface(XPType *t,XPExpr v) {
    if(v.type->kind!=XT_RECORD && v.type->kind!=XT_ARRAY) xp_error("interface receiver expected");
    const char *tmp=xp_temp(t);
    XPBuf bind={0};
    /* Typed constants are stored in the static data section. Keep their
     * address, so methods returning pointers refer to the original object. */
    xp_put(&bind,xp_fmt("((%s.self=(void *)&(%s))",tmp,v.code));
    for(XPParam *f=t->fields;f;f=f->next) {
        XPSym *m=xp_find(xp_method_key(v.type,f->name));
        if(!m || !m->proc || !xp_same_signature(m->expr.type,f->type))
            xp_error(xp_fmt("missing or incompatible method '%s'",f->name));
        xp_link(m->proc);
        xp_put(&bind,xp_fmt(",(%s.%s=%s)",tmp,f->cname,m->expr.code));
    }
    return xp_fmt("%s,%s)",bind.s,tmp);
}
static void xp_routine(int function) {
    xp_enter();
    XPProc *outer=xp->current;
    XPProc *p=tcc_mallocz(sizeof *p);
    p->parent=outer;
    p->name=xp_id();
    const char *receiver=NULL,*method=p->name;
    XPType *target=NULL;
    if(xp_take("for")) {
        if(outer) xp_error("nested method declaration");
        receiver=xp_id();
        xp_need(":");
        target=xp_read_type();
        if(target->kind!=XT_ARRAY && target->kind!=XT_RECORD) xp_error("record or array receiver expected");
        p->name=xp_method_key(target,method);
    }
    p->cname=xp_unique();
    p->type=xp_type(XT_FUNC,NULL);
    const char *args=xp_signature(p->type);
    if(function) { xp_need(":"); p->type->item=xp_read_type(); }
    else p->type->item=xp->nothing;
    XPType *ret=p->type->item;
    if(!xp_take("stdcall")) xp_take("cdecl");
    xp_need(";");
    XPSym *routine=xp_find(p->name);
    int prototype=xp->interface;
    if(!prototype && xp_take("forward")) { prototype=1; xp_need(";"); }
    if(routine && !routine->imported && routine->owner==outer && routine->kind==XS_PROC &&
       routine->proc->forward && !prototype) {
        if(!xp_same_signature(p->type,routine->proc->type)) xp_error("routine signature mismatch");
        routine->proc->type=p->type;
        p=routine->proc;
        p->forward=0;
    } else {
        p->next=xp->procs; xp->procs=p;
        routine=xp_define(p->name,XS_PROC,xp_value(p->type,p->cname));
        routine->proc=p;
        routine->receiver=target;
        routine->method=method;
        if(prototype) { p->forward=1; xp->depth--; return; }
    }
    if(outer) {
        outer->has_children=1;
        args=p->type->fields?xp_fmt("void **xp_parent,%s",args):"void **xp_parent";
    }
    if(target) args=p->type->fields?xp_fmt("void *xp_self,%s",args):"void *xp_self";
    p->signature=xp_fmt("static %s %s(%s)",ret->cname,p->cname,args);
    XPSym *before=xp->symbols;
    xp->current=p;
    if(target) {
        XPExpr self=xp_value(target,xp_fmt("(*((%s *)xp_self))",target->cname));
        self.writable=1;
        xp_define(receiver,XS_VAR,self);
    }
    for(XPParam *a=p->type->fields;a;a=a->next) {
        XPExpr v=xp_value(a->type,a->byref?xp_fmt("(*%s)",a->cname):a->cname);
        v.writable=1;
        if(a->type->kind==XT_OPEN) v.extent=xp_fmt("%s_len",a->cname);
        xp_define(a->name,XS_VAR,v);
    }
    if(function) {
        XPExpr v=xp_value(ret,"xp_result");
        v.writable=1;
        xp_define("result",XS_VAR,v);
        xp_emit(xp_fmt("%s xp_result={0};\n",ret->cname));
    }
    xp_declarations();
    if(p->bindings.s) xp_emit(p->bindings.s);
    xp_need("begin");
    xp_block("end");
    xp_need(";");
    if(function) xp_emit("return xp_result;");
    xp->symbols=before;
    xp->current=outer;
    xp->depth--;
}
static void xp_declarations(void) {
    while(!xp_is("begin") && !xp_is("implementation") && !xp_is("initialization") && !xp_is("end")) {
        if(xp_take("function")) { xp_routine(1); continue; }
        if(xp_take("procedure")) { xp_routine(0); continue; }
        int vars=xp_take("var"),types=!vars && xp_take("type");
        if(!vars && !types) xp_need("const");
        do {
            if(vars) {
                XPParam *list=xp_group(0);
                const char *init=NULL;
                if(xp_take("=")) {
                    if(list->type->kind==XT_ARRAY || list->type->kind==XT_RECORD) {
                        const char *literal=xp_literal(list->type,NULL);
                        init=xp_unique();
                        xp_put(&xp->decls,xp_fmt("static const %s %s=%s;\n",list->type->cname,init,literal));
                    } else init=xp_cast(list->type,xp_expression(1));
                }
                for(XPParam *f=list;f;f=f->next) {
                    XPExpr v=xp_value(f->type,xp_unique());
                    v.writable=1;
                    /* Large compiler tables outgrow K64APP01's static RW
                     * region. Preserve their shape and zero initialization,
                     * and reserve them before any unit initializer runs. */
                    XPType *t=f->type;
                    if(!xp->current && t->kind==XT_ARRAY &&
                       (t->high-t->low>=255 || t->item->kind==XT_ARRAY || t->item->kind==XT_RECORD)) {
                        xp_put(&xp->decls,xp_fmt("static %s *%s;\n",t->cname,v.code));
                        xp_put(&xp->storage,xp_fmt("%s=xp_allocate(sizeof(%s));memset(%s,0,sizeof(%s));\n",
                                                  v.code,t->cname,v.code,t->cname));
                        v.code=xp_fmt("(*%s)",v.code);
                    } else {
                        xp_put(xp->current?&xp->current->body:&xp->decls,
                               xp_fmt("%s%s %s%s;\n",xp->current?"":"static ",t->cname,v.code,
                                      xp->current && t==xp->filetype?"={0}":""));
                    }
                    xp_define(f->name,XS_VAR,v);
                    if(init) xp_put(xp->current?&xp->current->body:&xp->init,xp_fmt("%s=%s;\n",v.code,init));
                }
            } else {
                const char *name=xp_id();
                if(types) {
                    xp_need("=");
                    xp_typename(name,xp_read_type());
                } else if(xp_take(":")) {
                    XPType *t=xp_read_type();
                    xp_need("=");
                    const char *v=xp_unique();
                    XPExpr *wrapper=NULL;
                    xp_put(&xp->decls,xp_fmt("static const %s %s=%s;\n",t->cname,v,xp_literal(t,&wrapper)));
                    xp_define(name,XS_CONST,xp_value(t,v))->native_wrapper=wrapper;
                } else {
                    xp_need("=");
                    XPExpr v=xp_expression(1);
                    v.writable=0;
                    xp_define(name,XS_CONST,v);
                }
            }
            xp_need(";");
        } while(!xp_is("implementation")&&!xp_is("initialization")&&!xp_is("end")&&
                !xp_is("begin")&&!xp_is("var")&&!xp_is("type")&&!xp_is("const")&&
                !xp_is("procedure")&&!xp_is("function") && xp->token==XP_ID);
        xp_resolve_pointers();
    }
}

static XPType *xp_api_record(const char *name,const char *a,const char *b,const char *c) {
    XPType *t=xp_type(XT_RECORD,xp_fmt("xp_%s",name));
    xp_typename(name,t);
    const char *names[]={a,b,c};
    XPParam **tail=&t->fields;
    for(int i=0;i<3 && names[i];i++) {
        XPParam *f=tcc_mallocz(sizeof *f);
        f->type=xp->integer;
        f->name=f->cname=names[i];
        *tail=f; tail=&f->next;
    }
    return t;
}
/* Parameters in native unit declarations follow the Pascal signatures.
 * Reference parameters are passed through xp_invoke just like user routines. */
static XPType *xp_api_type(const char *cname,XPType *result,const char *args) {
    XPType *fn=xp_type(XT_FUNC,cname);
    fn->item=result;
    XPParam **tail=&fn->fields;
    while(*args) {
        XPParam *p=tcc_mallocz(sizeof *p);
        switch(*args++) {
        case 'i': p->type=xp->integer; break;
        case '1': p->type=xp->integer; p->default_code="1"; break;
        case 'F': p->type=xp->filetype; p->byref=1; break;
        case 'I': p->type=xp->integer; p->byref=1; break;
        case 's': p->type=xp->string; break;
        case 'S': p->type=xp->string; p->byref=1; break;
        case 'D': p->type=xp->real; p->byref=1; break;
        case 'c': p->type=xp->pchar; break;
        case 'p': p->type=xp->pointer; break;
        case 'b': p->type=xp->nothing; p->byref=1; break; /* untyped var */
        case 'a': p->type=xp->paddr; break;
        case 'A': p->type=xp->paddr; p->byref=1; break;
        case 'R': p->type=xp->request; p->byref=1; break;
        case 'k': p->type=xp->keycb; break;
        case 't': p->type=xp->sectioncb; break;
        default: xp_error("invalid native function declaration");
        }
        *tail=p; tail=&p->next;
    }
    return fn;
}
static void xp_api(const char *name,XPType *result,const char *args) {
    xp_builtin(name,xp_api_type(NULL,result,args));
}
static void xp_crt_symbols(void) {
    static const char *const colors[]={"black","blue","green","cyan","red","magenta",
        "brown","lightgray","darkgray","lightblue","lightgreen","lightcyan","lightred",
        "lightmagenta","yellow","white"};
    for(int i=0;i<16;i++) xp_define(colors[i],XS_CONST,xp_constant(xp->integer,i));
    XPType *key=xp_api_record("tkey","charcode","scancode",NULL);
    key->fields->type=key->fields->next->type=xp->character;
    xp_typename("pkey",xp_pointer(key));
    xp_api("crt_initialization",xp->nothing,"");
    xp_api("gotoxy",xp->nothing,"ii");
    xp_api("wherex",xp->integer,"");
    xp_api("wherey",xp->integer,"");
    xp_api("normvideo",xp->integer,"");
    xp_api("textbackground",xp->integer,"i");
    xp_api("textcolor",xp->integer,"i");
    xp_api("clreol",xp->nothing,"");
    xp_api("clrscr",xp->nothing,"");
    xp_api("keypressed",xp->boolean,"");
    xp_api("readkey",xp->character,"");
    xp_api("readkeyex",key,"");
    xp_api("readkeyword",xp_find("word")->expr.type,"");
    xp_api("settitle",xp->nothing,"s");
    xp_api("delay",xp->nothing,"i");
}
static void xp_libini_symbols(void) {
    xp->keycb=xp_api_type("xp_tinikeycallback",xp->nothing,"cccc");
    xp->sectioncb=xp_api_type("xp_tinisectioncallback",xp->nothing,"cc");
    xp_typename("tinikeycallback",xp->keycb);
    xp_typename("tinisectioncallback",xp->sectioncb);
    xp_api("libini_initialization",xp->nothing,"");
    xp_api("ini_enum_sections",xp->integer,"ct");
    xp_api("ini_enum_keys",xp->integer,"cck");
    xp_api("ini_get_str",xp->integer,"cccbic");
    xp_api("ini_get_int",xp->integer,"ccci");
    xp_api("ini_get_color",xp->integer,"ccci");
    xp_api("ini_set_str",xp->integer,"cccbi");
    xp_api("ini_set_int",xp->integer,"ccci");
    xp_api("ini_set_color",xp->integer,"ccci");
    xp_api("ini_get_shortcut",xp->integer,"ccciI");
    xp_api("ini_del_section",xp->integer,"cc");
}
static void xp_member(XPType *t,const char *name,XPType *type) {
    XPParam *p=tcc_mallocz(sizeof *p);
    p->type=type;
    p->name=p->cname=name;
    p->next=t->fields;
    t->fields=p;
}
static void xp_network_symbols(void) {
    static const char *const constants[]={
        "sock_stream","sock_dgram","sock_raw","ipproto_ip","ipproto_icmp","ipproto_tcp",
        "ipproto_udp","ipproto_raw","ip_ttl","af_unspec","af_local","af_inet4","af_inet6",
        "pf_unspec","pf_local","pf_inet4","pf_inet6","ai_passive","ai_canonname",
        "ai_numerichost","ai_numericserv","ai_addrconfig",NULL
    };
    for(int i=0;constants[i];i++) xp_builtin(constants[i],xp->integer);
    XPType *word=xp_find("word")->expr.type,*byte=xp_find("byte")->expr.type;
    XPType *addr=xp_api_record("tsockaddr","sin_addr",NULL,NULL);
    xp_member(addr,"sin_family",word);
    xp_member(addr,"sin_port",word);
    XPType *zero=xp_type(XT_ARRAY,"xp_sockpadding");
    zero->item=byte; zero->high=7;
    xp_member(addr,"sin_zero",zero);
    XPType *sock=xp_pointer(addr);
    xp_typename("psockaddr",sock);
    XPType *info=xp_api_record("taddrinfo","ai_flags","ai_family","ai_socktype");
    xp->paddr=xp_pointer(info);
    xp_typename("paddrinfo",xp->paddr);
    xp_member(info,"ai_protocol",xp->integer);
    xp_member(info,"ai_addrlen",xp->integer);
    xp_member(info,"ai_addr",sock);
    xp_member(info,"ai_canonname",xp->pchar);
    xp_member(info,"ai_next",xp->paddr);
    xp->request=xp_api_record("treqdata","socketnum","service","flags");
    xp_member(xp->request,"reqid",word);
    xp_member(xp->request,"socktype",byte);
    xp_member(xp->request,"reserved1",byte);
    XPType *reserved=xp_type(XT_ARRAY,"xp_reqpadding");
    reserved->item=byte; reserved->high=15;
    xp_member(xp->request,"reserved",reserved);
    xp_typename("preqdata",xp_pointer(xp->request));
    xp_api("network_initialization",xp->nothing,"");
    xp_api("inet_ntoa",xp->pchar,"i");
    xp_api("inet_addr",xp->integer,"c");
    xp_api("getaddrinfo",xp->integer,"ccaA");
    xp_api("freeaddrinfo",xp->nothing,"a");
    xp_api("getaddrinfo_start",xp->integer,"ccaAR");
    xp_api("getaddrinfo_process",xp->integer,"RA");
    xp_api("getaddrinfo_abort",xp->nothing,"R");
}
#include "dialog.inc"
#include "libimg.inc"
#include "tinygl.inc"
static void xp_gui_symbols(void) {
    static const char *const constants[]={
        "window_border_size","ws_skinned_fixed","ws_skinned_sizable","ws_fixed",
        "ws_sizable","ws_no_draw","ws_transparent_fill","ws_gradient_fill",
        "ws_client_coords","ws_caption","caption_movable","caption_nonmovable",
        "redraw_event","key_event","button_event","mouse_event",
        "em_redraw","em_key","em_button","em_mouse",
        "dt_x1","dt_x2","dt_x3","dt_x4","dt_x5","dt_x6","dt_x7","dt_x8",
        "dt_cp866_6x9","dt_cp866_8x16","dt_utf16le_8x16","dt_utf8_8x16",
        "dt_transparent_fill","dt_fill_opaque","dt_zstring","bs_transparent_fill","bs_no_frame",NULL
    };
    for(int i=0;constants[i];i++) xp_builtin(constants[i],xp->integer);
    XPType *mode=xp_type(XT_ENUM,"int");
    mode->high=1;
    xp_typename("tkeyboardinputmode",mode);
    xp_define("kmchar",XS_CONST,xp_constant(mode,0));
    xp_define("kmscan",XS_CONST,xp_constant(mode,1));
    XPType *box=xp_api_record("tbox","left","top","width");
    xp_member(box,"height",xp->integer);
    XPType *info=xp_api_record("tthreadinfo","cpuusage","identifier","threadstate");
    xp_member(info,"client",box);
    xp_member(info,"window",box);
    xp_member(info,"winstackpos",xp->integer);
    xp_member(info,"windowstate",xp->integer);
    xp_member(info,"eventmask",xp->integer);
    xp_member(info,"keyboardmode",xp->integer);
    xp_member(info,"memaddress",xp_find("nativeuint")->expr.type);
    xp_member(info,"memusage",xp_find("nativeuint")->expr.type);
    XPType *thread=xp_api_type(NULL,xp->integer,"ib");
    thread->fields->next->type=info;
    xp_builtin("getthreadinfo",thread);
    xp_api("getbutton",xp_api_record("tbuttoninput","id","mousebutton","hiid"),"");
    xp_api("getscreensize",xp_api_record("tsize","width","height",NULL),"");
    xp_api("getwindowmousepos",xp_api_record("tpoint","x","y","val"),"");
    xp_api("getkey",xp_api_record("tkeyboardinput","flag","code","scancode"),"");
    xp_api("seteventmask",xp->integer,"i");
    xp_api("getmousebuttons",xp->integer,"");
    xp_api("waitevent",xp->integer,"");
    xp_api("checkevent",xp->integer,"");
    xp_api("waiteventbytime",xp->integer,"i");
    xp_api("exitthread",xp->nothing,"");
    xp_api("sleep",xp->nothing,"i");
    xp_api("begindraw",xp->nothing,"");
    xp_api("enddraw",xp->nothing,"");
    xp_api("drawwindow",xp->nothing,"iiiisiii");
    xp_api("drawbutton",xp->nothing,"iiiiiii");
    xp_api("drawtext",xp->nothing,"iisiiii");

    XPType *attributes=xp_find("tfileattributes")->expr.type;
    XPType *entry=xp_api_record("tdirectoryentry",NULL,NULL,NULL);
    xp_member(entry,"name",xp->string);
    xp_member(entry,"info",attributes);
    XPSym *before=xp->symbols;
    XPType *set=xp_api_type(NULL,xp->integer,"cb");
    set->fields->next->type=attributes;
    xp_builtin("setfileattributes",set);
    xp_api("setfilesize",xp->integer,"cii");
    xp_api("createdirectory",xp->integer,"c");
    xp_api("removedirectory",xp->integer,"c");
    xp_api("deletefile",xp->integer,"c");
    xp_api("renamefile",xp->integer,"cc");
    xp_api("fileexists",xp->boolean,"c");
    xp_api("directoryexists",xp->boolean,"c");
    XPType *page=xp_api_type(NULL,xp->integer,"cibI");
    page->fields->next->next->type=entry;
    xp_builtin("readdirectory",page);
    xp_builtin("readfolder",page);
    xp_api("getcurrentdir",xp->string,"");
    xp_api("setcurrentdir",xp->boolean,"c");
    xp_api("setappdirascurrent",xp->boolean,"");
    for(XPSym *s=xp->symbols;s!=before;s=s->next) s->file_api=1;
}
static void xp_system(void) {
    xp->nothing=xp_type(XT_VOID,"void");
    xp_typename("integer",xp->integer=xp_type(XT_INT,"int"));
    xp_typename("longint",xp->integer);
    XPType *card=xp_type(XT_INT,"unsigned");
    xp_typename("cardinal",card);
    xp_typename("longword",card);
    xp_typename("dword",card);
    xp_typename("byte",xp->byte=xp_type(XT_INT,"unsigned char"));
    xp_typename("word",xp_type(XT_INT,"unsigned short"));
    xp_typename("smallint",xp_type(XT_INT,"short"));
    xp_typename("shortint",xp_type(XT_INT,"signed char"));
    xp_typename("boolean",xp->boolean=xp_type(XT_BOOL,"int"));
    xp_typename("char",xp->character=xp_type(XT_CHAR,"unsigned char"));
    xp_typename("real",xp->real=xp_type(XT_REAL,"double"));
    xp_typename("double",xp->real);
    xp_typename("extended",xp->real);
    xp_define("maxstrlength",XS_CONST,xp_constant(xp->integer,255));
    xp_define("pi",XS_CONST,xp_value(xp->real,"3.14159265358979323846"));
    xp_typename("single",xp_type(XT_REAL,"float"));
    xp_typename("string",xp->string=xp_type(XT_STR,"xp_string"));
    xp_typename("ansichar",xp->character);
    xp_typename("pointer",xp->pointer=xp_pointer(xp->nothing));
    xp->pchar=xp_pointer(xp->character);
    xp->pchar->cname="char *";
    xp_typename("pchar",xp->pchar);
    xp_typename("pansichar",xp->pchar);
    xp_typename("ppansichar",xp_pointer(xp->pchar));
    xp_typename("pstring",xp->pstring=xp_pointer(xp->string));
    xp_typename("nativeint",xp_type(XT_INT,"long"));
    xp_typename("nativeuint",xp_type(XT_INT,"unsigned long"));
    xp_typename("file",xp->filetype=xp_type(XT_FILE,"xp_file"));
    xp_typename("text",xp->filetype);
    xp_api("gettickcount",xp->integer,"");
    /* These packed fields may be passed by reference. Match the byte and
     * word widths in System.pas so a write cannot overwrite the next one. */
    XPType *byte=xp_find("byte")->expr.type;
    XPType *date=xp_api_record("tfiledate",NULL,NULL,NULL);
    xp_member(date,"year",xp_find("word")->expr.type);
    xp_member(date,"month",byte);
    xp_member(date,"day",byte);
    XPType *time=xp_api_record("tfiletime",NULL,NULL,NULL);
    xp_member(time,"zero",byte);
    xp_member(time,"hours",byte);
    xp_member(time,"minutes",byte);
    xp_member(time,"seconds",byte);
    XPType *info=xp_api_record("tfileattributes","attributes","flags","sizelo");
    xp_member(info,"sizehi",xp->integer);
    const char *stamps[]={"creation","access","modify"};
    for(int i=0;i<3;i++) {
        xp_member(info,xp_fmt("%sdate",stamps[i]),date);
        xp_member(info,xp_fmt("%stime",stamps[i]),time);
    }
    XPSym *before=xp->symbols;
    xp_api("createfile",xp->integer,"c");
    xp_api("k64replacefile",xp->integer,"cpi");
    xp_api("k64deletefile",xp->integer,"c");
    XPType *stat=xp_api_type(NULL,xp->integer,"cb");
    stat->fields->next->type=info;
    xp_builtin("getfileattributes",stat);
    xp_api("readfile",xp->integer,"cbiiiI");
    xp_api("writefile",xp->integer,"cbiiiI");
    xp_api("assign",xp->nothing,"Fs");
    xp_api("reset",xp->nothing,"F1");
    xp_api("rewrite",xp->nothing,"F1");
    xp_api("close",xp->nothing,"F");
    xp_api("blockwrite",xp->nothing,"Fbi");
    xp_api("blockread",xp->nothing,"FbiI");
    xp_api("seek",xp->nothing,"Fi");
    xp_api("filesize",xp->integer,"F");
    xp_api("filepos",xp->integer,"F");
    xp_api("eof",xp->boolean,"F");
    xp_api("ioresult",xp->integer,"");
    for(XPSym *s=xp->symbols;s!=before;s=s->next) s->file_api=1;
    xp_api("ival",xp->nothing,"sII");
    xp_api("val",xp->nothing,"sDI");
    xp_api("setlength",xp->nothing,"Si");
    xp_define("true",XS_CONST,xp_constant(xp->boolean,1));
    xp_define("false",XS_CONST,xp_constant(xp->boolean,0));
}
static void xp_source(const char *path,int input) {
    enum { limit=1024*1024 };
    int used=0,capacity=4096;
    char *src=tcc_malloc(capacity+1);
    for(;;) {
        int n=read(input,src+used,capacity+1-used);
        if(n<0) tcc_error("XDPK: error reading '%s'",path);
        if(!n) break;
        used+=n;
        if(used>limit) tcc_error("XDPK: source larger than 1 MiB");
        if(used>capacity) {
            capacity*=2;
            src=tcc_realloc(src,capacity+1);
        }
    }
    src[used]=0;
    if(strlen(src)!=used) tcc_error("XDPK: binary input '%s'",path);
    xp->source=src;
    xp->path=path;
    xp->cur=src+(used>=3 && !memcmp(src,"\xef\xbb\xbf",3)?3:0);
    xp->line=xp->token_line=1;
    const char *base=strrchr(path,'/');
    char *label=tcc_strdup(base?base+1:path);
    for(char *p=label;*p;p++)
        if(!xp_letter(*p) && !xp_digit(*p) && *p!='.' && *p!='-') *p='_';
    xp->label=label;
    xp_next();
}

static void xp_uses(void);
static void xp_load_unit(XPUnit *unit,const char *spelling) {
    xp_enter();
    const char *slash=strrchr(xp->path,'/');
    const char *dir=slash?xp_span(xp->path,slash+1):"";
#ifdef K64_HOST_INCLUDE
    const char *installed=K64_HOST_INCLUDE "/../../xdpk/units/";
#else
    const char *installed="/KOLIBRIOS/DEVELOP/XDPASCAL/UNITS/";
#endif
    const char *path=NULL;
    int input=-1;
    const char *paths[]={dir,xp_fmt("%sunits/",dir),installed};
    for(int i=0;i<3 && input<0;i++) {
        path=xp_fmt("%s%s.pas",paths[i],spelling);
        input=open(path,O_RDONLY);
    }
    if(input<0) xp_error(xp_fmt("cannot find unit '%s'",spelling));
    add_input(xp->compiler,path);
    /* Each unit sees System and its own uses clauses. Keep a separate
     * token cursor, label and namespace while sharing one code generator. */
    XPState *saved=tcc_malloc(sizeof *saved);
    *saved=*xp;
    xp->symbols=xp->system;
    xp->interface=0;
    xp->uses_mask=0;
    xp_source(path,input);
    close(input);
    xp_need("unit");
    xp_need(unit->name);
    xp_need(";");
    xp_need("interface");
    xp_uses();
    unit->stop=xp->symbols;
    xp->interface=1;
    xp_declarations();
    xp->interface=0;
    unit->exports=xp->symbols;
    xp_need("implementation");
    xp_uses();
    xp_declarations();
    if(xp_take("begin") || xp_take("initialization")) {
        /* Initializers run exactly once, after dependency initializers. */
        XPBuf main_body=xp->program->body;
        xp->program->body=xp->init;
        xp->current=xp->program;
        xp_block("end");
        xp->current=NULL;
        xp->init=xp->program->body;
        xp->program->body=main_body;
    } else xp_need("end");
    xp_need(".");
    if(xp->token!=XP_END) xp_error("text after unit");
    unit->ready=1;
    tcc_free(xp->source);
    xp->source=saved->source;
    xp->path=saved->path; xp->label=saved->label;
    xp->cur=saved->cur; xp->word=saved->word;
    xp->token=saved->token; xp->number=saved->number;
    xp->line=saved->line; xp->token_line=saved->token_line;
    xp->symbols=saved->symbols;
    xp->interface=saved->interface;
    xp->uses_mask=saved->uses_mask;
    tcc_free(saved);
    xp->depth--;
}
static void xp_import(void) {
    if(xp->token!=XP_ID) xp_error("unit name expected");
    const char *spelling=xp_span(xp->cur-strlen(xp->word),xp->cur);
    const char *name=xp_id();
    XPUnit *unit=xp->units;
    while(unit && strcmp(unit->name,name)) unit=unit->next;
    if(!unit) {
        unit=tcc_mallocz(sizeof *unit);
        unit->name=name;
        unit->next=xp->units;
        xp->units=unit;
        xp_load_unit(unit,spelling);
    } else if(!unit->ready) xp_error(xp_fmt("circular unit reference '%s'",name));
    for(XPSym *s=unit->exports;s!=unit->stop;s=s->next) {
        XPSym *copy=tcc_malloc(sizeof *copy);
        *copy=*s;
        copy->imported=1;
        copy->next=xp->symbols;
        xp->symbols=copy;
    }
}
static void xp_uses(void) {
    if(!xp_take("uses")) return;
    do {
        if(xp_take("kolibrios")) {
            if(!(xp->uses_mask&1)) xp_gui_symbols();
            xp->uses_mask|=1; xp->gui=1;
        } else if(xp_take("libini")) {
            if(!(xp->uses_mask&2)) xp_libini_symbols();
            xp->uses_mask|=2; xp->ini=1;
        } else if(xp_take("network")) {
            if(!(xp->uses_mask&4)) xp_network_symbols();
            xp->uses_mask|=4; xp->network=1;
        } else if(xp_take("crt")) {
            if(!(xp->uses_mask&8)) xp_crt_symbols();
            xp->uses_mask|=8; xp->crt=1;
        } else if(xp_take("opendlg")) {
            if(!(xp->uses_mask&16)) xp_dialog_symbols(0);
            xp->uses_mask|=16; xp->dialog=1;
        } else if(xp_take("colordlg")) {
            if(!(xp->uses_mask&32)) xp_dialog_symbols(1);
            xp->uses_mask|=32; xp->dialog=1;
        } else if(xp_take("libimg")) {
            if(!(xp->uses_mask&64)) xp_libimg_symbols();
            xp->uses_mask|=64; xp->libimg=1;
        } else if(xp_take("tinygl")) {
            if(!(xp->uses_mask&128)) xp_tinygl_symbols();
            xp->uses_mask|=128; xp->tinygl=1;
        } else xp_import();
    } while(xp_take(","));
    xp_need(";");
}

static char *xp_translate(TCCState *compiler,const char *path,int input,int nosmart) {
    xp=tcc_mallocz(sizeof *xp);
    xp->compiler=compiler;
    xp_source(path,input);
    xp_system();
    xp->system=xp->symbols;
    for(XPSym *s=xp->system;s;s=s->next) s->imported=1;
    xp_need("program");
    xp->program=tcc_mallocz(sizeof *xp->program);
    xp->program->name=xp_id();
    xp_need(";");
    xp_uses();
    xp_declarations();
    xp->current=xp->program;
    xp_need("begin");
    xp_block("end");
    xp_need(".");
    if(xp->token!=XP_END) xp_error("text after program");
    for(XPProc *p=xp->procs;p;p=p->next)
        if(p->forward) xp_error(xp_fmt("missing implementation of '%s'",p->name));
    xp->program->next=xp->procs;
    xp->program->live=1;
    int changed;
    do {
        changed=0;
        for(XPProc *p=xp->program;p;p=p->next) {
            if(nosmart) p->live=1;
            if(!p->live) continue;
            for(XPRef *r=p->calls;r;r=r->next)
                if(!r->target->live) { r->target->live=1; changed=1; }
        }
    } while(changed);
    XPBuf out={0};
    if(xp->files) xp_put(&out,"#define XP_FILES 1\n");
    xp_put(&out,xp_runtime);
    xp_put(&out,"\n");
    if(xp->sets) { xp_put(&out,xp_sets); xp_put(&out,"\n"); }
    if(xp->files) { xp_put(&out,xp_files); xp_put(&out,"\n"); }
    if(xp->gui) { xp_put(&out,xp_kolibri); xp_put(&out,"\n"); }
    if(xp->crt) { xp_put(&out,xp_crt); xp_put(&out,"\n"); }
    if(xp->ini) { xp_put(&out,xp_libini); xp_put(&out,"\n"); }
    if(xp->network) { xp_put(&out,xp_network); xp_put(&out,"\n"); }
    if(xp->dialog) { xp_put(&out,xp_dialog); xp_put(&out,"\n"); }
    if(xp->libimg) { xp_put(&out,xp_libimg); xp_put(&out,"\n"); }
    if(xp->tinygl) { xp_put(&out,xp_tinygl); xp_put(&out,"\n"); }
    if(xp->decls.s) xp_put(&out,xp->decls.s);
    for(XPProc *p=xp->procs;p;p=p->next)
        if(p->live) xp_put(&out,xp_fmt("%s;\n",p->signature));
    for(XPProc *p=xp->procs;p;p=p->next) {
        if(!p->live) continue;
        xp_put(&out,xp_fmt("%s{\n",p->signature));
        if(p->has_children)
            xp_put(&out,xp_fmt("void *xp_frame[%d]={%s};",p->slots+1,p->parent?"xp_parent":"0"));
        if(p->temps.s) xp_put(&out,p->temps.s);
        if(p->body.s) xp_put(&out,p->body.s);
        xp_put(&out,"}\n");
    }
    xp_put(&out,"int main(int argc,char **argv){xp_init(argc,argv);\n");
    if(xp->program->temps.s) xp_put(&out,xp->program->temps.s);
    if(xp->storage.s) xp_put(&out,xp->storage.s);
    if(xp->init.s) xp_put(&out,xp->init.s);
    if(xp->program->body.s) xp_put(&out,xp->program->body.s);
    xp_put(&out,"return 0;}\n");
    tcc_free(xp->source);
    return out.s;
}
