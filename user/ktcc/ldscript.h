/* Native layout portion of KolibriOS linker scripts. Keep section numbers
 * stable for ELF references. Build a placement order only after collecting
 * all input files, COMMON, imports and the GOT. The loader may still switch
 * to the segmented ABI, in which case every address is calculated again. */
static char *script_space(char *);
static unsigned long linker_number(const char *,unsigned);
static void linker_symbol(const char *,unsigned,unsigned long);

enum { LD_RX, LD_DATA, LD_BSS, LD_DROP, LD_MAX_OPS=4096 };
typedef struct LayoutExpr LayoutExpr;
typedef struct {
    int part;
    unsigned align, symbol, width, end;
    int advance, ready, busy;
    unsigned long address, value, offset;
    char *pattern, *block;
    LayoutExpr *expr;
} LayoutOp;

typedef struct NativeLayout {
    unsigned count;
    int sections, started;
    LayoutOp *ops, **symbols;
} NativeLayout;

typedef struct {
    int part;
    LayoutOp *op;
    Section *section;
} LayoutStep;

static char *layout_token(char **cursor) {
    char *start=*cursor,*end=start;
    while((unsigned char)*end>' ' && !strchr("{}():;,=",*end) &&
          !(end[0]=='/' && end[1]=='*')) end++;
    if(end==start || end-start>255) tcc_error("invalid SECTIONS token near '%.32s'",start);
    char *name=tcc_malloc(end-start+1);
    memcpy(name,start,end-start);
    name[end-start]=0;
    *cursor=script_space(end);
    return name;
}

static char *layout_take(char *p,char ch) {
    if(*p!=ch) tcc_error("expected '%c' in SECTIONS",ch);
    return script_space(p+1);
}

static LayoutOp *layout_append(NativeLayout *layout,int part) {
    unsigned i=layout->count++;
    if(i>=LD_MAX_OPS) tcc_error("too many linker layout operations");
    if(!(i&(i-1)))
        layout->ops=tcc_realloc(layout->ops,(i?i*2:1)*sizeof(LayoutOp));
    LayoutOp *op=layout->ops+i;
    memset(op,0,sizeof(*op));
    op->part=part;
    return op;
}

/* The parser folds constants immediately so --defsym can also supply
 * assembler and partial-link constants. Keep addresses symbolic until
 * all input sections have their final compact or segmented addresses. */
enum { LX_NUMBER=256, LX_DOT, LX_NAME, LX_ADDR, LX_SIZE, LX_ALIGN, LX_NEG };
struct LayoutExpr {
    int kind;
    unsigned long value;
    char *name;
    LayoutExpr *left, *right;
};

static void layout_check_align(unsigned long n) {
    if(!n || (n&(n-1)) || n>RX_LIMIT) tcc_error("invalid script alignment");
}

static void layout_check_width(unsigned width,unsigned long value) {
    if(width<8 && value>>(width*8)) tcc_error("script literal overflow");
}

static unsigned long layout_calc(int kind,unsigned long a,unsigned long b) {
    if((kind=='/' || kind=='%') && !b) tcc_error("division by zero in linker expression");
    if((kind=='<' || kind=='>') && b>=64) tcc_error("invalid linker shift");
    switch(kind) {
    case LX_NEG: return -a;
    case '~': return ~a;
    case '+': return a+b;
    case '-': return a-b;
    case '*': return a*b;
    case '/': return a/b;
    case '%': return a%b;
    case '<': return a<<b;
    case '>': return a>>b;
    case '&': return a&b;
    case '^': return a^b;
    case '|': return a|b;
    case LX_ALIGN:
        layout_check_align(b);
        if(a>~0UL-(b-1)) tcc_error("script alignment overflow");
        return (a+b-1)&-b;
    }
    tcc_error("invalid linker expression");
    return 0;
}

static LayoutExpr *layout_node(int kind,LayoutExpr *a,LayoutExpr *b) {
    LayoutExpr *e=tcc_mallocz(sizeof(*e));
    if(a && a->kind==LX_NUMBER && (!b || b->kind==LX_NUMBER)) {
        e->kind=LX_NUMBER;
        e->value=layout_calc(kind,a->value,b?b->value:0);
        tcc_free(a);
        tcc_free(b);
    } else {
        e->kind=kind;
        e->left=a;
        e->right=b;
    }
    return e;
}

