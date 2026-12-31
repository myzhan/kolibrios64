/* ELF64 ET_REL interchange for the freestanding KTCC driver. Use TinyCC's
 * symbol resolution and relocation machinery. The guest only has sequential
 * input and transactional output, so work on a bounded snapshot per file. */
enum { OBJECT_LIMIT=KT_OBJECT_LIMIT, OBJECT_SECTIONS=KT_OBJECT_LIMIT/sizeof(Elf64_Shdr) };

static const char *array_section_name(unsigned type) {
    switch(type) {
    case SHT_PREINIT_ARRAY: return ".preinit_array";
    case SHT_INIT_ARRAY: return ".init_array";
    case SHT_FINI_ARRAY: return ".fini_array";
    default: return NULL;
    }
}

static int object_payload(unsigned type) {
    return type==SHT_PROGBITS || array_section_name(type)!=NULL;
}

enum { PREINIT=0, INIT, FINI, ARRAY_KINDS, ARRAY_DEFAULT=65536 };
static const unsigned native_array_types[ARRAY_KINDS]={
    SHT_PREINIT_ARRAY,SHT_INIT_ARRAY,SHT_FINI_ARRAY
};

/* GNU SORT_BY_INIT_PRIORITY reads a decimal suffix. Numbered input
 * sections precede the unnumbered tail, including an explicit .65535.
 * Return -1 for an unrelated name and -2 for an invalid priority. */
static int array_kind(const char *name,unsigned *priority) {
    if(*name!='.') return -1;
    for(int j=0;j<ARRAY_KINDS;j++) {
        const char *base=array_section_name(native_array_types[j]);
        size_t n=strlen(base);
        if(strncmp(name,base,n)) continue;
        const char *p=name+n;
        if(!*p) { *priority=ARRAY_DEFAULT; return j; }
        if(*p!='.') return -1;
        if(!*++p) return -2;
        unsigned value=0;
        for(;*p;p++) {
            if(!isnum(*p)) return -2;
            value=value*10+(*p-'0');
            if(value>=ARRAY_DEFAULT) return -2;
        }
        *priority=value;
        return j;
    }
    return -1;
}

/* Direct C input uses PROGBITS. Clang assigns a distinct ELF array type.
 * Both must form a dense sequence of pointer-sized entries. */
static int callback_section(Section *sec,unsigned *priority) {
    int j=array_kind(sec->name,priority);
    if(j==-2 || (j>=0 && (!object_payload(sec->sh_type) ||
       !(sec->sh_flags&SHF_ALLOC) || (sec->sh_flags&~(SHF_ALLOC|SHF_WRITE)) ||
       (sec->data_offset&7) || sec->sh_addralign>8)))
        tcc_error("invalid callback array '%s'",sec->name);
    return j;
}

/* TinyCC's find_section reuses the first matching name across translation
 * units. Temporarily remove earlier callback contributions from that
 * lookup while compiling a source file. Keep their IDs and storage intact
 * for references, and restore the exact names before -r or final layout. */
static int compile_input_unit(TCCState *s,int kind,const char *text) {
    Section *saved=NULL;
    for(int i=1;i<s->nb_sections;i++) {
        Section *sec=s->sections[i];
        unsigned priority;
        if(array_kind(sec->name,&priority)<0) continue;
        sec->name[0]=0;
        sec->next=saved;
        saved=sec;
    }
    /* Forced headers belong to user translation units only. Internal
     * CRT and library compilations bypass this entry point. */
    s->k64_use_headers=kind!=TCC_FILETYPE_ASM;
    int result;
#ifdef K64_EMBEDDED
    if(text) result=core_compile_string(s,text);
    else
#endif
        result=kind==TCC_FILETYPE_C?tcc_compile(s):tcc_assemble(s,kind==TCC_FILETYPE_ASM_PP);
    while(saved) {
        Section *sec=saved;
        saved=sec->next;
        sec->next=NULL;
        sec->name[0]='.';
    }
    return result;
}

/* Merge tentative definitions from C and ET_REL the same way. A real
 * definition wins in either input order. Two COMMON declarations reserve
 * the larger size and stricter alignment, independently of each other. */
static void merge_common(unsigned index,unsigned align,unsigned size) {
    Elf64_Sym *old=(Elf64_Sym *)symtab_section->data+index;
    if(old->st_shndx==SHN_COMMON) {
        if(old->st_size>size) size=old->st_size;
        if(old->st_value>align) align=old->st_value;
    } else if(old->st_shndx!=SHN_UNDEF) {
        return;
    }
    old->st_shndx=SHN_COMMON;
    old->st_value=align;
    old->st_size=size;
    old->st_info=ELF64_ST_INFO(STB_GLOBAL,STT_OBJECT);
    if(bss_section->sh_addralign<align) bss_section->sh_addralign=align;
}

static void k64_put_common(Sym *sym,int align,int size) {
    if(align<=0 || (align&(align-1)) || align>RX_LIMIT || size<0 || size>OBJECT_LIMIT)
        tcc_error("invalid common symbol size or alignment");
    if(!sym->c) put_extern_sym(sym,NULL,0,0);
    merge_common(sym->c,align,size);
}

static int relocation_width(unsigned type) {
    switch(type) {
    case R_X86_64_64: case R_X86_64_PC64: case R_X86_64_SIZE64: return 8;
    case R_X86_64_SIZE32:
    case R_X86_64_32: case R_X86_64_32S:
    case R_X86_64_PC32: case R_X86_64_PLT32:
    case R_X86_64_GOTPCREL: return 4;
    default: tcc_error("unsupported x86-64 relocation %u",type);
    }
}

