// SPDX-License-Identifier: GPL-3.0-or-later
// K64 adapter for CLibrary. The original reader rewrote the input name
// table on its first pass and treated every 0000:ffff header as an import.
// Parse both passes without changing the bytes used by the next member.

// IMPORT_OBJECT_HEADER and BigObj v2 share the first four bytes. The
// imported DLL entry can differ from the public COFF linker spelling.
struct ObjImport {
    const char *name,*dll,*alias;
    uint32 kind,mode,ordinal,wordSize;

    static bool matches(const char *p,uint32 bytes) {
        return bytes>=8 && obj_dword(p)==0xffff0000 && !obj_word(p+4);
    }
    static bool matches(CFileBuffer &file) {
        return matches(file.Buf(),file.GetDataSize());
    }
    bool read(const char *p,uint32 bytes) {
        if (!matches(p,bytes) || bytes<20 || obj_dword(p+12)!=bytes-20) return false;
        uint32 machine=obj_word(p+6);
        if (machine!=PE_MACHINE_X8664 && machine!=PE_MACHINE_I386) return false;
        wordSize=machine==PE_MACHINE_X8664?64:32;
        ordinal=obj_word(p+16);
        kind=obj_word(p+18)&3;
        mode=obj_word(p+18)>>2;
        if (kind>2 || mode>4 || (!mode && !ordinal)) return false;
        const char *end=p+bytes;
        p+=20;
        auto field=[&]() -> const char * {
            const char *start=p;
            if (p==end || !*p) return nullptr;
            const char *zero=(const char *)memchr(p,0,end-p);
            if (!zero) return nullptr;
            p=zero+1;
            return start;
        };
        if (!(name=field()) || !(dll=field())) return false;
        alias=mode==4?field():nullptr;
        return (mode!=4 || alias) && p==end;
    }
    bool publicNames(ObjArchiveIndex index) {
        // As in LLVM's COFFImportFile, DATA has only an IAT symbol.
        CMemoryBuffer iat;
        iat.Push("__imp_",6);
        iat.PushString(name);
        return index.add(iat.Buf()) && (kind==1 || index.add(name));
    }
    void dump() const {
        printf("\n  Import %s from %s (%s",name,dll,kind==0?"CODE":kind==1?"DATA":"CONST");
        if (mode==0) printf(", ordinal %u",ordinal);
        if (mode==2) printf(", no prefix");
        if (mode==3) printf(", undecorate");
        if (mode==4) printf(", export as %s",alias);
        printf(")");
    }
    bool replace(CFileBuffer &file,const char *to) const {
        if (!strcmp(name,to)) return true;
        // A rename is local to the linker. Reconstruct the *original*
        // entry point for NAME, NOPREFIX and UNDECORATE. Prefer these
        // modes over EXPORTAS when the new spelling still allows it.
        const char *entry=alias;
        uint32 len=alias?strlen(alias):0,encoding=mode;
        if (mode>=1 && mode<=3) {
            entry=name;
            if (mode!=1 && (*entry=='?' || *entry=='@' || *entry=='_')) ++entry;
            const char *end=mode==3?strchr(entry,'@'):nullptr;
            len=end?end-entry:strlen(entry);
            if (!len) return false;
            const char *plain=to+(*to=='?' || *to=='@' || *to=='_');
            if (!strncmp(entry,to,len) && !to[len]) encoding=1;
            else if (!strncmp(entry,plain,len) && !plain[len]) encoding=2;
            else if (!memchr(entry,'@',len) && !strncmp(entry,plain,len) && plain[len]=='@')
                encoding=3;
            else encoding=4;
            if (encoding!=4) entry=nullptr;
        }
        uint64 size=strlen(to)+1+strlen(dll)+1+(entry?len+1:0);
        if (size+20>64*1024*1024) return false;
        CMemoryBuffer body;
        body.PushString(to);
        body.PushString(dll);
        if (entry) { body.Push(entry,len); body.Push("",1); }
        uint32 bytes=body.GetDataSize();
        uint16 flags=kind|(encoding<<2);
        if (encoding==4 && mode!=4 && cmd.Verbose)
            printf("\n  %s requires a linker supporting COFF EXPORTAS",to);
        memcpy(file.Buf()+12,&bytes,4);
        memcpy(file.Buf()+18,&flags,2);
        file.SetDataSize(20);
        file.Push(body.Buf(),bytes);
        return true;
    }
};