static int layout_precedence(int op) {
    switch(op) {
    case '|': return 1;
    case '^': return 2;
    case '&': return 3;
    case '<': case '>': return 4;
    case '+': case '-': return 5;
    case '*': case '/': case '%': return 6;
    }
    return 0;
}

static char *layout_atom(char **cursor) {
    char *start=*cursor,*p=start;
    while((*p>='0' && *p<='9') || (*p>='a' && *p<='z') || (*p>='A' && *p<='Z') ||
          *p=='_' || *p=='.' || *p=='$') p++;
    if(p==start || p-start>255) tcc_error("invalid linker expression near '%.32s'",start);
    char *name=tcc_malloc(p-start+1);
    memcpy(name,start,p-start);
    name[p-start]=0;
    *cursor=script_space(p);
    return name;
}

static LayoutExpr *layout_expression(char **cursor,int min,int depth) {
    if(depth>64) tcc_error("linker expression too deep");
    char *p=*cursor;
    LayoutExpr *e;
    if(*p=='(') {
        p=script_space(p+1);
        e=layout_expression(&p,1,depth+1);
        p=layout_take(p,')');
    } else if(*p=='+' || *p=='-' || *p=='~') {
        int op=*p;
        p=script_space(p+1);
        e=layout_expression(&p,7,depth+1);
        if(op!='+') e=layout_node(op=='-'?LX_NEG:op,e,NULL);
    } else {
        char *name=layout_atom(&p);
        if(name[0]>='0' && name[0]<='9') {
            unsigned len=strlen(name), suffix=name[len-1]|32;
            unsigned shift=suffix=='k'?10:suffix=='m'?20:0;
            if(shift) name[len-1]=0;
            unsigned long n=linker_number(name,10);
            if(n>(~0UL>>shift)) tcc_error("linker number overflow");
            e=layout_node(LX_NUMBER,NULL,NULL);
            e->value=n<<shift;
        } else if(!strcmp(name,".")) {
            e=layout_node(LX_DOT,NULL,NULL);
        } else if(*p=='(' && (!strcmp(name,"SIZEOF") || !strcmp(name,"ADDR"))) {
            e=layout_node(!strcmp(name,"SIZEOF")?LX_SIZE:LX_ADDR,NULL,NULL);
            p=script_space(p+1);
            e->name=layout_atom(&p);
            p=layout_take(p,')');
        } else if(*p=='(' && !strcmp(name,"ALIGN")) {
            p=script_space(p+1);
            LayoutExpr *a=layout_expression(&p,1,depth+1),*b;
            if(*p==',') {
                p=script_space(p+1);
                b=layout_expression(&p,1,depth+1);
            } else {
                b=a;
                a=layout_node(LX_DOT,NULL,NULL);
            }
            p=layout_take(p,')');
            if(b->kind==LX_NUMBER) layout_check_align(b->value);
            e=layout_node(LX_ALIGN,a,b);
        } else {
            e=layout_node(LX_NAME,NULL,NULL);
            e->name=name;
            name=NULL;
        }
        tcc_free(name);
    }
    while(layout_precedence(*p)>=min) {
        int op=*p++;
        if(op=='<' || op=='>') {
            if(*p!=op) tcc_error("invalid linker shift");
            p++;
        }
        p=script_space(p);
        LayoutExpr *b=layout_expression(&p,layout_precedence(op)+1,depth+1);
        e=layout_node(op,e,b);
    }
    *cursor=p;
    return e;
}

static LayoutExpr *layout_argument(char **cursor) {
    char *p=layout_take(*cursor,'(');
    LayoutExpr *e=layout_expression(&p,1,0);
    *cursor=layout_take(p,')');
    return e;
}

static unsigned layout_align(char **cursor) {
    LayoutExpr *e=layout_argument(cursor);
    unsigned long n=e->value;
    if(e->kind!=LX_NUMBER) tcc_error("nonconstant output section alignment");
    layout_check_align(n);
    tcc_free(e);
    return n;
}

