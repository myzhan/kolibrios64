/* Native KTCC imports and shared output. Keep the ELF symbol indices stable
 * until after build_got_entries, which may grow both symbol and string tables.
 * The kernel loader consumes only RVAs, names and zero-filled import slots. */
enum { MODULE_SLOTS=8, MODULE_BYTES=8<<20, MODULE_SPAN=64<<20, MODULE_SYMBOLS=256 };
typedef struct {
    const char *path[MODULE_SLOTS];
    unsigned deps, count, strings;
    Section *stubs;
    struct { DefImport *def; unsigned dep, offset; Section *target; } items[MODULE_SYMBOLS];
} NativeImports;

static const char *native_symbol_name(const Elf64_Sym *sym) {
    return (const char *)symtab_section->link->data+sym->st_name;
}

/* Adapt tcc_add_linker_symbols to K64's final links. Resolve references in
 * place so GOT entries, direct relocations and weak references all agree.
 * Never export synthetic names or override a definition from the inputs. */
static int native_boundary(unsigned char *provided,const char *name,Section *sec,
                           size_t offset) {
    unsigned index=find_elf_sym(symtab_section,name);
    if(!index) return 0;
    Elf64_Sym *sym=(Elf64_Sym *)symtab_section->data+index;
    if(provided[index]) tcc_error("ambiguous section boundary '%s'",name);
    if(sym->st_shndx!=SHN_UNDEF) return 0;
    sym->st_shndx=sec->sh_num;
    sym->st_value=offset;
    sym->st_size=0;
    sym->st_info=ELF64_ST_INFO(STB_GLOBAL,STT_NOTYPE);
    sym->st_other=STV_HIDDEN;
    provided[index]=1;
    return 1;
}

/* Only the final link coalesces callback arrays. Keep the actual Section
 * records for every contribution so their relocations, section symbols and
 * module fixups continue to use the original offsets. sh_offset is unused
 * in native images and holds the priority until address assignment. */
typedef struct {
    Section *first[ARRAY_KINDS],*last[ARRAY_KINDS];
    unsigned typed;
} NativeArrays;

static void native_arrays(TCCState *s,NativeArrays *a) {
    memset(a,0,sizeof(*a));
    for(int i=s->nb_sections-1;i>0;i--) {
        Section *sec=s->sections[i];
        unsigned priority;
        int j=callback_section(sec,&priority);
        if(j<0 || !sec->data_offset) continue;
        if(sec->sh_type==native_array_types[j]) a->typed|=1u<<j;
        sec->sh_type=native_array_types[j];
        sec->sh_flags|=SHF_WRITE;
        sec->sh_offset=priority;
        sec->next=a->first[j];
        a->first[j]=sec;
    }
    for(int j=0;j<ARRAY_KINDS;j++) {
        if(!a->first[j]) continue;
        /* Stable radix sort in two linear passes. Bucket 256 in the
           second pass is for entries without an explicit priority. */
        for(unsigned shift=0;shift<=8;shift+=8) {
            Section *buckets[257]={NULL};
            Section *sec=a->first[j];
            while(sec) {
                Section *next=sec->next;
                unsigned k=shift?sec->sh_offset>>8:sec->sh_offset&255;
                sec->next=buckets[k];
                buckets[k]=sec;
                sec=next;
            }
            for(int k=256;k>=0;k--) while(buckets[k]) {
                Section *item=buckets[k];
                buckets[k]=item->next;
                if(!sec) a->last[j]=item;
                item->next=sec;
                sec=item;
            }
            a->first[j]=sec;
        }
    }
}

/* Align the aggregate, never the individual contributions. Intervening
 * padding would be visible to programs walking the start/end pair. */
static size_t native_place_arrays(NativeArrays *a,size_t base,size_t pos,
                                  size_t align,size_t limit) {
    if(align<16) align=16;
    for(int j=0;j<ARRAY_KINDS;j++) {
        if(!a->first[j]) continue;
        pos=(pos+align-1)&-align;
        for(Section *sec=a->first[j];sec;sec=sec->next) {
            if(pos>limit || sec->data_offset>limit-pos)
                tcc_error("callback array exceeds image limit");
            sec->sh_addr=base+pos;
            pos+=sec->data_offset;
        }
    }
    return pos;
}