// Each short import has one physical name. A CODE or CONST member also
// advertises the thunk, while DATA exports only the IAT spelling. Build
// the complete translation before editing callers earlier in the library.
class ObjImportPlan {
    struct Change {
        uint32 from,to,nextFrom,nextTo;
        bool seen;
    };
    CMemoryBuffer strings;
    CSList<Change> changes;
    uint32 from[256]={},to[256]={};
    static uint32 bucket(const char *s) {
        uint32 h=0;
        while (*s) h=h*33+uint8(*s++);
        return h&255;
    }
    Change *lookup(const char *name,bool result) {
        uint32 i=(result?to:from)[bucket(name)];
        while (i) {
            Change &c=changes[i-1];
            if (!strcmp(name,strings.Buf()+(result?c.to:c.from))) return &c;
            i=result?c.nextTo:c.nextFrom;
        }
        return nullptr;
    }
    bool remember(const char *old,const char *replacement) {
        if (lookup(old,false) || lookup(replacement,true) ||
            strings.GetDataSize()+strlen(old)+strlen(replacement)+2>64*1024*1024)
            return false;
        uint32 &a=from[bucket(old)],&b=to[bucket(replacement)];
        uint32 src=strings.PushString(old),dst=strings.PushString(replacement);
        changes.Push({src,dst,a,b,false});
        a=b=changes.GetNumEntries();
        return true;
    }
    // SymbolChange can return a pointer to its reusable prefix/suffix
    // scratch buffer. Save the first result before evaluating the IAT.
    bool collect(const ObjImport &item) {
        if (cmd.Underscore || cmd.SegmentDot || (cmd.LibraryOptions & CMDL_LIBRARY_ADDMEMBER))
            return false;
        char plain[MAXSYMBOLLENGTH],iat[MAXSYMBOLLENGTH],next[MAXSYMBOLLENGTH];
        if (strlen(item.name)+6>=sizeof(iat)) return false;
        strcpy(iat,"__imp_");
        strcpy(iat+6,item.name);
        const char *p=nullptr;
        int a=cmd.SymbolChange(item.name,&p,SYMT_PUBLIC);
        if (a!=SYMA_NOCHANGE && a!=SYMA_CHANGE_NAME) return false;
        if (a && (!p || !*p || strlen(p)+6>=sizeof(next))) return false;
        strcpy(plain,a?p:item.name);
        int b=cmd.SymbolChange(iat,&p,SYMT_PUBLIC);
        if (b!=SYMA_NOCHANGE && b!=SYMA_CHANGE_NAME) return false;
        if (b) {
            if (!p || strncmp(p,"__imp_",6) || !p[6] || strlen(p)>=sizeof(next) ||
                (a && strcmp(plain,p+6))) return false;
            strcpy(plain,p+6);
        }
        if (!strcmp(plain,item.name)) return true;
        strcpy(next,"__imp_");
        strcpy(next+6,plain);
        return remember(iat,next) && (item.kind==1 || remember(item.name,plain));
    }
public:
    bool active=false;
    bool scan(const char *p,uint32 bytes) {
        ObjImport item;
        if (!item.read(p,bytes)) { err.submit(2500); return false; }
        active=true;
        if (!collect(item)) { err.submit(2508,item.name); return false; }
        return !err.Number();
    }
    bool rewrite(CFileBuffer &file) {
        if (ObjImport::matches(file)) {
            ObjImport item;
            if (!item.read(file.Buf(),file.GetDataSize())) { err.submit(2500); return false; }
            CMemoryBuffer iat;
            iat.Push("__imp_",6);
            iat.PushString(item.name);
            Change *change=lookup(iat.Buf(),false);
            if (change && !item.replace(file,strings.Buf()+change->to+6)) {
                err.submit(2508,item.name);
                return false;
            }
            return true;
        }
        ObjWideElf reader;
        bool ok=reader.renameReferences(file,[&](const char *name,bool external)->const char * {
            if (external) {
                Change *c=lookup(name,false);
                if (c) return strings.Buf()+c->to;
            }
            const char *replacement=nullptr;
            int action=cmd.SymbolChange(name,&replacement,external?SYMT_EXTERNAL:SYMT_PUBLIC);
            if (action==SYMA_NOCHANGE) return name;
            return action==SYMA_CHANGE_NAME?replacement:nullptr;
        });
        if (!ok) err.submit(2508,file.FileName);
        return ok;
    }
    bool check(CMemoryBuffer &names,CSList<SStringEntry> &index) {
        if (!changes.GetNumEntries()) return true;
        for (uint32 i=0;i<index.GetNumEntries();++i) {
            const char *name=names.Buf()+index[i].String;
            Change *c=lookup(name,true);
            if (!c) continue;
            if (c->seen) { err.submit(2509,name); return false; }
            c->seen=true;
        }
        return true;
    }
};