static unsigned char *object_image(TCCState *s,unsigned *length) {
    /* Sorting changes symbol indices. Generate the parallel word array
       only after sorting, and only if at least one symbol needs it. */
    sort_syms(s,symtab_section);
    LinkSymbol *syms=(LinkSymbol *)symtab_section->data;
    size_t nsyms=symtab_section->data_offset/sizeof(*syms);
    Section *extended=NULL;
    for(size_t i=1;i<nsyms;i++) {
        unsigned index=syms[i].st_shndx;
        if(index>=FILE_RESERVED && index<SHN_LORESERVE) {
            extended=new_section(s,".symtab_shndx",SHT_SYMTAB_SHNDX,0);
            extended->link=symtab_section;
            extended->sh_addralign=extended->sh_entsize=4;
            break;
        }
    }
    Section *names=new_section(s,".shstrtab",SHT_STRTAB,0);
    int count=s->nb_sections;
    put_elf_str(names,"");
    Elf64_Shdr *table=tcc_mallocz(count*sizeof(*table));
    size_t pos=sizeof(Elf64_Ehdr);
    for(int i=1;i<count;i++) {
        Section *sec=s->sections[i];
        unsigned priority;
        callback_section(sec,&priority);
        Elf64_Shdr *sh=table+i;
        sh->sh_name=put_elf_str(names,sec->name);
        sh->sh_type=sec->sh_type;
        sh->sh_flags=sec->sh_flags;
        sh->sh_link=sec->link?sec->link->sh_num:0;
        sh->sh_info=sec->sh_info;
        sh->sh_entsize=sec->sh_entsize;
        if(sec->sh_type==SHT_RELA) sh->sh_flags|=SHF_INFO_LINK;
        size_t align=sec->sh_addralign;
        if(sec->sh_type==SHT_SYMTAB||sec->sh_type==SHT_RELA) align=8;
        if(!align||align>RX_LIMIT||(align&(align-1))) tcc_error("bad section alignment");
        sh->sh_addralign=align;
        pos=(pos+align-1)&-align;
        sh->sh_offset=pos;
        sh->sh_size=sec->data_offset;
        if(sec==symtab_section) {
            sh->sh_entsize=sizeof(FileSymbol);
            sh->sh_size=nsyms*sizeof(FileSymbol);
        } else if(sec==extended) sh->sh_size=4*nsyms;
        if(sec->sh_type!=SHT_NOBITS) pos+=sh->sh_size;
        if(pos>OBJECT_LIMIT||sec->data_offset>OBJECT_LIMIT) tcc_error("object too large");
    }
    pos=(pos+7)&~7UL;
    size_t size=pos+count*sizeof(*table);
    if(size>OBJECT_LIMIT) tcc_error("object too large");
    unsigned char *buf=tcc_mallocz(size);
    Elf64_Ehdr *eh=(Elf64_Ehdr *)buf;
    memcpy(eh->e_ident,"\177ELF\2\1\1",7);
    eh->e_type=ET_REL;
    eh->e_machine=EM_X86_64;
    eh->e_version=EV_CURRENT;
    eh->e_ehsize=sizeof(*eh);
    eh->e_shoff=pos;
    eh->e_shentsize=sizeof(*table);
    if(count>=FILE_RESERVED) table[0].sh_size=count;
    else eh->e_shnum=count;
    if(names->sh_num>=FILE_RESERVED) {
        eh->e_shstrndx=SHN_XINDEX;
        table[0].sh_link=names->sh_num;
    } else eh->e_shstrndx=names->sh_num;
    memcpy(buf+pos,table,count*sizeof(*table));
    FileSymbol *out=(FileSymbol *)(buf+table[symtab_section->sh_num].sh_offset);
    for(size_t i=0;i<nsyms;i++) {
        unsigned index=syms[i].st_shndx;
        out[i].st_name=syms[i].st_name;
        out[i].st_info=syms[i].st_info;
        out[i].st_other=syms[i].st_other;
        out[i].st_value=syms[i].st_value;
        out[i].st_size=syms[i].st_size;
        if(index==SHN_ABS) index=FILE_ABS;
        else if(index==SHN_COMMON) index=FILE_COMMON;
        else if(index>=FILE_RESERVED) {
            if(!extended || index>=count) tcc_error("bad symbol section index");
            write32le(buf+table[extended->sh_num].sh_offset+4*i,index);
            index=SHN_XINDEX;
        }
        out[i].st_shndx=index;
    }
    for(int i=1;i<count;i++) {
        if(s->sections[i]==symtab_section || s->sections[i]==extended) continue;
        Elf64_Shdr *sh=table+i;
        if(sh->sh_type!=SHT_NOBITS && sh->sh_size)
            memcpy(buf+sh->sh_offset,s->sections[i]->data,sh->sh_size);
    }
    /* KTCC 0.9.26 leaves some addends in the instruction. ELF64 RELA
       consumers expect the entire addend in the relocation record. */
    for(int i=1;i<count;i++) {
        Elf64_Shdr *sh=table+i;
        if(sh->sh_type!=SHT_RELA) continue;
        Elf64_Shdr *target=table+sh->sh_info;
        Elf64_Rela *r=(Elf64_Rela *)(buf+sh->sh_offset);
        for(size_t j=0;j<sh->sh_size/sizeof(*r);j++,r++) {
            int width=relocation_width(ELF64_R_TYPE(r->r_info));
            if(!object_payload(target->sh_type) || target->sh_size<width ||
               r->r_offset>target->sh_size-width) tcc_error("bad relocation offset");
            unsigned char *p=buf+target->sh_offset+r->r_offset;
            r->r_addend+=width==8 ? (long)read64le(p) : (int)read32le(p);
            memset(p,0,width);
        }
    }
    tcc_free(table);
    *length=size;
    return buf;
}

/* Index ordinary sections by name and COMDAT groups by signature.
 * Group members with equal names must keep separate storage. Pointers to
 * signatures in the output string table are valid until symbol merging. */
typedef struct {
    const char *name;
    Section *section;
} SectionKey;

static SectionKey *section_key(SectionKey *keys,unsigned mask,const char *name,int group) {
    /* Mix the entire name into the low bits. The ELF symbol hash leaves
     * long runs of numbered section names in the same few buckets. */
    unsigned h=2166136261u;
    for(const unsigned char *p=(const unsigned char *)name;*p;p++) h=(h^*p)*16777619u;
    unsigned slot=h&mask;
    for(;;slot=(slot+1)&mask) {
        SectionKey *k=keys+slot;
        if(!k->name) { k->name=name; return k; }
        if((k->section->sh_type==SHT_GROUP)==group && !strcmp(k->name,name)) return k;
    }
}

