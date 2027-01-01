// SPDX-License-Identifier: GPL-3.0-or-later
// ELF64 -> AMD64 BigObj v2. Keep all input, output, group and symbol
// indices full width until the final COFF fields have been validated.
class ObjWideCoff : private ObjWideInput {
    enum : uint32 { limit=64*1024*1024, reserved=0xff00, groupFlag=0x200 };
    struct Mapping {
        uint32 number,reloc,group,owner,signature,sectionRecord;
    };
    struct Record {
        char name[8];
        uint32 value,section;
        uint16 type;
        uint8 kind,aux;
    };
    static_assert(sizeof(Record)==20 && sizeof(Elf64_Ehdr)==64,"record layout");
    CArrayBuf<Mapping> slots;
    CArrayBuf<uint32> records;       // BigObj symbol index plus one
    CMemoryBuffer symbols,strings;
    CFileBuffer body;
    const char *file;
    uint32 start,n,names,symtab,extended,count,outCount;
    Elf64_Shdr sym,str,index;

    Elf64_Shdr section(uint32 i) const {
        Elf64_Shdr h;
        memcpy(&h,file+start+64*i,64);
        return h;
    }
    Elf64_Sym symbol(uint32 i) const {
        Elf64_Sym s;
        memcpy(&s,file+sym.sh_offset+24*i,24);
        return s;
    }
    // SHN_ABS and SHN_COMMON are special only in the 16-bit field.
    uint32 source(const Elf64_Sym &s,uint32 i) const {
        if (s.st_shndx>=reserved)
            return s.st_shndx==uint16(SHN_XINDEX)?obj_dword(file+index.sh_offset+4*i):0;
        return s.st_shndx;
    }
    bool table(const Elf64_Shdr &s) const {
        return s.sh_type==SHT_STRTAB && s.sh_size && !file[s.sh_offset] &&
               !file[s.sh_offset+s.sh_size-1];
    }
    bool read(bool archiveMember=false) {
        if (size<64 || size>limit) return false;
        Elf64_Ehdr eh;
        memcpy(&eh,file,64);
        if (eh.e_ident[5]!=1 || eh.e_ident[6]!=1 || eh.e_version!=EV_CURRENT ||
            eh.e_machine!=EM_X86_64 || eh.e_type!=ET_REL || eh.e_phnum || eh.e_ehsize!=64 ||
            eh.e_shentsize!=64 || eh.e_shoff<64 || eh.e_shoff>size-64 || (eh.e_shoff&7) ||
            eh.e_shnum>=reserved) return false;
        start=uint32(eh.e_shoff);
        Elf64_Shdr zero=section(0);
        // The original Objconv COF2ELF writer leaves the offset of its
        // empty SHT_NULL at the end of the ELF header. The ordinary
        // converter ignores it. Keep extended index validation strict.
        bool legacy=archiveMember && eh.e_shnum && eh.e_shnum<=32767 &&
                    eh.e_shstrndx!=uint16(SHN_XINDEX) && zero.sh_offset==64;
        if (zero.sh_type || zero.sh_name || zero.sh_flags || (zero.sh_offset && !legacy) ||
            zero.sh_addr || zero.sh_info || zero.sh_entsize || zero.sh_addralign) return false;
        n=eh.e_shnum;
        if (n?zero.sh_size!=0:zero.sh_size<reserved || zero.sh_size>(size-start)/64) return false;
        if (!n) n=uint32(zero.sh_size);
        if (n>(size-start)/64) return false;
        names=eh.e_shstrndx;
        if (names==uint16(SHN_XINDEX)) {
            names=zero.sh_link;
            if (names<reserved) return false;
        } else if (zero.sh_link || names>=reserved) return false;
        if (!names || names>=n) return false;
        ranges.SetNum((size+7)/8);
        if (!claim(0,64) || !claim(start,n*64)) return false;
        slots.SetNum(n);
        symtab=extended=count=outCount=0;
        for (uint32 i=1;i<n;i++) {
            Elf64_Shdr h=section(i);
            if (h.sh_size>limit || h.sh_link>=n ||
                (h.sh_addralign & (h.sh_addralign-1)) ||
                (h.sh_type!=SHT_NOBITS && (h.sh_offset>size ||
                 !claim(uint32(h.sh_offset),uint32(h.sh_size))))) return false;
            if (h.sh_type==SHT_SYMTAB) {
                if (symtab || h.sh_entsize!=24 || h.sh_size%24 || !h.sh_link ||
                    !h.sh_info || h.sh_info>h.sh_size/24) return false;
                symtab=i;
                sym=h;
                count=uint32(h.sh_size/24);
            } else if (h.sh_type==SHT_SYMTAB_SHNDX) {
                if (extended || h.sh_flags || h.sh_info || h.sh_entsize!=4 || !h.sh_link) return false;
                extended=i;
                index=h;
            }
        }
        if (!table(section(names))) return false;
        if (extended && (index.sh_link!=symtab || index.sh_size!=4*count)) return false;
        if (!symtab) return true;
        str=section(sym.sh_link);
        if (!table(str)) return false;
        records.SetNum(count);
        for (uint32 i=0;i<count;i++) {
            Elf64_Sym s=symbol(i);
            uint32 extra=extended?obj_dword(file+index.sh_offset+4*i):0;
            if (!i && (s.st_shndx || s.st_name || s.st_type || s.st_value || s.st_other ||
                       s.st_size)) return false;
            if (s.st_name>=str.sh_size || (s.st_bind==STB_LOCAL)!=(i<sym.sh_info)) return false;
            if (s.st_shndx==uint16(SHN_XINDEX)) {
                if (extra<reserved || extra>=n) return false;
            } else if (extra || (s.st_shndx<reserved?s.st_shndx>=n:
                       s.st_shndx!=uint16(SHN_ABS) && s.st_shndx!=uint16(SHN_COMMON))) return false;
        }
        return true;
    }

