// SPDX-License-Identifier: GPL-3.0-or-later
// The original COF2COF pass has a signed 16-bit section field and
// COF2ELF allocates one buffer per section. Keep the original option,
// diagnostic and file handling, but use full-width maps and contiguous
// payloads when either index space can overflow.
static uint16 obj_word(const char *p) {
    uint16 v;
    memcpy(&v,p,2);
    return v;
}

static bool obj_wide_input(const char *file,uint32 bytes) {
    if (bytes<20) return false;
    uint32 n;
    if (obj_dword(file)==0xffff0000 && obj_word(file+4)>=2 && bytes>=56)
        n=obj_dword(file+44);
    else if (obj_word(file)==PE_MACHINE_X8664 && !obj_word(file+16) &&
             !(obj_word(file+18)&PE_F_EXEC))
        n=obj_word(file+2);
    else return false;
    // A relocation section for each data section can cross SHN_LORESERVE
    // even before the signed COFF limit. Preserve ordinary dump handling.
    return n>32767 || (cmd.OutputType==FILETYPE_ELF && 5ull+2ull*n>=0xff00);
}

// CLibrary owns the final string tables and both Windows linker members.
// Supply it with offsets, never pointers into the temporary member buffer.
struct ObjArchiveIndex {
    CMemoryBuffer &names;
    CSList<SStringEntry> &entries;
    uint32 member;
    bool add(const char *name) {
        if (!name || !*name ||
            uint64(names.GetDataSize())+strlen(name)+1+4ull*entries.GetNumEntries()>64*1024*1024)
            return false;
        SStringEntry entry={names.PushString(name),member};
        entries.Push(entry);
        return true;
    }
};

// Both directions validate the input layout before writing a new file.
class ObjWideInput {
protected:
    uint32 size;
    CArrayBuf<uint8> ranges;
    static constexpr uint8 uuid[]={0xc7,0xa1,0xba,0xd1,0xee,0xba,0xa9,0x4b,
                                  0xaf,0x20,0xfa,0xf6,0x6a,0xa4,0xdc,0xb8};
    // A byte may belong to only one physical region of an object.
    bool claim(uint32 offset,uint32 bytes) {
        if (!bytes) return true;
        if (offset>size || bytes>size-offset) return false;
        while (bytes) {
            uint32 bits=8-(offset&7);
            if (bits>bytes) bits=bytes;
            uint8 mask=((1u<<bits)-1)<<(offset&7);
            if (ranges[offset/8]&mask) return false;
            ranges[offset/8]|=mask;
            offset+=bits;
            bytes-=bits;
        }
        return true;
    }
};

class ObjWideElf : private ObjWideInput {
    enum : uint32 { limit=64*1024*1024, reserved=0xff00, global=0x80000000,
                    groupFlag=0x200, symtab=1, shstrtab=2, strtab=3 };
    struct Mapping {
        uint32 section,reloc,count,relSection;
        uint32 parent,group,signature,first,next,selection;
    };
    CArrayBuf<Mapping> slots;
    CArrayBuf<uint32> syms;
    CMemoryBuffer headers,labels,strings,locals,globals,localIndex,globalIndex;
    CFileBuffer body;
    const char *file,*names,*table;
    uint32 n,count,width,head,nameBytes;
    bool high;
    static_assert(sizeof(Elf64_Shdr)==64 && sizeof(Elf64_Sym)==24 &&
                  sizeof(Elf64_Rela)==24 && sizeof(SCOFF_SectionHeader)==40,"record layout");