static SectionKey *section_keys(TCCState *s,unsigned count,unsigned *mask) {
    unsigned slots=16;
    while(slots<2*(s->nb_sections+count)) slots*=2;
    *mask=slots-1;
    SectionKey *keys=tcc_mallocz(slots*sizeof(*keys));
    Elf64_Sym *symbols=(Elf64_Sym *)symtab_section->data;
    for(int j=1;j<s->nb_sections;j++) {
        Section *sec=s->sections[j];
        if(sec->sh_flags&SHF_GROUP) continue;
        int group=sec->sh_type==SHT_GROUP;
        const char *name=sec->name;
        if(group) {
            if(!sec->sh_info || read32le(sec->data)!=GRP_COMDAT) continue;
            name=(char *)symtab_section->link->data+symbols[sec->sh_info].st_name;
        }
        SectionKey *k=section_key(keys,*mask,name,group);
        if(!k->section) k->section=sec;
    }
    return keys;
}

/* Clang emits FDEs for ordinary and grouped functions together. An FDE
 * for discarded code has a reference to a local section symbol. Remove
 * the entire record and adjust surviving CIE distances and relocations.
 * Copy the payload before writing, even if ELF file ranges overlap. */
static int trim_frames(unsigned char *data,size_t *length,Elf64_Rela *rel,size_t *nr,
                       const unsigned *sections,unsigned char *discarded,unsigned count) {
    size_t src=0,dst=0,ri=0,wi=0,cie=0,new_cie=0;
    int have_cie=0;
    while(src<*length) {
        if(*length-src<4) return 0;
        unsigned len=read32le(data+src);
        if(!len && src+4==*length) {
            write32le(data+dst,0);
            dst+=4;
            break;
        }
        if(len<4 || len>*length-src-4) return 0;
        unsigned id=read32le(data+src+4);
        size_t end=src+4+len,first=ri;
        int drop=0;
        while(ri<*nr && rel[ri].r_offset<end) {
            if(rel[ri].r_offset<src+8) return 0;
            unsigned index=sections[ELF64_R_SYM(rel[ri].r_info)];
            if(index<count && discarded[index]==2) {
                if(!id || rel[ri].r_offset!=src+8) return 0;
                drop=1;
            }
            ri++;
        }
        if(!id) {
            cie=src;
            new_cie=dst;
            have_cie=1;
        }
        if(!drop) {
            if(src!=dst) {
                memmove(data+dst,data+src,end-src);
                if(id) {
                    if(!have_cie || id!=src+4-cie) return 0;
                    write32le(data+dst+4,dst+4-new_cie);
                }
            }
            for(;first<ri;first++) {
                rel[wi]=rel[first];
                rel[wi++].r_offset-=src-dst;
            }
            dst+=end-src;
        }
        src=end;
    }
    if(ri!=*nr) return 0;
    *length=dst;
    *nr=wi;
    return 1;
}