static NativeLayout *layout_get(DefTable *defs) {
    if(!defs->layout) defs->layout=tcc_mallocz(sizeof(NativeLayout));
    return defs->layout;
}

static void layout_define(NativeLayout *layout,int part,char *name,LayoutExpr *e) {
    linker_symbol(name,SHN_ABS,0);
    LayoutOp *op=layout_append(layout,part);
    op->expr=e;
    /* An index survives symbol table reallocations when reading more objects. */
    op->symbol=find_elf_sym(symtab_section,name);
}

static void layout_defsym(DefTable *defs,char *name,char *p) {
    p=script_space(p);
    LayoutExpr *e=layout_expression(&p,1,0);
    if(*p) tcc_error("invalid --defsym expression");
    if(e->kind==LX_NUMBER) {
        linker_symbol(name,SHN_ABS,e->value);
        tcc_free(e);
    } else {
        layout_define(layout_get(defs),LD_RX,name,e);
    }
}

static char *layout_assignment(NativeLayout *layout,int part,char *name,char *p) {
    p=layout_take(p,'=');
    LayoutExpr *e=layout_expression(&p,1,0);
    if(!strcmp(name,".")) {
        if(!layout->started && part==LD_RX && e->kind==LX_NUMBER && !e->value)
            tcc_free(e); /* upstream origin zero follows the native startup */
        else {
            LayoutOp *op=layout_append(layout,part);
            op->expr=e;
            op->advance=1;
            layout->started=1;
        }
    } else {
        layout_define(layout,part,name,e);
    }
    return layout_take(p,';');
}

static char *layout_selectors(NativeLayout *layout,int part,char *p) {
    p=layout_take(p,'(');
    if(*p==')') tcc_error("empty input section list");
    while(*p!=')') {
        char *name=layout_token(&p);
        if(!strcmp(name,"COMMON")) {
            if(part!=LD_BSS) tcc_error("COMMON requires .bss");
            /* KTCC coalesces tentative definitions into the ordinary BSS. */
            tcc_free(name);
            name=tcc_strdup(".bss");
        }
        char *star=strchr(name,'*');
        if((star && star[1]) || strchr(name,'?') || strchr(name,'['))
            tcc_error("unsupported input section pattern '%s'",name);
        layout_append(layout,part)->pattern=name;
        if(*p==',') p=script_space(p+1);
    }
    return script_space(p+1);
}

static char *script_sections(DefTable *defs,char *p) {
    if(defs->layout && defs->layout->sections) tcc_error("multiple SECTIONS blocks");
    if(*p!='{') tcc_error("unsupported linker script SECTIONS syntax");
    NativeLayout *layout=layout_get(defs);
    layout->sections=1;
    int last=LD_RX;
    p=script_space(p+1);
    while(*p!='}') {
        char *name=layout_token(&p);
        if(*p=='=') {
            p=layout_assignment(layout,last,name,p);
            tcc_free(name);
            continue;
        }
        int part;
        if(!strcmp(name,".text") || !strcmp(name,".rodata") || !strcmp(name,".rdata")) part=LD_RX;
        else if(!strcmp(name,".data")) part=LD_DATA;
        else if(!strcmp(name,".bss")) part=LD_BSS;
        else if(!strcmp(name,"/DISCARD/")) part=LD_DROP;
        else tcc_error("unsupported output section '%s'",name);
        if(part<last) tcc_error("incompatible K64 section order");
        if(part!=LD_DROP) last=part;
        if(*p!=':') {
            /* Upstream .text 0: starts just past K64APP01 and its startup. */
            char *address=layout_token(&p);
            if(strcmp(name,".text") || layout->started || linker_number(address,10))
                tcc_error("unsupported output section address");
            tcc_free(address);
        }
        p=layout_take(p,':');
        layout->started=1;
        unsigned opening=layout->count;
        if(part!=LD_DROP) {
            LayoutOp *block=layout_append(layout,part);
            block->block=name;
            if(!strncmp(p,"ALIGN",5)) {
                p=script_space(p+5);
                block->align=layout_align(&p);
            }
        }
        p=layout_take(p,'{');
        while(*p!='}') {
            if(*p=='*') {
                p=layout_selectors(layout,part,script_space(p+1));
            } else {
                char *word=layout_token(&p);
                unsigned width=!strcmp(word,"BYTE")?1:!strcmp(word,"SHORT")?2:
                    !strcmp(word,"LONG")?4:!strcmp(word,"QUAD")?8:0;
                if(width) {
                    if(part>=LD_BSS) tcc_error("script literal requires file data");
                    LayoutOp *literal=layout_append(layout,part);
                    literal->width=width;
                    literal->expr=layout_argument(&p);
                    if(literal->expr->kind==LX_NUMBER)
                        layout_check_width(width,literal->expr->value);
                } else if(!strcmp(word,"KEEP")) {
                    /* No section GC is performed by the native linker. */
                    p=layout_take(layout_take(p,'('),'*');
                    p=layout_take(layout_selectors(layout,part,p),')');
                } else {
                    if(part==LD_DROP) tcc_error("unexpected /DISCARD/ statement");
                    p=layout_assignment(layout,part,word,p);
                }
                tcc_free(word);
            }
            if(*p==';') p=script_space(p+1);
        }
        if(part!=LD_DROP) {
            layout->ops[opening].end=layout->count;
            layout_append(layout,part); /* position after the last selected input */
        } else tcc_free(name);
        p=script_space(p+1);
        if(*p==';') p=script_space(p+1);
    }
    return script_space(p+1);
}