    Elf64_Shdr &header(uint32 i) {
        return headers.Get<Elf64_Shdr>(64*i);
    }
    bool addHeader(const char *name,uint32 type,uint32 alignment,uint32 &index) {
        if (headers.GetDataSize()>limit-64 || !name || !*name ||
            strlen(name)>=limit-labels.GetDataSize()) return false;
        Elf64_Shdr s={};
        s.sh_name=labels.PushString(name);
        s.sh_type=type;
        s.sh_addralign=alignment;
        index=headers.Push(&s,64)/64;
        return true;
    }
    bool room(uint32 bytes,uint32 alignment) {
        uint64 offset=(uint64(body.GetDataSize())+alignment-1)&~uint64(alignment-1);
        if (offset+bytes+headers.GetDataSize()>limit) return false;
        body.Align(alignment);
        return true;
    }
    const char *nameOf(const char *field,bool section,char *buf) const {
        uint32 offset=0;
        if (section && *field=='/') {
            // Decimal offsets use /nnnnnnn. LLVM also emits // followed
            // by six base64 digits when the offset exceeds seven digits.
            if (field[1]=='/') {
                const char *alphabet="ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789+/";
                for (unsigned i=2;i<8;i++) {
                    const char *p=strchr(alphabet,field[i]);
                    if (!field[i] || !p || offset>0x3ffffff) return nullptr;
                    offset=offset*64+uint32(p-alphabet);
                }
            } else {
                for (unsigned i=1;i<8 && field[i];i++) {
                    if (field[i]<'0' || field[i]>'9') return nullptr;
                    offset=offset*10+field[i]-'0';
                }
            }
        } else if (!section && !obj_dword(field)) {
            offset=obj_dword(field+4);
        } else {
            memcpy(buf,field,8);
            buf[8]=0;
            return *buf?buf:nullptr;
        }
        if (offset<4 || offset>=nameBytes || !names[offset]) return nullptr;
        return names+offset;
    }
    int32 sectionOf(const char *s) const {
        uint32 k=width==20?obj_dword(s+12):obj_word(s+12);
        if (width==18 && k>=0xfffe) return int16(k);
        return int32(k);
    }
    bool read() {
        if (size<20) return false;
        bool big=obj_dword(file)==0xffff0000;
        head=big?56:20;
        if (size<head) return false;
        width=big?20:18;
        n=big?obj_dword(file+44):obj_word(file+2);
        if (size>limit || !n || n>(size-head)/40) return false;
        if (big) {
            if (obj_word(file+4)!=2 || obj_word(file+6)!=PE_MACHINE_X8664) return false;
            for (uint32 i=0;i<16;i++) if (uint8(file[12+i])!=uuid[i]) return false;
            for (uint32 i=28;i<44;i++) if (file[i]) return false;
        } else if (n>0xfeff) return false;
        uint32 offset=obj_dword(file+(big?48:8));
        count=obj_dword(file+(big?52:12));
        uint32 end=head+40*n;
        if (offset>size || count>(size-offset)/width || (!offset && count)) return false;
        table=file+offset;
        names=table+count*width;
        nameBytes=0;
        if (offset) {
            if (offset<end || size-offset-count*width<4) return false;
            nameBytes=obj_dword(names);
            if (nameBytes<4 || nameBytes>size-offset-count*width ||
                (nameBytes>4 && names[nameBytes-1])) return false;
        }
        ranges.SetNum((size+7)/8);
        if (!claim(0,end) || !claim(offset,count*width+nameBytes)) return false;
        syms.SetNum(count);
        slots.SetNum(n+1);
        for (uint32 i=0;i<count;) {
            const char *s=table+i*width;
            uint32 aux=uint8(s[width-1]),kind=uint8(s[width-2]);
            int32 sec=sectionOf(s);
            if (aux>=count-i || sec<-2 || sec>int32(n)) return false;
            syms[i]=~0u;  // primary entry, not yet assigned
            if (sec>0 && kind==COFF_CLASS_EXTERNAL && !slots[sec].signature)
                slots[sec].signature=i+1;
            if (sec>0 && kind==COFF_CLASS_STATIC && aux) {
                if (aux!=1) return false;
                const char *a=s+width;
                uint32 choice=uint8(a[14]);
                Mapping &m=slots[sec];
                if (m.selection) return false;
                m.selection=choice;
                if (choice==5) {
                    uint32 k=obj_word(a+12);
                    if (big) k|=uint32(obj_word(a+16))<<16;
                    if (!k || k>n || k==uint32(sec)) return false;
                    m.parent=k;
                } else if (choice==2) m.parent=sec;
            }
            i+=1+aux;
        }
        return true;
    }

