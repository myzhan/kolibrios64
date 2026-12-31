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