static int layout_part(Section *sec) {
    return sec->sh_type==SHT_NOBITS?LD_BSS:(sec->sh_flags&SHF_WRITE)?LD_DATA:LD_RX;
}

static LayoutStep *layout_plan(TCCState *s,NativeLayout *layout,unsigned *count) {
    unsigned n=s->nb_sections;
    if((unsigned long)n*layout->count>64UL*1024*1024)
        tcc_error("linker layout too complex");
    LayoutStep *plan=tcc_mallocz((n+layout->count)*sizeof(*plan));
    unsigned char *placed=tcc_mallocz(n);
    LayoutOp *block=NULL;
    *count=0;
    for(unsigned j=0;j<layout->count;j++) {
        LayoutOp *op=layout->ops+j;
        if(!op->pattern) {
            if(op->block) block=op;
            plan[(*count)++]=(LayoutStep){op->part,op,NULL};
            continue;
        }
        size_t len=strlen(op->pattern);
        int prefix=op->pattern[len-1]=='*';
        for(unsigned i=1;i<n;i++) {
            Section *sec=s->sections[i];
            if(placed[i] || !(sec->sh_flags&SHF_ALLOC)) continue;
            if(prefix ? strncmp(sec->name,op->pattern,len-1) : strcmp(sec->name,op->pattern)) continue;
            /* Non-allocated metadata never reaches K64APP01. Do not silently
               discard runtime data, executable code or constructor arrays. */
            if(op->part==LD_DROP || op->part!=layout_part(sec) || array_section_name(sec->sh_type))
                tcc_error("incompatible placement of section '%s'",sec->name);
            placed[i]=1;
            /* Markers at the start of a block see the alignment required
             * by all its input sections, including the K64 minimum. */
            unsigned align=sec->sh_addralign;
            if(align<16) align=16;
            if(align<s->section_align) align=s->section_align;
            if(block->align<align) block->align=align;
            plan[(*count)++]=(LayoutStep){op->part,NULL,sec};
        }
    }
    for(unsigned i=1;i<n;i++) {
        Section *sec=s->sections[i];
        if(!placed[i] && (sec->sh_flags&SHF_ALLOC) && !array_section_name(sec->sh_type))
            plan[(*count)++]=(LayoutStep){layout_part(sec),NULL,sec};
    }
    tcc_free(placed);
    return plan;
}

static unsigned long layout_eval(TCCState *,NativeLayout *,LayoutExpr *,LayoutOp *,unsigned);

static unsigned long layout_symbol_value(TCCState *s,NativeLayout *layout,LayoutOp *op,unsigned depth) {
    if(op->busy) tcc_error("cyclic linker expression");
    if(!op->ready) {
        op->busy=1;
        op->value=layout_eval(s,layout,op->expr,op,depth+1);
        op->busy=0;
        op->ready=1;
        ((ElfW(Sym)*)symtab_section->data)[op->symbol].st_value=op->value;
    }
    return op->value;
}