    bool mapSections() {
        Elf64_Shdr labels=section(names);
        for (uint32 i=1;i<n;i++) {
            Elf64_Shdr h=section(i);
            if (h.sh_name>=labels.sh_size) return false;
            const char *name=file+labels.sh_offset+h.sh_name;
            switch (h.sh_type) {
            case SHT_GROUP: {
                if (!symtab || h.sh_link!=symtab || h.sh_flags || !h.sh_info || h.sh_info>=count ||
                    h.sh_entsize!=4 || h.sh_size<8 || h.sh_size%4 ||
                    obj_dword(file+h.sh_offset)!=GRP_COMDAT) return false;
                Elf64_Sym key=symbol(h.sh_info);
                uint32 owner=source(key,h.sh_info);
                if (!owner || slots[owner].signature || key.st_value || key.st_bind==STB_LOCAL)
                    return false;
                slots[owner].signature=h.sh_info;
                for (uint32 j=4;j<h.sh_size;j+=4) {
                    uint32 member=obj_dword(file+h.sh_offset+j);
                    if (member<=i || member>=n || slots[member].group ||
                        !(section(member).sh_flags&groupFlag)) return false;
                    slots[member].group=i;
                    slots[member].owner=owner;
                }
                if (slots[owner].group!=i) return false;
                break;
            }
            case SHT_REL: case SHT_RELA: {
                uint32 entry=h.sh_type==SHT_REL?16:24;
                uint32 to=h.sh_info;
                if (!symtab || h.sh_link!=symtab || !to || to>=n || slots[to].reloc ||
                    h.sh_entsize!=entry || h.sh_size%entry) return false;
                slots[to].reloc=i;
                break;
            }
            case SHT_NOBITS: case SHT_PROGBITS:
            case SHT_INIT_ARRAY: case SHT_FINI_ARRAY: case SHT_PREINIT_ARRAY:
                if (cmd.DebugInfo==CMDL_DEBUG_STRIP &&
                    (!strncmp(name,".debug",6) || !strncmp(name,".zdebug",7) ||
                     !strncmp(name,".stab",5))) {
                    cmd.CountDebugRemoved();
                    break;
                }
                if (cmd.ExeptionInfo==CMDL_EXCEPTION_STRIP &&
                    (!strncmp(name,".eh_frame",9) || !strncmp(name,".gcc_except_table",17))) {
                    cmd.CountExceptionRemoved();
                    break;
                }
                if (!strcmp(name,".comment") || !strcmp(name,".note.GNU-stack")) break;
                // TLS and compressed payloads would require a format conversion.
                if (!*name || h.sh_addralign>8192 || (h.sh_flags & (0x400|0x800))) return false;
                slots[i].number=++outCount;
                break;
            case SHT_SYMTAB: case SHT_STRTAB: case SHT_SYMTAB_SHNDX:
                break;
            default:
                if (h.sh_flags&SHF_ALLOC) return false;
            }
        }
        for (uint32 i=1;i<n;i++) {
            Elf64_Shdr h=section(i);
            Mapping &m=slots[i];
            if (bool(h.sh_flags&groupFlag)!=bool(m.group)) return false;
            if (m.group && (!slots[m.owner].number ||
                (!m.number && h.sh_type!=SHT_REL && h.sh_type!=SHT_RELA))) return false;
            if (m.reloc && (slots[m.reloc].group!=m.group ||
                (h.sh_type!=SHT_PROGBITS && h.sh_type!=SHT_INIT_ARRAY &&
                 h.sh_type!=SHT_FINI_ARRAY && h.sh_type!=SHT_PREINIT_ARRAY))) return false;
        }
        return outCount && outCount<=(limit-56)/40;
    }