static void merge_object(TCCState *s,const char *path,unsigned char *buf,size_t size) {
    if(size<sizeof(Elf64_Ehdr)) goto invalid;
    Elf64_Ehdr *eh=(Elf64_Ehdr *)buf;
    unsigned count=eh->e_shnum,names_index=eh->e_shstrndx;
    if(memcmp(eh->e_ident,"\177ELF\2\1\1",7)||eh->e_type!=ET_REL||
       eh->e_machine!=EM_X86_64||eh->e_version!=EV_CURRENT||
       eh->e_ehsize!=sizeof(*eh)||eh->e_shentsize!=sizeof(Elf64_Shdr)||
       count>=FILE_RESERVED || (eh->e_shoff&7) || eh->e_shoff>size ||
       sizeof(Elf64_Shdr)>size-eh->e_shoff) goto invalid;
    /* Check the complete 64-bit count before narrowing or allocating. */
    Elf64_Shdr *zero=(Elf64_Shdr *)(buf+eh->e_shoff);
    if(!count) {
        if(zero->sh_size<FILE_RESERVED || zero->sh_size>OBJECT_SECTIONS) goto invalid;
        count=zero->sh_size;
    } else if(zero->sh_size) goto invalid;
    if(names_index==SHN_XINDEX) {
        if(zero->sh_link<FILE_RESERVED) goto invalid;
        names_index=zero->sh_link;
    } else if(names_index>=FILE_RESERVED || zero->sh_link) goto invalid;
    if(count<2 || names_index>=count || count*sizeof(Elf64_Shdr)>size-eh->e_shoff)
        goto invalid;
    Elf64_Shdr *table=tcc_malloc(count*sizeof(*table));
    memcpy(table,buf+eh->e_shoff,count*sizeof(*table));
    unsigned *owner=tcc_mallocz(count*sizeof(*owner));
    unsigned frame_index=0;
    unsigned char *frame_data=NULL;
    Elf64_Rela *frame_relocs=NULL;
    Elf64_Shdr *names=table+names_index,*symbols=NULL,*extended=NULL;
    if(table->sh_type!=SHT_NULL||names->sh_type!=SHT_STRTAB) goto invalid;
    unsigned char *discarded=tcc_mallocz(count);
    if(!names->sh_size || names->sh_offset>size || names->sh_size>size-names->sh_offset ||
       buf[names->sh_offset+names->sh_size-1]) goto invalid;
    for(unsigned i=1;i<count;i++) {
        Elf64_Shdr *sh=table+i;
        if(sh->sh_size>OBJECT_LIMIT || sh->sh_offset>size ||
           (sh->sh_type!=SHT_NOBITS && sh->sh_size>size-sh->sh_offset)) goto invalid;
        if(sh->sh_name>=names->sh_size) goto invalid;
        const char *name=(char *)buf+names->sh_offset+sh->sh_name;
        /* Clang and GCC emit non-runtime metadata even without -g.
         * Discard only non-allocated metadata. Never drop an allocated
         * section or quietly grant an object an executable stack. */
        if(!(sh->sh_flags&(SHF_ALLOC|SHF_EXECINSTR|SHF_WRITE)) &&
           ((sh->sh_type==SHT_PROGBITS && (!strcmp(name,".comment") ||
             !strcmp(name,".note.GNU-stack") || !strcmp(name,".gnu_debuglink") ||
             !strncmp(name,".debug_",7))) ||
            (sh->sh_type==0x6fff4c03 && !strcmp(name,".llvm_addrsig")))) {
            discarded[i]=1;
            continue;
        }
        /* Keep the frame records and their PC-relative fixups as data. */
        if(sh->sh_type==0x70000001 && !strcmp(name,".eh_frame"))
            sh->sh_type=SHT_PROGBITS;
        unsigned priority;
        int kind=array_kind(name,&priority);
        if(kind==-2 || (array_section_name(sh->sh_type) &&
           (kind<0 || native_array_types[kind]!=sh->sh_type))) goto invalid;
        if(kind>=0) {
            if(!object_payload(sh->sh_type) ||
               (sh->sh_flags!=(SHF_ALLOC|SHF_WRITE) &&
                !(sh->sh_type==SHT_PROGBITS && sh->sh_flags==SHF_ALLOC)) ||
               sh->sh_info || sh->sh_link || (sh->sh_size&7) ||
               (sh->sh_entsize && sh->sh_entsize!=8) || sh->sh_addralign>8 ||
               (sh->sh_addralign&(sh->sh_addralign-1))) goto invalid;
            sh->sh_addralign=8;
        } else if(sh->sh_type==SHT_STRTAB) {
            if(!sh->sh_size||buf[sh->sh_offset+sh->sh_size-1]) goto invalid;
        } else if(sh->sh_type==SHT_SYMTAB_SHNDX) {
            if(extended || sh->sh_flags || sh->sh_info || sh->sh_entsize!=4 ||
               (sh->sh_offset&3)) goto invalid;
            extended=sh;
        } else if(sh->sh_type==SHT_SYMTAB) {
            if(symbols||sh->sh_link>=count||table[sh->sh_link].sh_type!=SHT_STRTAB||
               !sh->sh_size||sh->sh_entsize!=sizeof(FileSymbol)||
               sh->sh_size%sizeof(FileSymbol)||(sh->sh_offset&7)) goto invalid;
            symbols=sh;
        } else if(sh->sh_type!=SHT_PROGBITS && sh->sh_type!=SHT_NOBITS &&
                  sh->sh_type!=SHT_RELA && sh->sh_type!=SHT_GROUP) goto invalid;
    }
    if(!symbols) goto invalid;
    SectionMergeInfo *map=tcc_mallocz(count*sizeof(*map));
    Elf64_Shdr *strings=table+symbols->sh_link;
    FileSymbol *sym=(FileSymbol *)(buf+symbols->sh_offset);
    unsigned nsyms=symbols->sh_size/sizeof(*sym);
    if(extended && (extended->sh_link!=symbols-table || extended->sh_size!=4UL*nsyms))
        goto invalid;
    /* Distinguish actual section 0xfff1 from an absolute symbol before
       processing frame records, discarded groups or relocation targets. */
    unsigned *sections=tcc_malloc(nsyms*sizeof(*sections));
    for(unsigned i=0;i<nsyms;i++) {
        unsigned index=sym[i].st_shndx;
        unsigned extra=extended?read32le(buf+extended->sh_offset+4UL*i):0;
        if(index==SHN_XINDEX) {
            if(extra<FILE_RESERVED || extra>=count) goto invalid;
            index=extra;
        } else {
            if(extra) goto invalid;
            if(index==FILE_ABS) index=SHN_ABS;
            else if(index==FILE_COMMON) index=SHN_COMMON;
            else if(index>=FILE_RESERVED || index>=count) goto invalid;
        }
        if(!i && index) goto invalid;
        sections[i]=index;
    }
    char *str=(char *)buf+strings->sh_offset;
    unsigned char *used=tcc_mallocz(nsyms);
    unsigned mask;
    SectionKey *keys=section_keys(s,count,&mask);
    int duplicates=0;
    for(unsigned i=1;i<count;i++) {
        Elf64_Shdr *g=table+i;
        if(g->sh_type!=SHT_GROUP) continue;
        if(g->sh_flags || g->sh_link!=symbols-table || !g->sh_info || g->sh_info>=nsyms ||
           g->sh_entsize!=4 || g->sh_size<8 || (g->sh_size&3) || g->sh_size>count*4 ||
           sym[g->sh_info].st_name>=strings->sh_size) goto invalid;
        const char *signature=str+sym[g->sh_info].st_name;
        unsigned flags=read32le(buf+g->sh_offset);
        if(flags&~GRP_COMDAT || (flags && !*signature)) goto invalid;
        SectionKey *key=flags?section_key(keys,mask,signature,1):NULL;
        int duplicate=key && key->section;
        for(unsigned j=4;j<g->sh_size;j+=4) {
            unsigned k=read32le(buf+g->sh_offset+j);
            if(k<=i || k>=count || !(table[k].sh_flags&SHF_GROUP) || owner[k] ||
               (table[k].sh_type!=SHT_PROGBITS && table[k].sh_type!=SHT_NOBITS &&
                table[k].sh_type!=SHT_RELA)) goto invalid;
            owner[k]=i;
            if(duplicate) discarded[k]=2;
        }
        if(duplicate) {
            discarded[i]=2;
            duplicates=1;
            continue;
        }
        Section *out=new_section(s,".group",SHT_GROUP,0);
        if(key) key->section=out;
        out->link=symtab_section;
        out->sh_addralign=out->sh_entsize=4;
        write32le(section_ptr_add(out,4),flags);
        map[i].s=out;
        used[g->sh_info]|=1;
    }
    /* Record references before discarding duplicate members. Keep live
     * externs but do not pull in imports used only by a rejected copy. */
    for(unsigned i=1;i<count;i++) {
        Elf64_Shdr *sh=table+i;
        if(!!(sh->sh_flags&SHF_GROUP)!=!!owner[i]) goto invalid;
        if(sh->sh_type!=SHT_RELA) continue;
        unsigned target=sh->sh_info;
        if(sh->sh_link!=symbols-table || !target || target>=count ||
           sh->sh_entsize!=sizeof(Elf64_Rela) || sh->sh_size%sizeof(Elf64_Rela) ||
           (sh->sh_offset&7) || owner[i]!=owner[target] ||
           (!object_payload(table[target].sh_type) && !discarded[target])) goto invalid;
        if(discarded[target]==1) continue;
        Elf64_Rela *r=(Elf64_Rela *)(buf+sh->sh_offset);
        size_t nr=sh->sh_size/sizeof(*r);
        for(size_t j=0;j<nr;j++) {
            unsigned k=ELF64_R_SYM(r[j].r_info);
            if(k>=nsyms) goto invalid;
            used[k]|=discarded[target]?2:1;
        }
        if(duplicates && !discarded[target] && nr &&
           !strcmp((char *)buf+names->sh_offset+table[target].sh_name,".eh_frame")) {
            if(frame_data) goto invalid;
            frame_data=tcc_malloc(table[target].sh_size+1);
            frame_relocs=tcc_malloc(sh->sh_size);
            memcpy(frame_data,buf+table[target].sh_offset,table[target].sh_size);
            memcpy(frame_relocs,r,sh->sh_size);
            size_t len=table[target].sh_size;
            if(!trim_frames(frame_data,&len,frame_relocs,&nr,sections,discarded,count)) goto invalid;
            frame_index=i;
            table[target].sh_size=len;
            sh->sh_size=nr*sizeof(*r);
        }
    }
    for(unsigned i=1;i<count;i++) {
        Elf64_Shdr *sh=table+i;
        if(discarded[i] || (!object_payload(sh->sh_type) && sh->sh_type!=SHT_NOBITS)) continue;
        /* ELF permits concatenating mergeable constants without folding. */
        if(sh->sh_type==SHT_PROGBITS && (sh->sh_flags&SHF_MERGE)) {
            if(!sh->sh_entsize || sh->sh_size%sh->sh_entsize) goto invalid;
            sh->sh_flags&=~(SHF_MERGE|SHF_STRINGS);
            sh->sh_entsize=0;
        }
        char *name=(char *)buf+names->sh_offset+sh->sh_name;
        size_t align=sh->sh_addralign?sh->sh_addralign:1;
        /* Preserve LLVM coverage maps for -r. Their non-allocated
         * sections have no runtime address. SHF_GNU_RETAIN requests
         * retention during section GC, which this linker never runs. */
        int coverage=sh->sh_type==SHT_PROGBITS &&
            !(sh->sh_flags&(SHF_ALLOC|SHF_WRITE|SHF_EXECINSTR)) &&
            (!strcmp(name,"__llvm_covfun") || !strcmp(name,"__llvm_covmap"));
        if(!*name||strlen(name)>240||align>RX_LIMIT||(align&(align-1))||
           (!(sh->sh_flags&SHF_ALLOC) && !coverage) ||
           (sh->sh_flags&~(SHF_ALLOC|SHF_WRITE|SHF_EXECINSTR|SHF_GROUP|0x200000UL))||
           (sh->sh_type==SHT_NOBITS && !(sh->sh_flags&SHF_WRITE))) goto invalid;
        /* Keep distinct contributions through -r. A.9, B.009 and C.9
           must not turn into A.9, C.9, B.009 before the stable sort. */
        unsigned priority;
        int array=array_kind(name,&priority);
        SectionKey *key=owner[i] || array>=0?NULL:section_key(keys,mask,name,0);
        Section *sec=key?key->section:NULL;
        if(!sec) {
            sec=new_section(s,name,sh->sh_type,sh->sh_flags);
            if(array_section_name(sh->sh_type)) sec->sh_entsize=8;
            if(key) key->section=sec;
        }
        if(sec->sh_type!=sh->sh_type||sec->sh_flags!=sh->sh_flags) goto invalid;
        if(align>sec->sh_addralign) sec->sh_addralign=align;
        size_t base=(sec->data_offset+align-1)&-align;
        if(base>OBJECT_LIMIT || sh->sh_size>OBJECT_LIMIT-base) tcc_error("object section too large");
        map[i].s=sec;
        map[i].offset=base;
        sec->data_offset=base;
        if(sh->sh_type==SHT_NOBITS) sec->data_offset+=sh->sh_size;
        else if(sh->sh_size)
            memcpy(section_ptr_add(sec,sh->sh_size),
                   frame_index && table[frame_index].sh_info==i?frame_data:buf+sh->sh_offset,
                   sh->sh_size);
    }
    tcc_free(keys);
    int *indices=tcc_mallocz(nsyms*sizeof(int));
    for(unsigned i=1;i<nsyms;i++) {
        unsigned index=sections[i];
        size_t value=sym[i].st_value;
        if(sym[i].st_name>=strings->sh_size) goto invalid;
        char *name=(char *)buf+strings->sh_offset+sym[i].st_name;
        if(index==SHN_UNDEF && used[i]==2) {
            indices[i]=-1;
            continue;
        }
        if(index<count && discarded[index]==2) {
            indices[i]=-1;
            if(ELF64_ST_BIND(sym[i].st_info)!=STB_LOCAL && (used[i]&1)) {
                if(!*name) goto invalid;
                indices[i]=find_elf_sym(symtab_section,name);
                if(!indices[i])
                    indices[i]=add_elf_sym(symtab_section,0,0,sym[i].st_info,
                                           sym[i].st_other,SHN_UNDEF,name);
            }
            continue;
        }
        if(index==SHN_COMMON) {
            if(!*name || ELF64_ST_BIND(sym[i].st_info)!=STB_GLOBAL ||
               ELF64_ST_TYPE(sym[i].st_info)!=STT_OBJECT ||
               !value || value>RX_LIMIT || (value&(value-1)) ||
               sym[i].st_size>OBJECT_LIMIT) goto invalid;
            indices[i]=add_elf_sym(symtab_section,0,0,sym[i].st_info,
                                   sym[i].st_other,SHN_UNDEF,name);
            merge_common(indices[i],value,sym[i].st_size);
            continue;
        }
        if(index!=SHN_UNDEF && index!=SHN_ABS) {
            if(index<count && discarded[index] && ELF64_ST_BIND(sym[i].st_info)==STB_LOCAL) {
                indices[i]=-1;
                continue;
            }
            if(index>=count||!map[index].s||value>table[index].sh_size||
               sym[i].st_size>table[index].sh_size-value) goto invalid;
            value+=map[index].offset;
            index=map[index].s->sh_num;
        }
        indices[i]=add_elf_sym(symtab_section,value,sym[i].st_size,
                               sym[i].st_info,sym[i].st_other,index,name);
    }
    for(unsigned i=1;i<count;i++) {
        Elf64_Shdr *sh=table+i;
        if(sh->sh_type!=SHT_RELA) continue;
        unsigned target=sh->sh_info;
        if(discarded[target]) continue;
        if(!map[target].s || !object_payload(table[target].sh_type)) goto invalid;
        Elf64_Rela *r=i==frame_index?frame_relocs:(Elf64_Rela *)(buf+sh->sh_offset);
        for(size_t j=0;j<sh->sh_size/sizeof(*r);j++,r++) {
            unsigned type=ELF64_R_TYPE(r->r_info),index=ELF64_R_SYM(r->r_info);
            /* Relaxation is optional. Use the original GOT instruction. */
            if(type==R_X86_64_GOTPCRELX || type==R_X86_64_REX_GOTPCRELX)
                type=R_X86_64_GOTPCREL;
            unsigned width=relocation_width(type);
            if(index>=nsyms||indices[index]<0||table[target].sh_size<width||
               r->r_offset>table[target].sh_size-width) goto invalid;
            /* A non-allocated coverage record is not a usable runtime
               address, even when it defines a weak symbol. */
            if((map[target].s->sh_flags&SHF_ALLOC) && sections[index]<count &&
               map[sections[index]].s && !(map[sections[index]].s->sh_flags&SHF_ALLOC))
                goto invalid;
            size_t offset=map[target].offset+r->r_offset;
            /* TinyCC's GOTPCREL calculation already includes -4. */
            unsigned char *p=map[target].s->data+offset;
            if(width==8) write64le(p,0);
            else write32le(p,type==R_X86_64_GOTPCREL?r->r_addend+4:0);
            /* A later -r serializes the materialized offset back into
               RELA. Preserve only the implicit -4 in the relocation. */
            put_elf_reloca(symtab_section,map[target].s,offset,type,indices[index],
                           type==R_X86_64_GOTPCREL?-4:r->r_addend);
        }
    }
    for(unsigned i=1;i<count;i++) {
        if(table[i].sh_type!=SHT_GROUP || discarded[i]) continue;
        Section *g=map[i].s;
        int signature=indices[table[i].sh_info];
        if(signature<=0) goto invalid;
        g->sh_info=signature;
        /* Each member was checked for a unique owner above. Follow the
         * group's list directly instead of rescanning all sections. */
        for(unsigned at=4;at<table[i].sh_size;at+=4) {
            unsigned j=read32le(buf+table[i].sh_offset+at);
            if(discarded[j]) continue;
            Section *member=map[j].s;
            if(table[j].sh_type==SHT_RELA) {
                Section *target=map[table[j].sh_info].s;
                if(!target || !table[j].sh_size) continue;
                member=target->reloc;
                if(!member || (member->sh_flags&SHF_GROUP)) goto invalid;
                member->sh_flags|=SHF_GROUP;
            }
            if(!member) goto invalid;
            write32le(section_ptr_add(g,4),member->sh_num);
        }
        if(g->data_offset==4) goto invalid;
    }
    tcc_free(sections);
    tcc_free(owner);
    tcc_free(discarded);
    tcc_free(frame_data);
    tcc_free(frame_relocs);
    tcc_free(used);
    tcc_free(table);
    tcc_free(indices);
    tcc_free(map);
    return;
invalid:
    tcc_error("invalid ELF64 object '%s'",path);
}