// An import library can have dozens of members with the same DLL name.
// Reject ambiguous extraction before opening even the first output.
class ObjExtractNames {
    struct Node { uint32 next,offset; };
    CSList<Node> nodes;
    CMemoryBuffer strings;
    uint32 buckets[256]={};
    static const char *key(const char *path) {
        while (*path=='/' || (path[0]=='.' && path[1]=='/'))
            path+=*path=='/'?1:2;
        return path;
    }
public:
    bool accept(const char *name) {
        name=key(name);
        if (!*name || !strcasecmp(key(cmd.InputFile),name)) return false;
        uint32 hash=0;
        for (const char *p=name;*p;p++) hash=hash*33+(uint8(*p)|32);
        uint32 &first=buckets[hash&255];
        for (uint32 i=first;i;i=nodes[i-1].next)
            if (!strcasecmp(strings.Buf()+nodes[i-1].offset,name)) return false;
        if (strings.GetDataSize()+strlen(name)+1>64*1024*1024) return false;
        nodes.Push({first,strings.PushString(name)});
        first=nodes.GetNumEntries();
        return true;
    }
};

class ObjArchive {
    enum Kind { object, names, linker, linker64, bsd };
    const char *data;
    uint32 size,offset,longStart,longSize;
    struct Entry {
        uint32 start,bytes;
        Kind kind;
        char label[MAXFILENAMELENGTH+8];
    };

    static bool decimal(const char *s,uint32 len,uint32 &out) {
        uint32 i=0;
        out=0;
        while (i<len && s[i]>='0' && s[i]<='9') {
            unsigned digit=s[i++]-'0';
            if (out>(0xffffffffu-digit)/10) return false;
            out=out*10+digit;
        }
        if (!i) return false;
        for (;i<len;i++) if (s[i]!=' ') return false;
        return true;
    }