    // A section definition and its symbol share a single long-name entry.
    bool nameFields(const char *name,char *field,char *label=nullptr) {
        uint32 length=uint32(strlen(name));
        if (!length) return false;
        if (length<=8 && (!label || *name!='/')) {
            memcpy(field,name,length);
            if (label) memcpy(label,name,length);
            return true;
        }
        if (length>=limit-strings.GetDataSize()) return false;
        uint32 offset=strings.PushString(name);
        memcpy(field+4,&offset,4);
        if (!label) return true;
        label[0]='/';
        if (offset>9999999) {
            const char *alphabet="ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789+/";
            label[1]='/';
            for (int i=7;i>=2;i--,offset>>=6) label[i]=alphabet[offset&63];
        } else {
            uint32 len=1;
            for (uint32 p=offset;p>=10;p/=10) ++len;
            for (;len;--len,offset/=10) label[len]=char('0'+offset%10);
        }
        return true;
    }
    bool push(Record r,const char *name,uint32 &out) {
        if (symbols.GetDataSize()>limit-60 || !nameFields(name,r.name)) return false;
        if (r.kind==COFF_CLASS_WEAK_EXTERNAL) {
            // Represent a defined weak symbol by a weak external whose
            // SEARCH_ALIAS auxiliary selects a private, defined fallback.
            Record fallback=r;
            fallback.kind=COFF_CLASS_STATIC;
            uint32 tag=symbols.Push(&fallback,20)/20;
            r.section=r.value=0;
            r.aux=1;
            out=symbols.Push(&r,20)/20+1;
            uint32 aux[5]={tag,3,0,0,0};
            symbols.Push(aux,20);
        } else out=symbols.Push(&r,20)/20+1;
        return true;
    }
    bool emitSymbol(uint32 i,bool signature=false) {
        Elf64_Sym s=symbol(i);
        uint32 from=source(s,i);
        Mapping &m=slots[from];
        if (from && !m.number) return !signature;
        if (s.st_type==STT_FILE) return !signature;
        if (s.st_type==STT_SECTION) {
            if (!from || signature || s.st_value || s.st_bind!=STB_LOCAL) return false;
            records[i]=m.sectionRecord;
            return true;
        }
        if (s.st_bind>STB_WEAK || (s.st_type>STT_FUNC && s.st_type!=STT_COMMON) ||
            s.st_value>0xffffffffu || (from && s.st_value>section(from).sh_size)) return false;
        Record r={};
        r.section=m.number;
        r.value=uint32(s.st_value);
        if (s.st_shndx==uint16(SHN_ABS)) r.section=~0u;
        else if (s.st_shndx==uint16(SHN_COMMON)) {
            if (!s.st_size || s.st_size>0xffffffffu || s.st_bind!=STB_GLOBAL) return false;
            r.value=uint32(s.st_size);
        } else if (!from && (r.value || s.st_bind==STB_LOCAL)) return false;
        if (s.st_type==STT_FUNC) r.type=COFF_TYPE_FUNCTION;
        r.kind=s.st_bind==STB_LOCAL?COFF_CLASS_STATIC:COFF_CLASS_EXTERNAL;
        const char *name=file+str.sh_offset+s.st_name,*replacement;
        int action=cmd.SymbolChange(name,&replacement,s.st_bind==STB_LOCAL?SYMT_LOCAL:
                                    r.section?SYMT_PUBLIC:SYMT_EXTERNAL);
        if (s.st_bind==STB_WEAK && !signature) r.kind=COFF_CLASS_WEAK_EXTERNAL;
        if (action==SYMA_CHANGE_NAME) name=replacement;
        else if (action==SYMA_MAKE_WEAK && !signature) r.kind=COFF_CLASS_WEAK_EXTERNAL;
        else if (action==SYMA_MAKE_LOCAL && !signature && r.section) r.kind=COFF_CLASS_STATIC;
        else if (action==SYMA_ALIAS && !signature && r.section && replacement) {
            uint32 alias;
            if (!push(r,replacement,alias)) return false;
        } else if (action!=SYMA_NOCHANGE) return false;
        if (r.kind==COFF_CLASS_WEAK_EXTERNAL && !from) return false;
        return push(r,name,records[i]);
    }