static unsigned long layout_eval(TCCState *s,NativeLayout *layout,LayoutExpr *e,LayoutOp *where,unsigned depth) {
    if(depth>128) tcc_error("linker expression too deep");
    switch(e->kind) {
    case LX_NUMBER: return e->value;
    case LX_DOT:
        if(!where->address) tcc_error("location counter not yet known");
        return where->address;
    case LX_NAME: {
        unsigned i=find_elf_sym(symtab_section,e->name);
        if(i && layout->symbols[i]) return layout_symbol_value(s,layout,layout->symbols[i],depth);
        ElfW(Sym) *sym=(ElfW(Sym)*)symtab_section->data+i;
        unsigned section=sym->st_shndx;
        if(!i || section==SHN_UNDEF) tcc_error("undefined linker symbol '%s'",e->name);
        if(section==SHN_ABS) return sym->st_value;
        if(section>=s->nb_sections || !(s->sections[section]->sh_flags&SHF_ALLOC) ||
           !s->sections[section]->sh_addr) tcc_error("unplaced linker symbol '%s'",e->name);
        return s->sections[section]->sh_addr+sym->st_value;
    }
    case LX_ADDR: case LX_SIZE: {
        LayoutOp *block=NULL;
        for(unsigned i=0;i<layout->count;i++) {
            LayoutOp *op=layout->ops+i;
            if(!op->block || strcmp(op->block,e->name)) continue;
            if(block) tcc_error("ambiguous output section '%s'",e->name);
            block=op;
        }
        if(!block || !block->address) tcc_error("unknown output section '%s'",e->name);
        if(e->kind==LX_ADDR) return block->address;
        unsigned long end=layout->ops[block->end].address;
        if(!end) tcc_error("incomplete output section '%s'",e->name);
        return end-block->address;
    }
    default: {
        unsigned long a=layout_eval(s,layout,e->left,where,depth+1);
        unsigned long b=e->right?layout_eval(s,layout,e->right,where,depth+1):0;
        return layout_calc(e->kind,a,b);
    }
    }
}

static void layout_begin(TCCState *s,NativeLayout *layout) {
    if(!layout) return;
    if(!layout->symbols)
        layout->symbols=tcc_mallocz(symtab_section->data_offset/sizeof(ElfW(Sym))*sizeof(LayoutOp*));
    /* A second placement pass must never see compact-ABI addresses. */
    for(unsigned i=1;i<s->nb_sections;i++)
        if(s->sections[i]->sh_flags&SHF_ALLOC) s->sections[i]->sh_addr=0;
    for(unsigned i=0;i<layout->count;i++) {
        LayoutOp *op=layout->ops+i;
        op->ready=0;
        op->address=0;
        if(op->symbol) layout->symbols[op->symbol]=op;
    }
}

static void layout_place(TCCState *s,NativeLayout *layout,LayoutOp *op,size_t base,size_t *pos) {
    if(op->align) *pos=(*pos+op->align-1)&-(size_t)op->align;
    op->address=base+*pos;
    if(op->width) {
        op->offset=*pos;
        *pos+=op->width;
    } else if(op->advance) {
        unsigned long next=layout_eval(s,layout,op->expr,op,0);
        if(next<op->address) tcc_error("location counter moves backwards");
        *pos=next-base;
    }
}

static void layout_finish(TCCState *s,NativeLayout *layout) {
    if(!layout) return;
    for(unsigned i=0;i<layout->count;i++) {
        LayoutOp *op=layout->ops+i;
        if(op->symbol) layout_symbol_value(s,layout,op,0);
        if(op->width) {
            op->value=layout_eval(s,layout,op->expr,op,0);
            layout_check_width(op->width,op->value);
        }
    }
}

static void layout_emit(NativeLayout *layout,unsigned char *image,size_t rx) {
    if(!layout) return;
    for(unsigned i=0;i<layout->count;i++) {
        LayoutOp *op=layout->ops+i;
        if(!op->width) continue;
        size_t at=(op->part?rx:0)+op->offset;
        for(unsigned j=0;j<op->width;j++) image[at+j]=op->value>>(j*8);
    }
}
