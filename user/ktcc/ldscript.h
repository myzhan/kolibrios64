/* Native layout portion of KolibriOS linker scripts. Keep section numbers
 * stable for ELF references. Build a placement order only after collecting
 * all input files, COMMON, imports and the GOT. The loader may still switch
 * to the segmented ABI, in which case every address is calculated again. */
static char *script_space(char *);
static unsigned long linker_number(const char *,unsigned);
static void linker_symbol(const char *,unsigned,unsigned long);

enum { LD_RX, LD_DATA, LD_BSS, LD_DROP, LD_MAX_OPS=4096 };
typedef struct {
    int part;
    unsigned align, symbol, block, width;
    unsigned long value, offset;
    char *pattern;
} LayoutOp;

typedef struct NativeLayout {
    unsigned count;
    LayoutOp *ops;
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

static unsigned long layout_number(char **cursor) {
    char *p=layout_take(*cursor,'(');
    char *arg=layout_token(&p);
    unsigned long n=linker_number(arg,10);
    tcc_free(arg);
    *cursor=layout_take(p,')');
    return n;
}

static unsigned layout_align(char **cursor) {
    unsigned long n=layout_number(cursor);
    if(!n || (n&(n-1)) || n>RX_LIMIT) tcc_error("invalid script alignment");
    return n;
}

static char *layout_assignment(NativeLayout *layout,int part,char *name,char *p) {
    p=layout_take(p,'=');
    char *value=layout_token(&p);
    if(!strcmp(name,".")) {
        if(!strcmp(value,"ALIGN")) {
            layout_append(layout,part)->align=layout_align(&p);
        } else if(layout->count || part!=LD_RX || linker_number(value,10))
            tcc_error("unsupported location counter assignment");
    } else if(!strcmp(value,".")) {
        /* Use an index, not a pointer into a growing ELF symbol table. */
        linker_symbol(name,SHN_ABS,0);
        layout_append(layout,part)->symbol=find_elf_sym(symtab_section,name);
    } else {
        linker_symbol(name,SHN_ABS,linker_number(value,10));
    }
    tcc_free(value);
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
    if(defs->layout) tcc_error("multiple SECTIONS blocks");
    if(*p!='{') tcc_error("unsupported linker script SECTIONS syntax");
    NativeLayout *layout=defs->layout=tcc_mallocz(sizeof(*layout));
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
            if(strcmp(name,".text") || layout->count || linker_number(address,10))
                tcc_error("unsupported output section address");
            tcc_free(address);
        }
        tcc_free(name);
        p=layout_take(p,':');
        if(part!=LD_DROP) {
            LayoutOp *block=layout_append(layout,part);
            block->block=1;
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
                    literal->value=layout_number(&p);
                    if(width<8 && literal->value>>(width*8)) tcc_error("script literal overflow");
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

static void layout_emit(NativeLayout *layout,unsigned char *image,size_t rx) {
    if(!layout) return;
    for(unsigned i=0;i<layout->count;i++) {
        LayoutOp *op=layout->ops+i;
        if(!op->width) continue;
        size_t at=(op->part?rx:0)+op->offset;
        for(unsigned j=0;j<op->width;j++) image[at+j]=op->value>>(j*8);
    }
}