/* GNU symbol indices store big-endian member offsets. BSD ranlib records
 * pair a string offset with a member offset in target byte order. Record
 * widths describe the directory, independently of the input object ABI. */
typedef struct {
    unsigned char *data;
    size_t length,next,origin,name_size;
    const char *reference;
    int width,bsd,names;
} ArchiveMember;

static int ar_decimal(unsigned char *p,int len,size_t *result) {
    size_t n=0;
    if(*p<'0' || *p>'9') return 0;
    while(len && *p>='0' && *p<='9') {
        n=n*10+*p++-'0';
        if(n>OBJECT_LIMIT) return 0;
        len--;
    }
    while(len--) if(*p++!=' ') return 0;
    *result=n;
    return 1;
}

static int ar_member(unsigned char *p,size_t available,ArchiveMember *m) {
    size_t n,len=16;
    if(available<60 || memcmp(p+58,"`\n",2) || !ar_decimal(p+48,10,&n) ||
       n+(n&1)>available-60) return 0;
    m->next=60+n+(n&1);
    m->data=p+60;
    m->length=n;
    m->bsd=m->width=m->names=0;
    while(len && p[len-1]==' ') len--;
    if(!len) return 0;
    if(len==1 && *p=='/') m->width=4;
    else if(len==7 && !memcmp(p,"/SYM64/",7)) m->width=8;
    else if(len==2 && !memcmp(p,"//",2)) m->names=1;
    else {
        if(!memcmp(p,"#1/",3)) {
            if(!ar_decimal(p+3,13,&len) || !len || len>n) return 0;
            p=m->data;
            m->data+=len;
            m->length-=len;
            while(len && !p[len-1]) len--;
            for(size_t i=0;i<len;i++) if(!p[i]) return 0;
        } else if(p[len-1]=='/') len--;
        if(!len) return 0;
        if((len==9 && !memcmp(p,"__.SYMDEF",9)) ||
           (len==16 && !memcmp(p,"__.SYMDEF SORTED",16))) m->width=4;
        if((len==12 && !memcmp(p,"__.SYMDEF_64",12)) ||
           (len==19 && !memcmp(p,"__.SYMDEF_64 SORTED",19))) m->width=8;
        m->bsd=m->width!=0;
    }
    return 1;
}