static int native_boundaries(TCCState *s,NativeArrays *arrays) {
    int custom=0;
    Elf64_Sym *sym;
    for_each_elem(symtab_section,1,sym,Elf64_Sym) {
        if(sym->st_shndx!=SHN_UNDEF) continue;
        const char *name=native_symbol_name(sym);
        if(!strncmp(name,"__start_",8) || !strncmp(name,"__stop_",7)) {
            custom=1;
            break;
        }
    }
    unsigned char *provided=tcc_mallocz(symtab_section->data_offset/sizeof(*sym));
    int any=native_boundary(provided,"_etext",text_section,text_section->data_offset);
    any|=native_boundary(provided,"_edata",data_section,data_section->data_offset);
    any|=native_boundary(provided,"_end",bss_section,bss_section->data_offset);
    char *buf=NULL;
    size_t capacity=0;
    for(int i=1;i<s->nb_sections;i++) {
        Section *sec=s->sections[i];
        if(!(sec->sh_flags&SHF_ALLOC) || !object_payload(sec->sh_type)) continue;
        const char *name=sec->name;
        if(!custom || !*name || *name=='.') continue;
        const char *p=name;
        while(isid(*p) || isnum(*p)) p++;
        if(*p) continue;
        /* An identifier may exceed the ELF reader's limit in a C source. */
        size_t size=p-name+1;
        if(capacity<size+8) buf=tcc_realloc(buf,capacity=size+8);
        memcpy(buf,"__start_",8);
        memcpy(buf+8,name,size);
        any|=native_boundary(provided,buf,sec,0);
        memcpy(buf+1,"__stop_",7);
        any|=native_boundary(provided,buf+1,sec,sec->data_offset);
    }
    tcc_free(buf);
    for(unsigned j=0;j<ARRAY_KINDS;j++) {
        Section *sec=arrays->first[j],*last=arrays->last[j];
        char name[32];
        const char *base=array_section_name(native_array_types[j])+1;
        snprintf(name,sizeof(name),"__%s_start",base);
        int start=native_boundary(provided,name,sec?sec:data_section,0);
        /* Standard executables have already installed their CRT adapter.
           Modules and raw entry points must handle typed arrays themselves. */
        if(!start && (arrays->typed&(1u<<j)))
            tcc_error("'%s' needs explicit iteration from %s",sec->name,name);
        any|=start;
        snprintf(name,sizeof(name),"__%s_end",base);
        any|=native_boundary(provided,name,last?last:data_section,last?last->data_offset:0);
    }
    tcc_free(provided);
    return any;
}


static unsigned native_slot(TCCState *s,NativeImports *m,DefImport *d,int shared) {
    unsigned dep=0;
    while(dep<m->deps && !def_equal(m->path[dep],d->path)) dep++;
    if(dep==m->deps) {
        if(dep>=MODULE_SLOTS-shared) tcc_error("too many module dependencies");
        m->path[m->deps++]=d->path;
        m->strings+=strlen(d->path)+1;
    }
    for(unsigned i=0;i<m->count;i++) {
        DefImport *prev=m->items[i].def;
        if(m->items[i].dep==dep && prev->ordinal==d->ordinal &&
           (d->ordinal>=0 || !strcmp(prev->name,d->name))) return i;
    }
    if(m->count==MODULE_SYMBOLS) tcc_error("too many imported symbols");
    if(!m->stubs) {
        m->stubs=new_section(s,".k64.imports",SHT_PROGBITS,SHF_ALLOC|SHF_EXECINSTR);
        m->stubs->sh_addralign=16;
    }
    /* jmp qword [rip+2] preserves the caller's stack, integer and XMM
       arguments. The last eight bytes are patched before the RX mapping
       becomes visible to any user thread. */
    static const unsigned char code[16]={0xff,0x25,2,0,0,0,0x66,0x90};
    memcpy(section_ptr_add(m->stubs,16),code,16);
    if(d->ordinal<0) m->strings+=strlen(d->name)+1;
    m->items[m->count].dep=dep;
    m->items[m->count].def=d;
    m->items[m->count].target=m->stubs;
    m->items[m->count].offset=m->count*16+8;
    return m->count++;
}