    bool segments() {
        // Group headers have to precede their members. Keep an intrusive
        // list so associative COMDATs cost one pass, even for many groups.
        for (uint32 i=n;i;i--) {
            Mapping &m=slots[i];
            if (m.selection!=5) continue;
            Mapping &parent=slots[m.parent];
            if (parent.selection==5) return false;
            parent.parent=m.parent;
            m.next=parent.first;
            parent.first=i;
        }
        for (uint32 i=1;i<=n;i++) {
            Mapping &m=slots[i];
            if (m.parent==i && !addHeader(".group",SHT_GROUP,4,m.group)) return false;
        }
        for (uint32 i=1;i<=n;i++) {
            const char *raw=file+head+40*(i-1);
            SCOFF_SectionHeader s;
            memcpy(&s,raw,40);
            Mapping &m=slots[i];
            uint32 bytes=s.SizeOfRawData,flags=s.Flags;
            bool bss=flags & PE_SCN_CNT_UNINIT_DATA;
            if ((!bss && bytes && !s.PRawData) ||
                (s.PRawData && !claim(s.PRawData,bytes)) ||
                !claim(obj_dword(raw+28),6*obj_word(raw+34))) return false;
            if (s.NRelocations || (flags&PE_SCN_LNK_NRELOC_OVFL)) {
                m.count=obj_relocations(file,size,&s,m.reloc);
                uint32 marker=(flags&PE_SCN_LNK_NRELOC_OVFL)?1:0;
                if (!m.count || !claim(s.PRelocations,(m.count+marker)*10)) return false;
            }
            char buf[9];
            const char *name=nameOf(raw,true,buf),*replacement;
            if (!name) return false;
            if (cmd.DebugInfo==CMDL_DEBUG_STRIP &&
                (!strnicmp(name,".debug",6) || !strnicmp(name,"debug",5))) {
                cmd.CountDebugRemoved();
                continue;
            }
            if (cmd.ExeptionInfo==CMDL_EXCEPTION_STRIP &&
                ((flags&(PE_SCN_LNK_INFO|PE_SCN_LNK_REMOVE)) || !strnicmp(name,".pdata",6) ||
                 !strnicmp(name,".xdata",6) || !strnicmp(name,".drectve",8))) {
                cmd.CountExceptionRemoved();
                continue;
            }
            // Reject selection policies that cannot be represented by
            // ELF GRP_COMDAT instead of quietly choosing another policy.
            if (m.selection>2 && m.selection!=5) return false;
            int action=cmd.SymbolChange(name,&replacement,SYMT_SECTION);
            if (action==SYMA_CHANGE_NAME) name=replacement;
            else if (action!=SYMA_NOCHANGE) return false;
            uint32 a=(flags&PE_SCN_ALIGN_MASK)/PE_SCN_ALIGN_1;
            if (a==15) return false;
            a=a?1u<<(a-1):1;
            if (!addHeader(name,bss?SHT_NOBITS:SHT_PROGBITS,a,m.section) ||
                !room(bss?0:bytes,a)) return false;
            Elf64_Shdr &h=header(m.section);
            h.sh_flags=SHF_ALLOC;
            if (flags&PE_SCN_MEM_WRITE) h.sh_flags|=SHF_WRITE;
            if (flags&PE_SCN_MEM_EXECUTE) h.sh_flags|=SHF_EXECINSTR;
            if (m.parent) h.sh_flags|=groupFlag;
            h.sh_offset=body.GetDataSize();
            h.sh_size=bss && s.VirtualSize>bytes?s.VirtualSize:bytes;
            if (h.sh_size>limit) return false;
            if (!bss && bytes) body.Push(file+s.PRawData,bytes);
        }
        return true;
    }