static size_t ar_word(unsigned char *p,int width,int little) {
    if(little) return width==4?read32le(p):read64le(p);
    size_t n=0;
    for(int i=0;i<width;i++) n=(n<<8)|p[i];
    return n;
}

/* The BSD magic has no byte-order tag. Even the first length can be
 * plausible in both orders (e.g. 256 and 65536). Validate one complete
 * interpretation before resolving any names, including unused records.
 * Prefer native order if both interpretations describe a valid table. */
static int ar_bsd_index(ArchiveMember *dir,int little,unsigned char *state,size_t size) {
    size_t w=dir->width;
    if(dir->length<2*w) return 0;
    size_t bytes=ar_word(dir->data,w,little);
    if(bytes>dir->length-2*w || bytes%(2*w)) return 0;
    unsigned char *records=dir->data+w,*strings=records+bytes+w;
    size_t length=ar_word(records+bytes,w,little);
    if(length>dir->length-2*w-bytes) return 0;
    for(size_t i=0;i<bytes;i+=2*w) {
        size_t off=ar_word(records+i,w,little),pos=ar_word(records+i+w,w,little);
        if(pos>=size || (pos&1) || !state[pos/2] ||
           off>=length || (off && strings[off-1]) || !strings[off]) return 0;
        while(off<length && strings[off]) off++;
        if(off==length) return 0;
    }
    return 1;
}