static NativeImports *native_imports(TCCState *s,DefTable *defs,int shared) {
    NativeImports *m=tcc_mallocz(sizeof(*m));
    if(!defs->buckets) return m;
    Elf64_Sym *sym;
    for_each_elem(symtab_section,1,sym,Elf64_Sym) {
        if(sym->st_shndx!=SHN_UNDEF) continue;
        DefImport *d=find_def(defs,native_symbol_name(sym));
        if(!d) continue;
        unsigned slot=native_slot(s,m,d,shared);
        sym->st_value=slot*16;
        sym->st_shndx=m->stubs->sh_num;
        if(ELF64_ST_TYPE(sym->st_info)==STT_OBJECT) sym->st_value+=8;
    }
    if(!m->count) return m;
    /* KTCC accesses external data through the GOT. Its actual GOT cell
       is the loader-patched qword, not a pointer to the function stub. */
    for(int i=1;i<s->nb_sections;i++) {
        Section *rel=s->sections[i]->reloc;
        if(!rel || rel->link!=symtab_section) continue;
        Elf64_Rela *r,*keep=(Elf64_Rela *)rel->data;
        for_each_elem(rel,0,r,Elf64_Rela) {
            unsigned idx=ELF64_R_SYM(r->r_info);
            sym=(Elf64_Sym *)symtab_section->data+idx;
            if(sym->st_shndx==m->stubs->sh_num &&
               (ELF64_R_TYPE(r->r_info)==R_X86_64_SIZE32 ||
                ELF64_R_TYPE(r->r_info)==R_X86_64_SIZE64))
                tcc_error("unknown imported symbol size '%s'",native_symbol_name(sym));
            if(sym->st_shndx!=m->stubs->sh_num || ELF64_ST_TYPE(sym->st_info)!=STT_OBJECT) {
                *keep++=*r;
                continue;
            }
            if(ELF64_R_TYPE(r->r_info)==R_X86_64_64) {
                /* A static pointer initializer is patched in its own file
                   cell. In an application the startup then copies it to RW. */
                Section *target=s->sections[i];
                if(r->r_addend || (r->r_offset&7) || read64le(target->data+r->r_offset))
                    tcc_error("invalid imported pointer initializer '%s'",native_symbol_name(sym));
                if(m->count==MODULE_SYMBOLS) tcc_error("too many import patches");
                unsigned j=m->count++;
                m->items[j]=m->items[sym->st_value/16];
                m->items[j].target=target;
                m->items[j].offset=r->r_offset;
                DefImport *d=m->items[j].def;
                if(d->ordinal<0) m->strings+=strlen(d->name)+1;
                continue;
            }
            if(ELF64_R_TYPE(r->r_info)!=R_X86_64_GOTPCREL)
                tcc_error("imported data '%s' requires GOTPCREL",native_symbol_name(sym));
            r->r_info=ELF64_R_INFO(idx,R_X86_64_PC32);
            r->r_addend=-4;
            *keep++=*r;
        }
        if(rel->data_offset) rel->data_offset=(unsigned char *)keep-rel->data;
    }
    return m;
}

static unsigned native_import_bytes(NativeImports *m) {
    return 4*m->deps+12*m->count+m->strings;
}

static unsigned append_metadata(unsigned char *image,unsigned *cursor,const char *str) {
    unsigned at=*cursor;
    size_t n=strlen(str)+1;
    memcpy(image+at,str,n);
    *cursor+=n;
    return at;
}

static void native_write_imports(NativeImports *m,unsigned char *image,unsigned table,
                                 unsigned *strings,unsigned rx) {
    for(unsigned i=0;i<m->deps;i++,table+=4)
        write32le(image+table,append_metadata(image,strings,m->path[i]));
    for(unsigned i=0;i<m->count;i++) {
        DefImport *d=m->items[i].def;
        unsigned long pos=m->items[i].target->sh_addr+m->items[i].offset;
        if(rx && pos>=SEGMENT_RX) pos=pos>=SEGMENT_RW ? pos-SEGMENT_RW+rx : pos-SEGMENT_RX;
        else if(rx) pos=pos>=RW_BASE ? pos-RW_BASE+rx : pos-RX_BASE;
        unsigned at=table+12*i;
        while(at>table && read32le(image+at-12)>pos) {
            memcpy(image+at,image+at-12,12);
            at-=12;
        }
        if(at>table && read32le(image+at-12)==pos) tcc_error("overlapping module imports");
        write32le(image+at,pos);
        write32le(image+at+4,m->items[i].dep);
        write32le(image+at+8,d->ordinal>=0 ? 0x80000000u|d->ordinal :
                  append_metadata(image,strings,d->name));
    }
}

