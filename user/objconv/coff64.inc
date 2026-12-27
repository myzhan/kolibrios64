// C++ adapters for the original Objconv 2.52 translation units.
// BigObj reserves a 32-bit section number in each 20-byte symbol. The rest
// of the converter uses signed 16-bit section indices and 18-byte symbols.
static uint32 obj_dword(const char *p) {
    uint32 value;
    memcpy(&value, p, sizeof(value));
    return value;
}

static bool obj_big_header(char *file, uint32 &size) {
    static const uint8 uuid[] = {0xc7,0xa1,0xba,0xd1,0xee,0xba,0xa9,0x4b,
                                 0xaf,0x20,0xfa,0xf6,0x6a,0xa4,0xdc,0xb8};
    // Leave short import records (version 0) to the upstream reader.
    if (size < 8 || obj_dword(file) != 0xffff0000 || obj_dword(file+4) != 0x86640002)
        return true;
    if (size < 56) return false;
    for (unsigned i=0; i<sizeof(uuid); ++i)
        if (uint8(file[12+i]) != uuid[i]) return false;
    for (unsigned i=28; i<44; ++i)
        if (file[i]) return false; // metadata cannot be represented in normal COFF
    uint32 n=obj_dword(file+44), sym=obj_dword(file+48), count=obj_dword(file+52);
    if (!n || n>0x7fff || n>(size-56)/40 || sym>size ||
        count>(size-sym)/20 || (!sym && count)) return false;
    uint32 end=56+40*n;
    if (sym) {
        // Compact only a trailing symbol table. No section offsets will move.
        if (sym<end || size-sym-20*count<4) return false;
        uint32 strings=obj_dword(file+sym+20*count);
        if (strings<4 || strings>size-sym-20*count) return false;
        for (uint32 i=0; i<count;) {
            const char *src=file+sym+20*i;
            char *dest=file+sym+18*i;
            uint32 section=obj_dword(src+12), aux=uint8(src[19]), kind=uint8(src[18]);
            if ((section>n && section<0xfffffffe) || aux>=count-i) return false;
            memmove(dest,src,12);
            memmove(dest+12,src+12,2);
            memmove(dest+14,src+16,4);
            ++i;
            if (kind==COFF_CLASS_FILE) {
                // FILE records carry one continuous file name across auxiliaries.
                for (uint32 j=aux*18; j<aux*20; ++j)
                    if (src[20+j]) return false;
                memmove(dest+18,src+20,18*aux);
                i+=aux;
            } else {
                for (uint32 j=0; j<aux; ++j,++i) {
                    const char *a=file+sym+20*i;
                    if (a[18] || a[19]) return false;
                    memmove(file+sym+18*i,a,18);
                }
            }
        }
        memmove(file+sym+18*count,file+sym+20*count,size-sym-20*count);
        size-=2*count;
    }
    SCOFF_FileHeader h={PE_MACHINE_X8664,uint16(n),obj_dword(file+8),sym,count,0,0};
    memcpy(file,&h,sizeof(h));
    memmove(file+20,file+56,n*40);
    memset(file+20+40*n,0,36);
    return true;
}

// IMAGE_SCN_LNK_NRELOC_OVFL stores the physical record count (including
// the marker itself) in the VirtualAddress of a dummy first relocation.
static uint32 obj_relocations(const char *file, uint32 size,
                              const SCOFF_SectionHeader *h, uint32 &offset) {
    offset=0;
    uint32 pos=h->PRelocations, count=h->NRelocations;
    if (!count && !(h->Flags & PE_SCN_LNK_NRELOC_OVFL)) return 0;
    if (!pos || pos>size) { err.submit(2035); return 0; }
    if (h->Flags & PE_SCN_LNK_NRELOC_OVFL) {
        if (count!=65535 || size-pos<10 || obj_dword(file+pos)<65536 ||
            obj_dword(file+pos+4) || file[pos+8] || file[pos+9]) {
            err.submit(2110);
            return 0;
        }
        count=obj_dword(file+pos)-1;
        pos+=10;
    }
    if (count>(size-pos)/10) { err.submit(2035); return 0; }
    offset=pos;
    return count;
}

static void obj_finish_relocations(CMemoryBuffer &data, SCOFF_SectionHeader &h,
                                   uint32 base, uint32 count) {
    if (!count) { h.PRelocations=0; return; }
    if (count<=65535) { h.NRelocations=uint16(count); return; }
    h.NRelocations=65535;
    h.Flags|=PE_SCN_LNK_NRELOC_OVFL;
    // Pushing can move the underlying buffer. Resolve the pointer afterwards.
    data.Push(0,10);
    char *p=data.Buf()+(h.PRelocations-base);
    memmove(p+10,p,10*count);
    memset(p,0,10);
    ++count;
    memcpy(p,&count,4);
}

// Check the original object before the converter starts indexing its tables.
// BigObj raw data must precede the trailing symbols compacted above.
static bool obj_prepare(char *file, uint32 &size) {
    bool big=size>=8 && obj_dword(file)==0xffff0000 && obj_dword(file+4)==0x86640002;
    if (!obj_big_header(file,size)) return false;
    if (size<2 || uint8(file[0])!=0x64 || uint8(file[1])!=0x86) return true;
    if (size<20) return false;
    SCOFF_FileHeader h;
    memcpy(&h,file,20);
    if (h.Flags & PE_F_EXEC) return true;
    uint32 end=20+h.SizeOfOptionalHeader+40*h.NumberOfSections;
    uint32 sym=h.PSymbolTable, count=h.NumberOfSymbols, limit=sym && big ? sym : size;
    if (big) end+=36;
    if (end>limit || sym>size || count>(size-sym)/18 ||
        ((count || sym) && sym<end)) return false;
    for (uint32 i=0; i<h.NumberOfSections; ++i) {
        SCOFF_SectionHeader s;
        memcpy(&s,file+20+h.SizeOfOptionalHeader+40*i,40);
        if (s.SizeOfRawData && !(s.Flags & PE_SCN_CNT_UNINIT_DATA) &&
            (s.PRawData<end || s.PRawData>limit || s.SizeOfRawData>limit-s.PRawData))
            return false;
        if (s.NRelocations || (s.Flags & PE_SCN_LNK_NRELOC_OVFL)) {
            uint32 offset;
            if (s.PRelocations<end || !obj_relocations(file,limit,&s,offset)) return false;
        }
    }
    if (sym) {
        uint32 table=sym+18*count;
        if (size-table<4) return false;
        uint32 len=obj_dword(file+table);
        if (len<4 || len>size-table) return false;
        for (uint32 i=0; i<count;) {
            const char *p=file+sym+18*i;
            uint32 aux=uint8(p[17]);
            if (aux>=count-i) return false;
            if (!obj_dword(p)) {
                uint32 name=obj_dword(p+4);
                if (name<4 || name>=len || !memchr(file+table+name,0,len-name)) return false;
            }
            i+=1+aux;
        }
    }
    return true;
}