    bool next(Entry &e) {
        if (offset>size || size-offset<60) return false;
        const char *h=data+offset;
        e.start=offset+60;
        if (h[58]!='\x60' || h[59]!='\n' || !decimal(h+48,10,e.bytes) ||
            e.bytes>size-e.start) return false;
        offset=e.start+e.bytes;
        if (offset&1) {
            if (offset==size || (data[offset]!='\n' && data[offset]!=0)) return false;
            ++offset;
        }
        uint32 len=16;
        while (len && h[len-1]==' ') --len;
        if (!len) return false;
        if (len==2 && !strncmp(h,"//",2)) {
            if (longStart) return false;
            longStart=e.start;
            longSize=e.bytes;
            e.kind=names;
            return true;
        }
        if (len==1 && *h=='/') { e.kind=linker; return true; }
        if (len==7 && !strncmp(h,"/SYM64/",7)) { e.kind=linker64; return true; }
        const char *p=h;
        if (*h=='/') {
            uint32 idx;
            if (!longStart || !decimal(h+1,len-1,idx) || idx>=longSize) return false;
            p=data+longStart+idx;
            if (idx && p[-1] && p[-1]!='\n') return false;
            len=0;
            while (len<longSize-idx && p[len] && p[len]!='\n') ++len;
            if (len==longSize-idx) return false;
            if (p[len]=='\n') {
                if (!len || p[len-1]!='/') return false;
                --len;
            }
        } else if (len>=3 && !strncmp(h,"#1/",3)) {
            if (!decimal(h+3,len-3,len) || len>=e.bytes) return false;
            p=data+e.start;
            e.start+=len;
            e.bytes-=len;
            while (len && !p[len-1]) --len;
        } else if (p[len-1]=='/') --len;
        if (!len || len>MAXFILENAMELENGTH || memchr(p,0,len)) return false;
        if ((len==9 && !strncmp(p,"__.SYMDEF",9)) ||
            (len==16 && !strncmp(p,"__.SYMDEF SORTED",16)) ||
            (len==12 && !strncmp(p,"__.SYMDEF_64",12)) ||
            (len==19 && !strncmp(p,"__.SYMDEF_64 SORTED",19))) {
            e.kind=bsd;
            return true;
        }
        uint32 base=0;
        for (uint32 i=0;i<len;i++) {
            if (uint8(p[i])<32) return false;
            if (p[i]=='/' || p[i]=='\\' || p[i]==':') base=i+1;
        }
        p+=base;
        len-=base;
        if (!len || (len<=2 && p[0]=='.' && (len==1 || p[1]=='.'))) return false;
        memcpy(e.label,p,len);
        e.label[len]=0;
        e.kind=object;
        return true;
    }

    static bool strings(const char *p,uint32 bytes,uint32 count) {
        while (count--) {
            if (!bytes || !*p) return false;
            const char *end=(const char *)memchr(p,0,bytes);
            if (!end) return false;
            bytes-=uint32(end+1-p);
            p=end+1;
        }
        for (uint32 i=0;i<bytes;i++) if (p[i] && p[i]!='\n') return false;
        return true;
    }

    bool checkIndex(const Entry &e,CSList<uint32> &members,bool second) {
        const char *p=data+e.start;
        uint32 width=e.kind==linker64?8:4;
        if (e.bytes<width) return false;
        if (second) {
            // The second COFF linker member has little-endian member
            // offsets followed by 1-based 16-bit symbol owners.
            uint32 n=obj_dword(p);
            if (n!=members.GetNumEntries() || e.bytes<8 || n>(e.bytes-8)/4) return false;
            for (uint32 i=0;i<n;i++) if (obj_dword(p+4+4*i)!=members[i]) return false;
            uint32 count=obj_dword(p+4+4*n),remain=e.bytes-8-4*n;
            if (count>remain/2) return false;
            p+=8+4*n;
            for (uint32 i=0;i<count;i++) {
                uint32 owner=obj_word(p+2*i);
                if (!owner || owner>n) return false;
            }
            return strings(p+2*count,remain-2*count,count);
        }
        // GNU and first COFF directories use big-endian offsets. Even
        // for /SYM64/, an entry must point inside this K64 file buffer.
        if (width==8 && obj_dword(p)) return false;
        uint32 count=EndianChange(obj_dword(p+width-4));
        if (count>(e.bytes-width)/width) return false;
        p+=width;
        for (uint32 i=0;i<count;i++,p+=width) {
            if (width==8 && obj_dword(p)) return false;
            uint32 at=EndianChange(obj_dword(p+width-4));
            uint32 lo=0,hi=members.GetNumEntries();
            while (lo<hi) {
                uint32 mid=(lo+hi)/2;
                if (members[mid]<at) lo=mid+1;
                else hi=mid;
            }
            if (lo==members.GetNumEntries() || members[lo]!=at) return false;
        }
        return strings(p,e.bytes-width*(count+1),count);
    }

public:
    ObjArchive(CFileBuffer &input) : data(input.Buf()),size(input.GetDataSize()),
        offset(8),longStart(0),longSize(0) {}