static void merge_member(TCCState *s,const char *path,ArchiveMember *m) {
    /* Neither ar header alignment nor a BSD filename guarantees that
     * the embedded ELF header starts on a natural alignment boundary. */
    if(!m->length) tcc_error("empty object in '%s'",path);
    unsigned char *copy=tcc_malloc(m->length);
    memcpy(copy,m->data,m->length);
    merge_object(s,path,copy,m->length);
    tcc_free(copy);
}

/* A GNU thin archive stores regular member headers with no inline
 * payload. Directory entries still point at the 60-byte headers.
 * /name:offset selects a member inside a regular external archive. */
static int thin_header(unsigned char *p,size_t available,ArchiveMember *names,
                       ArchiveMember *m) {
    if(available<60 || memcmp(p+58,"`\n",2) || !ar_decimal(p+48,10,&m->length) ||
       *p!='/' || p[1]<'0' || p[1]>'9') return 0;
    int sep=1;
    while(sep<16 && p[sep]>='0' && p[sep]<='9') sep++;
    size_t offset;
    m->origin=0;
    if(sep<16 && p[sep]==':') {
        if(!ar_decimal(p+1,sep-1,&offset) ||
           !ar_decimal(p+sep+1,15-sep,&m->origin) || m->origin<8 || (m->origin&1)) return 0;
    } else if(!ar_decimal(p+1,15,&offset)) return 0;
    if(offset>=names->length || (offset && names->data[offset-1]!='\n')) return 0;
    unsigned char *name=names->data+offset;
    size_t len=0;
    while(len<names->length-offset && name[len]!='\n') {
        if(name[len]<32 || len>=4096) return 0;
        len++;
    }
    if(len==names->length-offset || len<2 || name[len-1]!='/' || name[len-2]=='/') return 0;
    m->reference=(char *)name;
    m->name_size=len-1;
    m->width=m->names=m->bsd=0;
    m->next=60;
    return 1;
}

static char *thin_path(const char *path,ArchiveMember *m) {
    const char *base=strrchr(path,'/');
    size_t prefix=base?base-path+1:0;
    if(m->reference[0]=='/' || (m->name_size>1 && m->reference[1]==':')) prefix=0;
    if(prefix+m->name_size>=4096) tcc_error("archive member path too long");
    char *name=tcc_malloc(prefix+m->name_size+1);
    memcpy(name,path,prefix);
    memcpy(name+prefix,m->reference,m->name_size);
    name[prefix+m->name_size]=0;
    return name;
}

static void add_input(TCCState *s,const char *path);
static unsigned char *object_snapshot(const char *path,size_t *length);

static void merge_thin(TCCState *s,const char *path,ArchiveMember *m) {
    char *name=thin_path(path,m);
    size_t length;
    unsigned char *data=object_snapshot(name,&length);
    if(!m->origin) {
        /* Thin members can be recompiled between ar and ld. The snapshot,
         * rather than the size at archive creation, is authoritative. */
        merge_object(s,name,data,length);
    } else {
        if(length<8 || memcmp(data,"!<arch>\n",8)) goto bad;
        ArchiveMember child;
        size_t pos=8;
        while(pos<length && pos<m->origin) {
            if(!ar_member(data+pos,length-pos,&child)) goto bad;
            pos+=child.next;
        }
        if(pos!=m->origin || !ar_member(data+pos,length-pos,&child) ||
           child.names || child.width) goto bad;
        merge_member(s,name,&child);
    }
    tcc_free(data);
    tcc_free(name);
    return;
bad:
    tcc_error("invalid nested archive offset in '%s'",path);
}

/* Keep the validated member map and immutable snapshot across GROUP
 * passes. An archive member changes from pending to used only once. */
typedef struct ArchiveScan {
    struct ArchiveScan *next;
    const char *path;
    unsigned char *buf,*state;
    size_t size;
    ArchiveMember dir,names;
    int thin;
} ArchiveScan;

typedef struct {
    ArchiveScan *first,*last;
} ArchiveGroup;