/* Short references and RIP-relative instructions already survive a change
 * of base. Absolute pointers, including the compiler's own GOT, need one
 * sorted fixup per aligned qword. Reject layouts the loader cannot express. */
static unsigned module_fixups(TCCState *s,unsigned char *image,unsigned at,unsigned file,
                              unsigned span) {
    unsigned count=0;
    unsigned char *used=image?tcc_mallocz(file/8):NULL;
    for(int i=1;i<s->nb_sections;i++) {
        Section *sec=s->sections[i];
        if(!sec->reloc || !(sec->sh_flags&SHF_ALLOC)) continue;
        Elf64_Rela *r;
        for_each_elem(sec->reloc,0,r,Elf64_Rela) {
            Elf64_Sym *sym=(Elf64_Sym *)symtab_section->data+ELF64_R_SYM(r->r_info);
            int local=sym->st_shndx!=SHN_ABS && sym->st_shndx!=SHN_UNDEF;
            switch(ELF64_R_TYPE(r->r_info)) {
            case R_X86_64_SIZE32: case R_X86_64_SIZE64:
            case R_X86_64_GOTPCREL: continue;
            case R_X86_64_PC32: case R_X86_64_PC64:
                if(!local) tcc_error("non-relative module reference");
                continue;
            case R_X86_64_64: case R_X86_64_GLOB_DAT:
                if(!local) continue;
                break;
            default:
                if(sym->st_shndx==SHN_UNDEF)
                    tcc_error("undefined symbol '%s'",native_symbol_name(sym));
                tcc_error("unsupported shared relocation in '%s'",sec->name);
            }
            if(++count>MODULE_BYTES/8) tcc_error("too many module relocations");
            if(image) {
                unsigned long pos=sec->sh_addr+r->r_offset;
                if(pos>file-8 || (pos&7) || used[pos/8] || read64le(image+pos)>=span)
                    tcc_error("invalid module pointer in '%s'",sec->name);
                used[pos/8]=1;
            }
        }
    }
    if(image) {
        for(unsigned i=0;i<file/8;i++) if(used[i]) {
            write32le(image+at,i*8);
            at+=4;
        }
        tcc_free(used);
    }
    return count;
}