    uint32 symbolNumber(uint32 k) {
        uint32 v=syms[k];
        if (v==~0u) return 0;
        return v&global?(v&~global)+locals.GetDataSize()/24:v;
    }
    bool pushSymbol(Elf64_Sym &s,uint32 section,const char *name,uint32 &index) {
        if (name && *name) {
            if (strlen(name)>=limit-strings.GetDataSize()) return false;
            s.st_name=strings.PushString(name);
        }
        if (section>=reserved) {
            high=true;
            s.st_shndx=uint16(SHN_XINDEX);
        } else if (section) s.st_shndx=uint16(section);
        bool local=s.st_bind==STB_LOCAL;
        CMemoryBuffer &dest=local?locals:globals;
        CMemoryBuffer &indices=local?localIndex:globalIndex;
        if (dest.GetDataSize()>limit-24) return false;
        index=dest.Push(&s,24)/24 | (local?0:global);
        uint32 extra=section>=reserved?section:0;
        indices.Push(&extra,4);
        return true;
    }
    bool symbols() {
        strings.PushString("");
        locals.Push(nullptr,24);
        localIndex.Push(nullptr,4);
        for (uint32 i=0;i<count;) {
            uint32 k=i;
            const char *s=table+width*i;
            uint32 aux=uint8(s[width-1]),kind=uint8(s[width-2]);
            i+=1+aux;
            int32 sec=sectionOf(s);
            if ((sec>0 && !slots[sec].section) || sec==-2 || kind==COFF_CLASS_FILE ||
                kind==COFF_CLASS_FUNCTION) continue;
            char buf[9];
            const char *name=nameOf(s,false,buf),*replacement;
            if (!name) return false;
            Elf64_Sym sym={};
            sym.st_value=obj_dword(s+8);
            bool weak=kind==COFF_CLASS_WEAK_EXTERNAL || kind==127;
            if (weak && !sec && aux) {
                // A defined fallback has an ELF representation as a weak
                // alias at the same address. Other searches require COFF.
                uint32 tag=obj_dword(s+width);
                if (aux!=1 || tag>=count || !syms[tag] || tag==k ||
                    obj_dword(s+width+4)!=3) return false;
                const char *target=table+tag*width;
                sec=sectionOf(target);
                if (sec<=0 || !slots[sec].section) return false;
                sym.st_value=obj_dword(target+8);
            }
            uint32 section=sec>0?slots[sec].section:0;
            if (sec==-1) sym.st_shndx=uint16(SHN_ABS);
            if (kind==COFF_CLASS_STATIC && aux) {
                if (!section) return false;
                sym.st_type=STT_SECTION;
                name=nullptr;
            } else {
                bool external=kind==COFF_CLASS_EXTERNAL || weak;
                sym.st_bind=weak?STB_WEAK:external?STB_GLOBAL:STB_LOCAL;
                if (!sec && sym.st_value) {
                    sym.st_shndx=uint16(SHN_COMMON);
                    sym.st_size=sym.st_value;
                    sym.st_value=1;
                    while (sym.st_value<16 && sym.st_value<sym.st_size) sym.st_value*=2;
                    sym.st_type=STT_OBJECT;
                } else if (obj_word(s+(width==20?16:14))==COFF_TYPE_FUNCTION)
                    sym.st_type=STT_FUNC;
                else if (section && !(header(section).sh_flags&SHF_EXECINSTR))
                    sym.st_type=STT_OBJECT;
                int type=external?(sec?SYMT_PUBLIC:SYMT_EXTERNAL):SYMT_LOCAL;
                int action=cmd.SymbolChange(name,&replacement,type);
                if (action==SYMA_CHANGE_NAME) name=replacement;
                else if (action==SYMA_MAKE_WEAK) sym.st_bind=STB_WEAK;
                else if (action==SYMA_MAKE_LOCAL && sec) sym.st_bind=STB_LOCAL;
                else if (action==SYMA_ALIAS && section && replacement) {
                    uint32 unused;
                    if (!pushSymbol(sym,section,replacement,unused)) return false;
                } else if (action!=SYMA_NOCHANGE) return false;
            }
            if (!pushSymbol(sym,section,name,syms[k])) return false;
        }
        return true;
    }