    bool room(uint32 bytes) {
        return uint64(body.GetDataSize())+symbols.GetDataSize()+strings.GetDataSize()+bytes<=limit;
    }
    bool sections() {
        strings.Push(nullptr,4);
        body.Push(nullptr,56+40*outCount);
        Elf64_Shdr labels=section(names);
        for (uint32 i=1;i<n;i++) {
            Mapping &m=slots[i];
            if (!m.number) continue;
            Elf64_Shdr h=section(i);
            const char *name=file+labels.sh_offset+h.sh_name,*replacement;
            int action=cmd.SymbolChange(name,&replacement,SYMT_SECTION);
            if (action==SYMA_CHANGE_NAME) name=replacement;
            else if (action!=SYMA_NOCHANGE) return false;
            SCOFF_SectionHeader out={};
            Record r={};
            if (!nameFields(name,r.name,out.Name) || symbols.GetDataSize()>limit-40) return false;
            r.kind=COFF_CLASS_STATIC;
            r.section=m.number;
            r.aux=1;
            m.sectionRecord=symbols.Push(&r,20)/20+1;
            uint32 parent=m.group?slots[m.owner].number:m.number;
            uint32 selection=m.group?(m.owner==i?2:5):0;
            uint32 aux[5]={uint32(h.sh_size),0,0,(parent&65535)|(selection<<16),parent>>16};
            symbols.Push(aux,20);
            // COFF linkers look for the key immediately after the section definition.
            if (m.signature && !emitSymbol(m.signature,true)) return false;
            uint32 align=PE_SCN_ALIGN_1;
            for (uint64 a=h.sh_addralign;a>1;a>>=1) align+=PE_SCN_ALIGN_1;
            out.Flags=PE_SCN_MEM_READ|align;
            if (m.group) out.Flags|=PE_SCN_LNK_COMDAT;
            if (h.sh_flags&SHF_WRITE) out.Flags|=PE_SCN_MEM_WRITE;
            if (!(h.sh_flags&SHF_ALLOC)) out.Flags|=PE_SCN_MEM_DISCARDABLE;
            out.SizeOfRawData=uint32(h.sh_size);
            if (h.sh_type==SHT_NOBITS) out.Flags|=PE_SCN_CNT_UNINIT_DATA;
            else {
                if (h.sh_flags&SHF_EXECINSTR) out.Flags|=PE_SCN_MEM_EXECUTE|PE_SCN_CNT_CODE;
                else out.Flags|=PE_SCN_CNT_INIT_DATA;
                if (!room(out.SizeOfRawData)) return false;
                if (out.SizeOfRawData)
                    out.PRawData=body.Push(file+h.sh_offset,out.SizeOfRawData);
            }
            memcpy(body.Buf()+56+40*(m.number-1),&out,40);
        }
        for (uint32 i=1;i<count;i++)
            if (!records[i] && !emitSymbol(i)) return false;
        return room(0);
    }