static unsigned char *emit_module(TCCState *s,DefTable *defs,CString *definition,
                        const char *module_name) {
    unsigned list[MODULE_SYMBOLS],exports=0,names=0;
    relocate_common_syms();
    NativeArrays arrays;
    native_arrays(s,&arrays);
    int boundaries=native_boundaries(s,&arrays);
    Elf64_Sym *sym,*symbols=(Elf64_Sym *)symtab_section->data;
    for_each_elem(symtab_section,1,sym,Elf64_Sym) {
        if(!sym->st_shndx || sym->st_shndx>=s->nb_sections ||
           !(s->sections[sym->st_shndx]->sh_flags&SHF_ALLOC) ||
           ELF64_ST_BIND(sym->st_info)==STB_LOCAL || sym->st_other==STV_HIDDEN) continue;
        const char *name=native_symbol_name(sym);
        if(!*name) continue;
        if(strlen(name)>=64 || exports==MODULE_SYMBOLS) tcc_error("module export limit exceeded");
        for(const char *p=name;*p;p++)
            if((unsigned char)*p<32 || *p==127 || *p=='"') tcc_error("invalid module export");
        /* Stable lexical order also gives reproducible zero-based ordinals. */
        unsigned j=exports++;
        while(j && strcmp(native_symbol_name(symbols+list[j-1]),name)>0) {
            list[j]=list[j-1];
            j--;
        }
        list[j]=sym-symbols;
        names+=strlen(name)+1;
    }
    if(!exports) tcc_error("no public module exports");
    NativeImports *m=native_imports(s,defs,1);
    for_each_elem(symtab_section,1,sym,Elf64_Sym)
        if(sym->st_shndx!=SHN_UNDEF) sym->st_other=STV_HIDDEN;
    build_got_entries(s);
    unsigned fixes=module_fixups(s,NULL,0,0,0);
    unsigned tab=40+exports*8+4*fixes;
    unsigned metadata=tab+native_import_bytes(m)+names;
    size_t pos=metadata,rw=0,file=0;
    for(int part=0;part<3;part++) {
        if(part==1) rw=pos=(pos+4095)&~4095UL;
        for(int i=1;i<s->nb_sections;i++) {
            Section *sec=s->sections[i];
            if(!(sec->sh_flags&SHF_ALLOC) || (!sec->data_offset && !boundaries) ||
               array_section_name(sec->sh_type)) continue;
            int kind=sec->sh_type==SHT_NOBITS?2:(sec->sh_flags&SHF_WRITE)?1:0;
            if(kind!=part) continue;
            if(part && (sec->sh_flags&SHF_EXECINSTR)) tcc_error("writable module code");
            size_t align=sec->sh_addralign;
            if(align<16) align=16;
            if(align>MODULE_SPAN || (align&(align-1))) tcc_error("bad module alignment");
            pos=(pos+align-1)&-align;
            if(pos>MODULE_SPAN || sec->data_offset>MODULE_SPAN-pos)
                tcc_error("module memory exceeds 64 MiB");
            sec->sh_addr=pos;
            pos+=sec->data_offset;
        }
        if(part==0 && pos==metadata) pos++; /* data-only module */
        if(part==1) file=pos=native_place_arrays(&arrays,0,pos,16,MODULE_SPAN);
    }
    if(file>MODULE_BYTES) tcc_error("module file exceeds 8 MiB");
    /* The loader only relocates pointers strictly inside the mapped span.
       Reserve one zero byte for a final one-past-the-end marker. */
    if(boundaries && ++pos>MODULE_SPAN) tcc_error("module memory exceeds 64 MiB");
    relocate_syms(s,0);
    if(s->nb_errors) tcc_error(NULL);
    unsigned char *buf=tcc_mallocz(file);
    memcpy(buf,"K64LIB03",8);
    write32le(buf+8,file);
    write32le(buf+12,exports);
    write32le(buf+16,rw);
    write32le(buf+20,pos);
    write32le(buf+24,fixes);
    write32le(buf+28,metadata);
    write32le(buf+32,m->deps);
    write32le(buf+36,m->count);
    unsigned cursor=tab+4*m->deps+12*m->count;
    CString def;
    cstr_new(&def);
    cstr_cat(&def,"LIBRARY ",-1);
    int quoted=strchr(module_name,' ') || strchr(module_name,';');
    if(quoted) cstr_ccat(&def,'"');
    cstr_cat(&def,module_name,-1);
    if(quoted) cstr_ccat(&def,'"');
    cstr_cat(&def,"\n\nEXPORTS\n",-1);
    symbols=(Elf64_Sym *)symtab_section->data;
    for(unsigned i=0;i<exports;i++) {
        sym=symbols+list[i];
        const char *name=native_symbol_name(sym);
        if(sym->st_value<metadata || sym->st_value>=pos)
            tcc_error("invalid module export '%s'",name);
        write32le(buf+40+8*i,sym->st_value);
        write32le(buf+44+8*i,append_metadata(buf,&cursor,name));
        int quote=def_equal(name,"LIBRARY") || def_equal(name,"EXPORTS");
        for(const char *p=name;*p;p++)
            if(!((*p>='A' && *p<='Z') || (*p>='a' && *p<='z') ||
                 (*p>='0' && *p<='9') || strchr("_.$?-",*p))) quote=1;
        if(quote) cstr_ccat(&def,'"');
        cstr_cat(&def,name,-1);
        if(quote) cstr_ccat(&def,'"');
        cstr_ccat(&def,'\n');
    }
    native_write_imports(m,buf,tab,&cursor,0);
    assert(cursor==metadata);
    for(int i=1;i<s->nb_sections;i++) {
        Section *sec=s->sections[i];
        if(!(sec->sh_flags&SHF_ALLOC)||sec->sh_type==SHT_NOBITS||!sec->data_offset) continue;
        if(sec->reloc) relocate_section(s,sec);
        memcpy(buf+sec->sh_addr,sec->data,sec->data_offset);
    }
    if(s->nb_errors) tcc_error(NULL);
    module_fixups(s,buf,40+8*exports,file,pos);
    if(definition) *definition=def;
    else cstr_free(&def);
    return buf;
}