    bool relocations() {
        // All physical regions were checked in segments(). Reuse the
        // bitmap to reject two fixups writing overlapping inline fields.
        ranges.SetZero();
        for (uint32 i=1;i<=n;i++) {
            Mapping &m=slots[i];
            if (!m.section || !m.count) continue;
            Elf64_Shdr target=header(m.section);
            uint32 source=obj_dword(file+head+40*(i-1)+20);
            if (target.sh_type==SHT_NOBITS) return false;
            Elf64_Shdr rel={};
            rel.sh_type=SHT_RELA;
            rel.sh_link=symtab;
            rel.sh_info=m.section;
            rel.sh_addralign=8;
            rel.sh_entsize=24;
            rel.sh_flags=SHF_INFO_LINK | (m.parent?groupFlag:0);
            if (!room(0,8)) return false;
            rel.sh_offset=body.GetDataSize();
            for (uint32 j=0;j<m.count;j++) {
                const char *r=file+m.reloc+j*10;
                uint32 pos=obj_dword(r),k=obj_dword(r+4),type=obj_word(r+8);
                if (type==COFF64_RELOC_ABS) continue;
                Elf64_Rela entry={};
                entry.r_offset=pos;
                if (k>=count || !(entry.r_sym=symbolNumber(k))) return false;
                uint32 bytes=type==COFF64_RELOC_ABS64?8:4;
                if (uint64(pos)+bytes>target.sh_size || !claim(source+pos,bytes)) return false;
                char *field=body.Buf()+target.sh_offset+pos;
                if (type==COFF64_RELOC_ABS64) {
                    entry.r_type=R_X86_64_64;
                    memcpy(&entry.r_addend,field,8);
                } else {
                    entry.r_addend=int32(obj_dword(field));
                    if (type==COFF64_RELOC_ABS32) entry.r_type=R_X86_64_32S;
                    else if (type==COFF64_RELOC_IMGREL && cmd.ImageBase) {
                        entry.r_type=R_X86_64_32S;
                        entry.r_addend-=cmd.ImageBase;
                    } else if (type>=COFF64_RELOC_REL32 && type<=COFF64_RELOC_REL32_5) {
                        entry.r_type=R_X86_64_PC32;
                        entry.r_addend-=4+type-COFF64_RELOC_REL32;
                    } else return false;
                }
                memset(field,0,bytes);
                if (!room(24,1)) return false;
                body.Push(&entry,24);
            }
            rel.sh_size=body.GetDataSize()-rel.sh_offset;
            if (!rel.sh_size) continue;
            uint32 len=strlen(labels.Buf()+target.sh_name)+1;
            if (labels.GetDataSize()+5+len>limit || headers.GetDataSize()>limit-64) return false;
            rel.sh_name=labels.Push(".rela",5);
            labels.Push(labels.Buf()+target.sh_name,len);
            m.relSection=headers.Push(&rel,64)/64;
        }
        return true;
    }

    bool groups() {
        for (uint32 i=1;i<=n;i++) {
            Mapping &m=slots[i];
            if (!m.group) continue;
            if (!m.section || !m.signature || !room(4,4)) return false;
            Elf64_Shdr &g=header(m.group);
            g.sh_link=symtab;
            g.sh_info=symbolNumber(m.signature-1);
            if (!g.sh_info) return false;
            g.sh_entsize=4;
            g.sh_offset=body.GetDataSize();
            uint32 flags=m.selection==1?0:GRP_COMDAT;
            body.Push(&flags,4);
            for (uint32 j=i;j;j=j==i?m.first:slots[j].next) {
                Mapping &part=slots[j];
                if (!part.section) continue;
                if (!room(part.relSection?8:4,1)) return false;
                body.Push(&part.section,4);
                if (part.relSection) body.Push(&part.relSection,4);
            }
            g.sh_size=body.GetDataSize()-g.sh_offset;
        }
        return true;
    }

    bool emit(uint32 i,CMemoryBuffer &a,CMemoryBuffer *b=nullptr) {
        Elf64_Shdr &s=header(i);
        s.sh_size=a.GetDataSize()+(b?b->GetDataSize():0);
        if (!room(uint32(s.sh_size),uint32(s.sh_addralign))) return false;
        s.sh_offset=body.GetDataSize();
        body.Push(a.Buf(),a.GetDataSize());
        if (b) body.Push(b->Buf(),b->GetDataSize());
        return true;
    }

public:
    bool validate(const char *p,uint32 bytes) {
        file=p;
        size=bytes;
        return read();
    }
    // Mixed import libraries can contain callers of the short members.
    // Change only symbol spellings, keeping the original section, auxiliary
    // and relocation indices. Old string offsets may be shared by sections.
    template<class Rename> bool renameReferences(CFileBuffer &input,Rename rename) {
        file=input.Buf();
        size=input.GetDataSize();
        if (size<20 || input.WordSize!=64 ||
            (obj_word(file)!=PE_MACHINE_X8664 && obj_dword(file)!=0xffff0000) ||
            !read()) return false;
        CMemoryBuffer more;
        for (uint32 i=0;i<count;) {
            const char *s=table+i*width;
            uint32 aux=uint8(s[width-1]),kind=uint8(s[width-2]);
            i+=1+aux;
            if (kind!=COFF_CLASS_EXTERNAL && kind!=COFF_CLASS_WEAK_EXTERNAL) continue;
            char buf[9];
            const char *name=nameOf(s,false,buf);
            if (!name) return false;
            const char *to=rename(name,sectionOf(s)==0 && !obj_dword(s+8));
            if (!to || !*to) return false;
            if (!strcmp(name,to)) continue;
            char *field=input.Buf()+(s-file);
            memset(field,0,8);
            if (strlen(to)<=8) memcpy(field,to,strlen(to));
            else {
                // Extending a nonterminal string table could overwrite
                // live section contents. Refuse that layout before write.
                if (names+nameBytes!=file+size ||
                    size+more.GetDataSize()+strlen(to)+1>limit) return false;
                uint32 at=nameBytes+more.PushString(to);
                memcpy(field+4,&at,4);
            }
        }
        if (more.GetDataSize()) {
            uint32 total=nameBytes+more.GetDataSize();
            memcpy(input.Buf()+(names-file),&total,4);
            input.Push(more.Buf(),more.GetDataSize());
        }
        return true;
    }