static int rescan_archive(TCCState *s,ArchiveScan *a) {
    const char *path=a->path;
    unsigned char *buf=a->buf,*state=a->state;
    size_t size=a->size;
    ArchiveMember dir=a->dir,names=a->names,m;
    int thin=a->thin,added=0;
    if(dir.width) {
        size_t w=dir.width;
        if(dir.length<w) goto invalid;
        unsigned char *records=dir.data+w,*end=dir.data+dir.length;
        int little=dir.bsd && ar_bsd_index(&dir,1,state,size);
        if(dir.bsd && !little && !ar_bsd_index(&dir,0,state,size)) goto invalid;
        size_t count=ar_word(dir.data,w,little);
        unsigned char *strings;
        if(dir.bsd) {
            size_t length=ar_word(records+count,w,little);
            strings=records+count+w;
            end=strings+length;
            count/=2*w;
        } else {
            if(count>(dir.length-w)/w) goto invalid;
            strings=records+count*w;
        }
        /* Rescan for dependencies introduced by later members. Validate
         * even unused entries and never follow an offset into a payload. */
        int changed;
        do {
            changed=0;
            unsigned char *name=strings,*row=records;
            for(size_t i=0;i<count;i++) {
                if(dir.bsd) {
                    size_t off=ar_word(row,w,little);
                    row+=w;
                    name=strings+off;
                }
                size_t pos=ar_word(row,w,little);
                row+=w;
                if(pos>=size || (pos&1) || !state[pos/2]) goto invalid;
                unsigned char *start=name;
                while(name<end && *name) name++;
                if(name==end || name==start) goto invalid;
                name++;
                if(state[pos/2]!=1) continue;
                int idx=find_elf_sym(symtab_section,(char *)start);
                if(!idx) continue;
                Elf64_Sym *sym=(Elf64_Sym *)symtab_section->data+idx;
                if(sym->st_shndx!=SHN_UNDEF) continue;
                state[pos/2]=2;
                if(thin) {
                    if(!thin_header(buf+pos,size-pos,&names,&m)) goto invalid;
                    merge_thin(s,path,&m);
                } else {
                    if(!ar_member(buf+pos,size-pos,&m)) goto invalid;
                    merge_member(s,path,&m);
                }
                added=changed=1;
            }
        } while(changed);
    }
    return added;
invalid:
    tcc_error("invalid static archive '%s'",path);
}

static void finish_group(TCCState *s,ArchiveGroup *group) {
    int added;
    do {
        added=0;
        for(ArchiveScan *a=group->first;a;a=a->next) added|=rescan_archive(s,a);
    } while(added);
    while(group->first) {
        ArchiveScan *a=group->first;
        group->first=a->next;
        tcc_free(a->state);
        tcc_free(a->buf);
        tcc_free(a);
    }
    group->last=NULL;
}

/* Takes ownership of buf, including for eager or unindexed archives. */
static void merge_archive(TCCState *s,const char *path,unsigned char *buf,size_t size,ArchiveGroup *group) {
    if(size<8) goto invalid;
    int thin=!memcmp(buf,"!<thin>\n",8);
    if(!thin && memcmp(buf,"!<arch>\n",8)) goto invalid;
    ArchiveMember dir={0},names={0},m;
    size_t path_bytes=0;
    unsigned char *state=tcc_mallocz((size+1)/2);
    for(size_t pos=8;pos<size;pos+=m.next) {
        if(thin && names.names) {
            if(!thin_header(buf+pos,size-pos,&names,&m)) goto invalid;
            char *input=thin_path(path,&m);
            path_bytes+=strlen(input)+1;
            if(path_bytes>OBJECT_LIMIT) goto invalid;
            /* Protect even unselected external inputs from -o and -MF. */
            add_input(s,input);
            tcc_free(input);
        } else if(!ar_member(buf+pos,size-pos,&m)) goto invalid;
        if(m.width) {
            if(pos!=8 || (thin && m.bsd)) goto invalid;
            dir=m;
        } else if(m.names) {
            names=m;
        } else {
            if(thin && !names.names) goto invalid;
            int eager=!dir.width || !s->alacarte_link;
            state[pos/2]=eager?2:1;
            if(eager) {
                if(thin) merge_thin(s,path,&m);
                else merge_member(s,path,&m);
            }
        }
    }
    ArchiveScan scan={NULL,path,buf,state,size};
    scan.dir=dir;
    scan.names=names;
    scan.thin=thin;
    rescan_archive(s,&scan);
    if(group && dir.width && s->alacarte_link) {
        ArchiveScan *a=tcc_malloc(sizeof(*a));
        *a=scan;
        if(group->last) group->last->next=a;
        else group->first=a;
        group->last=a;
    } else {
        tcc_free(state);
        tcc_free(buf);
    }
    return;
invalid:
    tcc_error("invalid static archive '%s'",path);
}

static unsigned char *object_snapshot(const char *path,size_t *length) {
    struct stat st;
    if(stat(path,&st)<0) {
        trace_link_file(path,0);
        tcc_error("cannot open '%s'",path);
    }
    if(st.st_size<=0||st.st_size>OBJECT_LIMIT) tcc_error("bad input size '%s'",path);
    size_t size=st.st_size;
    unsigned char *buf=tcc_malloc(size);
    int fd=open(path,O_RDONLY);
    trace_link_file(path,fd>=0);
    if(fd<0) tcc_error("cannot open '%s'",path);
    for(size_t pos=0;pos<size;) {
        size_t n=size-pos;
        long got=read(fd,buf+pos,n>4096?4096:n);
        if(got<=0) { close(fd); tcc_error("cannot read '%s'",path); }
        pos+=got;
    }
    close(fd);
    *length=size;
    return buf;
}

static void load_object(TCCState *s,const char *path,int archive) {
    size_t size;
    unsigned char *buf=object_snapshot(path,&size);
    if(archive) return merge_archive(s,path,buf,size,NULL);
    else merge_object(s,path,buf,size);
    tcc_free(buf);
}

static char *find_library_file(TCCState *s,const char *name) {
    for(int i=0;i<s->nb_library_paths;i++) {
        const char *dir=s->library_paths[i];
        size_t len=strlen(dir);
        char *path=tcc_malloc(len+strlen(name)+9);
        strcpy(path,dir);
        if(len && dir[len-1]!='/') strcat(path,"/");
        len=strlen(path);
        for(int k=0;k<(s->static_link?1:4);k++) {
            strcpy(path+len,k==1?"":"lib");
            strcat(strcat(path,name),k==3?".so":k?".def":".a");
            if(link_candidate(path)) return path;
        }
        tcc_free(path);
    }
    tcc_error("cannot find library '%s'",name);
}