static int startup_symbol(const char *name) {
    int i=find_elf_sym(symtab_section,name);
    Elf64_Sym *tab=(Elf64_Sym *)symtab_section->data;
    return i && tab[i].st_shndx!=SHN_UNDEF?i:0;
}

static int link_source(TCCState *s,const char *source);

/* Compile the small C dispatcher only for arrays the program does not
 * already traverse. In particular a manual init loop need not take over
 * fini. Register fini first so the existing LIFO atexit chain runs it
 * after user callbacks, on return from main or exit, but never _Exit. */
static void link_array_startup(TCCState *s,int entry,NativeArrays *arrays) {
    unsigned active=0;
    for(int j=0;j<ARRAY_KINDS;j++) {
        if(!arrays->first[j]) continue;
        const char *base=array_section_name(native_array_types[j])+1;
        char marker[32];
        snprintf(marker,sizeof(marker),"__%s_start",base);
        if(find_elf_sym(symtab_section,marker)) continue;
        snprintf(marker,sizeof(marker),"__%s_end",base);
        if(startup_symbol(marker)) tcc_error("conflicting callback boundary '%s'",marker);
        active|=1u<<j;
    }
    if(!active) return;
    if(find_elf_sym(symtab_section,"__k64_array_main"))
        tcc_error("reserved symbol '__k64_array_main'");
    CString src;
    cstr_new(&src);
    cstr_cat(&src,"typedef void (*callback)(void); int main(int,char **);",-1);
    if(active&(1u<<FINI)) cstr_cat(&src,
        "int atexit(callback); extern callback __fini_array_start[], __fini_array_end[];"
        "static void finish(void) { callback *p=__fini_array_end;"
        " while(p!=__fini_array_start) { --p; if(*p) (*p)(); } }",-1);
    cstr_cat(&src,"int __k64_array_main(int argc,char **argv) { callback *p;",-1);
    if(active&(1u<<FINI)) cstr_cat(&src,"if(atexit(finish)) return 1;",-1);
    for(int j=PREINIT;j<=INIT;j++) if(active&(1u<<j)) {
        char loop[192];
        const char *base=array_section_name(native_array_types[j])+1;
        snprintf(loop,sizeof(loop),
            "extern callback __%s_start[], __%s_end[];"
            " for(p=__%s_start; p!=__%s_end; ++p) if(*p) (*p)();",base,base,base,base);
        cstr_cat(&src,loop,-1);
    }
    cstr_cat(&src,"return main(argc,argv);}",0);
    int failed=link_source(s,src.data);
    cstr_free(&src);
    if(failed) tcc_error(NULL);

    /* Redirect only the CRT's call, after argc/argv setup. Leave references
     * to main from application code (including recursive calls) untouched.
     * CRT0's assembly label has no ELF size, but ends at its exit stub. */
    Elf64_Sym *tab=(Elf64_Sym *)symtab_section->data,*start=tab+entry;
    unsigned main_id=find_elf_sym(symtab_section,"main");
    int adapter=startup_symbol("__k64_array_main");
    Section *sec=s->sections[start->st_shndx];
    size_t limit=start->st_value+start->st_size;
    int stub=startup_symbol("__k64_crt_exit");
    if(!start->st_size && entry==startup_symbol("_start") && stub &&
       tab[stub].st_shndx==start->st_shndx) limit=tab[stub].st_value;
    if(sec->reloc && adapter && main_id) {
        Elf64_Rela *r;
        for_each_elem(sec->reloc,0,r,Elf64_Rela) {
            unsigned type=ELF64_R_TYPE(r->r_info);
            if(ELF64_R_SYM(r->r_info)==main_id && r->r_offset>start->st_value &&
               r->r_offset<limit && (type==R_X86_64_PC32 || type==R_X86_64_PLT32) &&
               sec->data[r->r_offset-1]==0xe8) {
                r->r_info=ELF64_R_INFO(adapter,type);
                return;
            }
        }
    }
    tcc_error("callback arrays require a standard C entry");
}