    bool publicNames(CFileBuffer &input,ObjArchiveIndex &out) {
        size=input.GetDataSize();
        file=input.Buf();
        if (!read()) return false;
        for (uint32 i=0;i<count;) {
            const char *s=table+i*width;
            uint32 aux=uint8(s[width-1]),kind=uint8(s[width-2]);
            int32 section=sectionOf(s);
            bool defined=section>0 || section==-1 || (!section && obj_dword(s+8));
            if (kind==COFF_CLASS_WEAK_EXTERNAL && !section && aux) {
                uint32 tag=obj_dword(s+width);
                if (aux!=1 || tag>=count || !syms[tag] || tag==i) return false;
                defined=obj_dword(s+width+4)==3 && sectionOf(table+tag*width)>0;
            }
            if (defined && (kind==COFF_CLASS_EXTERNAL || kind==COFF_CLASS_WEAK_EXTERNAL)) {
                char buf[9];
                if (!out.add(nameOf(s,false,buf))) return false;
            }
            i+=1+aux;
        }
        return true;
    }

    bool convert(CFileBuffer &input) {
        size=input.GetDataSize();
        file=input.Buf();
        high=false;
        if (!read()) return false;
        body.Push(nullptr,64);
        headers.Push(nullptr,64);
        labels.PushString("");
        uint32 index;
        if (!addHeader(".symtab",SHT_SYMTAB,8,index) ||
            !addHeader(".shstrtab",SHT_STRTAB,1,index) ||
            !addHeader(".strtab",SHT_STRTAB,1,index) ||
            !segments() || !symbols() || !relocations() || !groups()) return false;
        if (high) {
            if (!addHeader(".symtab_shndx",SHT_SYMTAB_SHNDX,4,index)) return false;
            header(index).sh_link=symtab;
            header(index).sh_entsize=4;
            if (!emit(index,localIndex,&globalIndex)) return false;
        }
        header(symtab).sh_entsize=24;
        header(symtab).sh_info=locals.GetDataSize()/24;
        header(symtab).sh_link=strtab;
        if (!emit(symtab,locals,&globals) || !emit(strtab,strings) ||
            !emit(shstrtab,labels) || !room(0,8)) return false;
        Elf64_Ehdr eh={};
        memcpy(eh.e_ident,"\177ELF\2\1\1",7);
        eh.e_type=ET_REL;
        eh.e_machine=EM_X86_64;
        eh.e_version=EV_CURRENT;
        eh.e_ehsize=eh.e_shentsize=64;
        eh.e_shstrndx=shstrtab;
        eh.e_shoff=body.GetDataSize();
        uint32 total=headers.GetDataSize()/64;
        if (total>=reserved) header(0).sh_size=total;
        else eh.e_shnum=uint16(total);
        body.Push(headers.Buf(),headers.GetDataSize());
        memcpy(body.Buf(),&eh,sizeof(eh));
        body.SetFileType(FILETYPE_ELF);
        body.WordSize=64;
        input<<body;
        return true;
    }
};