    bool relocations() {
        ranges.SetZero();
        for (uint32 i=1;i<n;i++) {
            Mapping &m=slots[i];
            if (!m.number || !m.reloc) continue;
            uint32 offset=56+40*(m.number-1);
            SCOFF_SectionHeader out;
            memcpy(&out,body.Buf()+offset,40);
            Elf64_Shdr fixups=section(m.reloc);
            out.PRelocations=body.GetDataSize();
            uint32 used=0;
            for (uint32 j=0;j<fixups.sh_size;j+=uint32(fixups.sh_entsize)) {
                Elf64_Rela rel={};
                memcpy(&rel,file+fixups.sh_offset+j,fixups.sh_entsize);
                if (!rel.r_type) continue;
                if (rel.r_sym>=count || !records[rel.r_sym]) return false;
                uint32 width=rel.r_type==R_X86_64_64?8:4;
                if (rel.r_offset>out.SizeOfRawData || width>out.SizeOfRawData-rel.r_offset)
                    return false;
                uint32 pos=uint32(rel.r_offset);
                if (!claim(uint32(section(i).sh_offset)+pos,width)) return false;
                char *field=body.Buf()+out.PRawData+pos;
                if (fixups.sh_type==SHT_REL) {
                    if (width==8) memcpy(&rel.r_addend,field,8);
                    else rel.r_addend=int32(obj_dword(field));
                }
                uint16 kind;
                switch (rel.r_type) {
                case R_X86_64_64: kind=COFF64_RELOC_ABS64; break;
                case R_X86_64_32: case R_X86_64_32S:
                    if (rel.r_addend < -2147483648ll ||
                        rel.r_addend > (rel.r_type==R_X86_64_32?4294967295ll:2147483647ll))
                        return false;
                    kind=COFF64_RELOC_ABS32;
                    break;
                case R_X86_64_PC32: case R_X86_64_PLT32:
                    // COFF measures REL32 from the end of the displacement.
                    if (rel.r_addend < -2147483652ll || rel.r_addend > 2147483643ll) return false;
                    rel.r_addend+=4;
                    kind=COFF64_RELOC_REL32;
                    break;
                default: return false;
                }
                memcpy(field,&rel.r_addend,width);
                if (!room(10)) return false;
                uint32 target=records[rel.r_sym]-1;
                char raw[10];
                memcpy(raw,&pos,4);
                memcpy(raw+4,&target,4);
                memcpy(raw+8,&kind,2);
                body.Push(raw,10);
                ++used;
            }
            if (used>65535 && !room(10)) return false;
            obj_finish_relocations(body,out,0,used);
            memcpy(body.Buf()+offset,&out,40);
            memcpy(symbols.Buf()+20*m.sectionRecord+4,&out.NRelocations,2);
        }
        return true;
    }

public:
    bool validate(const char *p,uint32 bytes) {
        file=p;
        size=bytes;
        return read(true);
    }
    bool publicNames(CFileBuffer &input,ObjArchiveIndex &out) {
        file=input.Buf();
        size=input.GetDataSize();
        if (!read()) return false;
        for (uint32 i=1;i<count;i++) {
            Elf64_Sym s=symbol(i);
            if ((s.st_bind!=STB_GLOBAL && s.st_bind!=STB_WEAK) ||
                s.st_type==STT_SECTION || s.st_type==STT_FILE || !s.st_shndx) continue;
            // read() validated both the 16-bit selector and the companion
            // table. Defined symbols include SHN_ABS and SHN_COMMON.
            if (!out.add(file+str.sh_offset+s.st_name)) return false;
        }
        return true;
    }

    static bool needed(CFileBuffer &input) {
        uint32 bytes=input.GetDataSize();
        if (bytes<64) return true;
        Elf64_Ehdr eh;
        memcpy(&eh,input.Buf(),64);
        if (!eh.e_shnum || eh.e_shnum>32767 || eh.e_shstrndx==uint16(SHN_XINDEX) ||
            eh.e_shentsize!=64 || eh.e_shoff>bytes || eh.e_shnum>(bytes-eh.e_shoff)/64)
            return true;
        for (uint32 i=1;i<eh.e_shnum;i++) {
            if (obj_dword(input.Buf()+eh.e_shoff+64*i+4)==SHT_SYMTAB_SHNDX) return true;
        }
        return false;
    }
    bool convert(CFileBuffer &input) {
        file=input.Buf();
        size=input.GetDataSize();
        if (!read() || !mapSections() || !sections() || !relocations() || !room(0)) return false;
        uint32 bytes=strings.GetDataSize();
        memcpy(strings.Buf(),&bytes,4);
        uint32 header[14]={0xffff0000,0x86640002};
        memcpy(header+3,uuid,16);
        header[11]=outCount;
        header[12]=body.GetDataSize();
        header[13]=symbols.GetDataSize()/20;
        memcpy(body.Buf(),header,56);
        body.Push(symbols.Buf(),symbols.GetDataSize());
        body.Push(strings.Buf(),bytes);
        body.SetFileType(FILETYPE_COFF);
        body.WordSize=64;
        input<<body;
        return true;
    }
};