    bool plan(ObjImportPlan &imports) {
        Entry e;
        while (offset<size) {
            if (!next(e)) { err.submit(2500); return false; }
            if (e.kind==object && ObjImport::matches(data+e.start,e.bytes) &&
                !imports.scan(data+e.start,e.bytes)) return false;
        }
        return true;
    }

    bool valid() {
        if (size<8 || strncmp(data,"!<arch>\n",8)) return false;
        CSList<uint32> members;
        Entry directories[2],e={};
        uint32 num=0;
        while (offset<size) {
            uint32 at=offset;
            if (!next(e)) return false;
            if (e.kind==object) {
                if (e.bytes<8 || !strncmp(data+e.start,"!<arch>",7)) return false;
                ObjImport item;
                if (ObjImport::matches(data+e.start,e.bytes) &&
                    !item.read(data+e.start,e.bytes)) return false;
                members.Push(at);
            } else if (e.kind==linker || e.kind==linker64) {
                if (num && (num==2 || e.kind!=linker || directories[0].kind!=linker)) return false;
                directories[num++]=e;
            }
        }
        for (uint32 i=0;i<num;i++) if (!checkIndex(directories[i],members,i!=0)) return false;
        return true;
    }

    void headings() {
        Entry e;
        int num=0;
        while (offset<size && next(e) && e.kind!=object) {
            if (e.kind==names)
                printf("\nLongnames header \"//\". Offset 0x%X, size 0x%X",e.start,e.bytes);
            else printf("\nSymbol index %i, \"%s\"",++num,
                        e.kind==linker?"/":e.kind==linker64?"/SYM64/":"__.SYMDEF");
        }
    }

    char *extract(CFileBuffer *dest,uint32 &at,uint32 &number,uint32 &table,uint32 &bytes) {
        static char name[MAXFILENAMELENGTH+8];
        if (!at) return nullptr;
        offset=at;
        if (at!=8) { longStart=table; longSize=bytes; }
        Entry e;
        while (offset<size) {
            if (!next(e)) { err.submit(2500); break; }
            if (e.kind!=object) continue;
            at=offset;
            table=longStart;
            bytes=longSize;
            ++number;
            if (dest) {
                dest->Reset();
                dest->Push(data+e.start,e.bytes);
            }
            strcpy(name,e.label);
            if (cmd.MemberType) CLibrary::StripMemberName(name);
            return name;
        }
        at=0;
        return nullptr;
    }
};

static bool obj_big_member(CFileBuffer &member) {
    return member.GetDataSize()>=56 && obj_dword(member.Buf())==0xffff0000 &&
           obj_dword(member.Buf()+4)==0x86640002;
}

static bool obj_member_names(CFileBuffer &member,ObjArchiveIndex index) {
    if (ObjImport::matches(member)) {
        ObjImport item;
        if (!item.read(member.Buf(),member.GetDataSize()) || !item.publicNames(index))
            err.submit(2500);
        else if (cmd.DumpOptions) item.dump();
        return true;
    }
    if (member.WordSize!=64) return false;
    int type=member.GetFileType();
    if (type==FILETYPE_ELF && ObjWideCoff::needed(member)) {
        ObjWideCoff reader;
        if (!reader.publicNames(member,index)) err.submit(2500);
        return true;
    }
    if (type==FILETYPE_COFF && (obj_big_member(member) ||
        obj_wide_input(member.Buf(),member.GetDataSize()))) {
        ObjWideElf reader;
        if (!reader.publicNames(member,index)) err.submit(2500);
        return true;
    }
    return false;
}

static bool obj_special_dump(CFileBuffer &file) {
    CMemoryBuffer strings;
    CSList<SStringEntry> names;
    if (!obj_member_names(file,{strings,names,0})) return false;
    for (uint32 i=0;i<names.GetNumEntries();i++)
        printf("\n   %s",strings.Buf()+names[i].String);
    return true;
}
