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

// Use the same relative member names as ar P, objcopy and Clink. Keep
// exact spelling for symbol selection, including spaces and "./".
static bool obj_member_name(const char *name,uint32 n,bool thin=false) {
    if (!n || n>255 || name[n-1]=='/') return false;
    for (uint32 i=thin && name[0]=='/';i<n;) {
        uint32 begin=i;
        while (i<n && name[i]!='/') {
            if (uint8(name[i])<32 || name[i]==127 || name[i]=='\\' || name[i]==':') return false;
            i++;
        }
        if (i==begin || name[i-1]==' ') return false;
        if (name[i-1]=='.' && !(i<n && (i==begin+1 ||
            (thin && i==begin+2 && name[begin]=='.')))) return false;
        i++;
    }
    return true;
}
static const char *obj_leaf(const char *name) {
    const char *leaf=name;
    for (const char *p=name;*p;p++) if (*p=='/') leaf=p+1;
    return leaf;
}
static const char *obj_member_extension(const char *name,int format) {
    static char result[256];
    if (!obj_member_name(name,strlen(name))) { err.submit(2510,name); return name; }
    const char *leaf=obj_leaf(name), *stemEnd=leaf+strlen(leaf);
    // A leading dot or a dot in a directory does not start a suffix.
    for (const char *p=leaf+1;*p;p++) {
        if (*p=='.') stemEnd=p;
    }
    const char *ext=format==FILETYPE_COFF?".obj":".o";
    size_t length=stemEnd-name;
    if (length+strlen(ext)>=sizeof result) {
        err.submit(2510,name);
        return name;
    }
    memcpy(result,name,length);
    strcpy(result+length,ext);
    return result;
}
// Match the complete stored name, but never let a directory supplied
// by the archive redirect an extraction. Only -lx:name:target chooses
// a different destination. Use this for both preflight and the write.
static const char *obj_extract_target(const char *name) {
    const char *target=cmd.ExtractTarget(name);
    return target==name ? obj_leaf(name) : target;
}

// An import library can have dozens of members with the same DLL name.
// Reject ambiguous extraction before opening even the first output.
class ObjExtractNames {
    struct Node { uint32 next,offset; };
    CSList<Node> nodes;
    CMemoryBuffer strings;
    uint32 buckets[256]={};
public:
    static bool key(const char *path,char *out) {
        static char cwd[4096];
        if (path[0]=='0' && path[1]==':') path+=2;
        uint32 n=0;
        if (*path!='/') {
            if (!*cwd && OS(10,75,cwd,sizeof cwd,0)<0) return false;
            n=strlen(cwd);
            if (n && cwd[n-1]=='/') n--;
            memcpy(out,cwd,n);
        }
        while (*path) {
            if (*path=='/') { path++; continue; }
            const char *p=path;
            while (*path && *path!='/') path++;
            uint32 len=path-p;
            if (len==1 && *p=='.') continue;
            if (len==2 && p[0]=='.' && p[1]=='.') {
                if (!n) return false;
                while (n && out[--n]!='/') {}
            } else {
                if (n+1+len>=4096 || !obj_member_name(p,len)) return false;
                out[n++]='/';
                memcpy(out+n,p,len);
                n+=len;
            }
        }
        out[n]=0;
        return n!=0;
    }
    uint32 intern(const char *name) {
        uint32 hash=0;
        for (const char *p=name;*p;p++) hash=hash*33+(uint8(*p)|32);
        uint32 &first=buckets[hash&255];
        for (uint32 i=first;i;i=nodes[i-1].next)
            if (!strcasecmp(strings.Buf()+nodes[i-1].offset,name)) return i;
        if (strings.GetDataSize()+strlen(name)+1>64*1024*1024) return 0;
        nodes.Push({first,strings.PushString(name)});
        first=nodes.GetNumEntries();
        return first;
    }
    const char *get(uint32 i) {
        return strings.Buf()+nodes[i-1].offset;
    }
    bool accept(const char *target) {
        static char source[4096],name[4096];
        if (!key(target,name) || !key(cmd.InputFile,source) || !strcasecmp(source,name)) return false;
        uint32 before=nodes.GetNumEntries();
        return intern(name)>before;
    }
};

extern "C" long load_bounded(const char *,char *,long);

class ObjArchive {
    enum Kind { object, names, linker, linker64, bsd, bsd64 };
    const char *data;
    uint32 size,offset,longStart,longSize;
    bool thin;
    struct Entry {
        uint32 start,bytes,header,origin,nextRef;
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

    bool nameTable() {
        const char *p=data+longStart;
        char end='\n';
        for (uint32 i=0;i<longSize && p[i]!='\n';i++)
            if (!p[i]) { end=0; break; }
        if (thin && !end) return false;
        for (uint32 i=0;i<longSize;) {
            // Some writers include a final alignment byte in //.
            if (i+1==longSize && (p[i]==end || p[i]=='\n')) { longSize=i; break; }
            uint32 start=i;
            while (i<longSize && p[i]!=end) i++;
            if (i==longSize || i==start || (end && p[i-1]!='/') ||
                !obj_member_name(p+start,i-start-(end!=0),thin)) return false;
            i++;
        }
        return true;
    }

    bool next(Entry &e) {
        if (offset>size || size-offset<60) return false;
        const char *h=data+offset;
        e.header=offset;
        e.origin=0;
        e.start=offset+60;
        if (h[58]!='\x60' || h[59]!='\n') return false;
        bool proxy=thin && h[0]=='/' && h[1]>='0' && h[1]<='9';
        if (proxy) {
            // The recorded size may predate an object rebuild. Only a
            // header is present, even when the recorded size is odd.
            uint32 i=48;
            while (i<58 && h[i]>='0' && h[i]<='9') i++;
            if (i==48) return false;
            while (i<58) if (h[i++]!=' ') return false;
            e.bytes=0;
        } else if (!decimal(h+48,10,e.bytes) || e.bytes>size-e.start) return false;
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
            return nameTable();
        }
        if (len==1 && *h=='/') { e.kind=linker; return true; }
        if (len==7 && !strncmp(h,"/SYM64/",7)) { e.kind=linker64; return true; }
        if (thin && !proxy) return false;
        const char *p=h;
        if (*h=='/') {
            uint32 idx,sep=1;
            while (sep<len && h[sep]>='0' && h[sep]<='9') sep++;
            if (sep<len && (!proxy || h[sep]!=':' ||
                !decimal(h+sep+1,len-sep-1,e.origin) || e.origin<8 || (e.origin&1))) return false;
            if (!longStart || !decimal(h+1,sep-1,idx) || idx>=longSize) return false;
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
        if (!obj_member_name(p,len,thin)) return false;
        if (*h!='/' && ((len==9 && !strncmp(p,"__.SYMDEF",9)) ||
            (len==16 && !strncmp(p,"__.SYMDEF SORTED",16)) ||
            (len==12 && !strncmp(p,"__.SYMDEF_64",12)) ||
            (len==19 && !strncmp(p,"__.SYMDEF_64 SORTED",19)))) {
            e.kind=len==12 || len==19 ? bsd64 : bsd;
            return true;
        }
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

    static bool owner(CSList<uint32> &members,uint32 at) {
        uint32 lo=0,hi=members.GetNumEntries();
        while (lo<hi) {
            uint32 mid=(lo+hi)/2;
            if (members[mid]<at) lo=mid+1;
            else hi=mid;
        }
        return lo<members.GetNumEntries() && members[lo]==at;
    }

    // BSD ranlib pairs hold a string-table position and a member
    // header offset. Accept either writer byte order, including 64-bit
    // entries, but never discard a nonzero high half.
    bool bsdIndex(const Entry &e,CSList<uint32> &members,bool little) {
        const char *p=data+e.start;
        uint32 w=e.kind==bsd64?8:4;
        auto word=[&](const char *q)->uint32 {
            if (little) return w==8 && obj_dword(q+4)?~0u:obj_dword(q);
            return w==8 && obj_dword(q)?~0u:EndianChange(obj_dword(q+w-4));
        };
        if (e.bytes<2*w) return false;
        uint32 bytes=word(p);
        if (bytes>e.bytes-2*w || bytes%(2*w)) return false;
        uint32 len=word(p+w+bytes),space=e.bytes-2*w-bytes;
        const char *table=p+2*w+bytes;
        if (len>space || space-len>7 || (len && table[len-1])) return false;
        for (uint32 i=len;i<space;i++) if (table[i]) return false;
        for (uint32 i=0;i<bytes;i+=2*w) {
            uint32 at=word(p+w+i);
            if (at>=len || !table[at] || (at && table[at-1]) ||
                !owner(members,word(p+2*w+i))) return false;
        }
        return true;
    }

    bool checkIndex(const Entry &e,CSList<uint32> &members,bool second) {
        if (e.kind==bsd || e.kind==bsd64)
            return bsdIndex(e,members,true) || bsdIndex(e,members,false);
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
            if (!owner(members,at)) return false;
        }
        return strings(p,e.bytes-width*(count+1),count);
    }

public:
    ObjArchive(const char *p,uint32 n) : data(p),size(n),offset(8),longStart(0),longSize(0),
        thin(n>=8 && !strncmp(p,"!<thin>\n",8)) {}
    ObjArchive(CFileBuffer &input) : ObjArchive(input.Buf(),input.GetDataSize()) {}

    bool plan(ObjImportPlan &imports) {
        Entry e;
        while (offset<size) {
            if (!next(e)) { err.submit(2500); return false; }
            if (e.kind==object && ObjImport::matches(data+e.start,e.bytes) &&
                !imports.scan(data+e.start,e.bytes)) return false;
        }
        return true;
    }

    bool valid(CSList<Entry> *entries=nullptr) {
        if (size<8 || (!thin && strncmp(data,"!<arch>\n",8))) return false;
        CSList<uint32> members;
        Entry directories[2],e={};
        uint32 num=0;
        while (offset<size) {
            uint32 at=offset;
            if (!next(e)) return false;
            if (e.kind==object) {
                if (!thin) {
                    if (e.bytes<8 || !strncmp(data+e.start,"!<arch>",7) ||
                        !strncmp(data+e.start,"!<thin>",7)) return false;
                    ObjImport item;
                    if (ObjImport::matches(data+e.start,e.bytes) &&
                        !item.read(data+e.start,e.bytes)) return false;
                }
                if (entries) {
                    if (entries->GetNumEntries()>=4096) return false;
                    entries->Push(e);
                }
                members.Push(at);
            } else if (e.kind==names) {
                if (members.GetNumEntries() || (num && (directories[0].kind==bsd ||
                    directories[0].kind==bsd64))) return false;
            } else {
                if (longStart || members.GetNumEntries()) return false;
                if (num && (thin || num==2 || e.kind!=linker || directories[0].kind!=linker)) return false;
                directories[num++]=e;
            }
        }
        for (uint32 i=0;i<num;i++) if (!checkIndex(directories[i],members,i!=0)) return false;
        return true;
    }

    // Only external references may contain absolute paths and "..".
    // Keep safe labels verbatim. For other references retain the local
    // directory suffix without introducing an absolute or parent name
    // into the materialized archive.
    static void localLabel(char *s) {
        if (obj_member_name(s,strlen(s))) return;
        char *out=s;
        for (const char *p=s;*p;) {
            if (*p=='/') { p++; continue; }
            const char *start=p;
            while (*p && *p!='/') p++;
            uint32 n=p-start;
            if (n==1 && *start=='.') continue;
            if (n==2 && start[0]=='.' && start[1]=='.') {
                while (out>s && *--out!='/') {}
            } else {
                if (out>s) *out++='/';
                memmove(out,start,n);
                out+=n;
            }
        }
        *out=0;
    }

    static bool externalObject(const char *p,uint32 n) {
        if (n<20) return false;
        if (!strncmp(p,ELFMAG,4) && p[EI_CLASS]==ELFCLASS64) {
            ObjWideCoff elf;
            return elf.validate(p,n);
        }
        if (ObjImport::matches(p,n)) {
            ObjImport item;
            return obj_word(p+6)==PE_MACHINE_X8664 && item.read(p,n);
        }
        if ((obj_word(p)==PE_MACHINE_X8664 && !obj_word(p+16) && !(obj_word(p+18)&PE_F_EXEC)) ||
            (obj_dword(p)==0xffff0000 && obj_dword(p+4)==0x86640002)) {
            ObjWideElf coff;
            return coff.validate(p,n);
        }
        return false;
    }

    // Convert a thin input to a regular in-memory archive before CLibrary
    // scans it. All later passes see the same external bytes, even for
    // duplicate references. CLibrary rebuilds indexes from definitions.
    bool prepare(CFileBuffer &input) {
        if (!thin) return valid();
        const uint32 limit=64*1024*1024;
        CSList<Entry> proxies;
        if (size>limit || !valid(&proxies)) return false;
        static char root[4096],joined[4096],key[4096];
        if (!ObjExtractNames::key(cmd.InputFile,root)) return false;
        uint32 prefix=obj_leaf(root)-root;
        ObjExtractNames paths;
        struct Source { uint32 head,bytes; };
        CSList<Source> files;
        for (uint32 i=0;i<proxies.GetNumEntries();i++) {
            Entry &e=proxies[i];
            uint32 dir=e.label[0]=='/'?0:prefix;
            if (dir+strlen(e.label)>=sizeof joined) return false;
            memcpy(joined,root,dir);
            strcpy(joined+dir,e.label);
            if (!ObjExtractNames::key(joined,key) || !strcasecmp(key,root)) {
                err.submit(2511,e.label);
                return false;
            }
            uint32 id=paths.intern(key);
            if (!id) return false;
            if (id>files.GetNumEntries()) files.Push({0,0});
            e.nextRef=files[id-1].head;
            files[id-1].head=i+1;
        }
        if ((cmd.FileOptions & CMDL_FILE_OUTPUT) && input.OutputFileName &&
            !paths.accept(input.OutputFileName)) {
            err.submit(2512,input.OutputFileName);
            return false;
        }
        uint32 total=0;
        for (uint32 i=0;i<files.GetNumEntries();i++) {
            uint64 info[5];
            const char *name=paths.get(i+1);
            if (OS(11,34,name,info,sizeof info) || (info[0]&16) || info[4]<8 ||
                info[4]>limit-size-total) {
                err.submit(2511,name);
                return false;
            }
            files[i].bytes=uint32(info[4]);
            total+=files[i].bytes;
        }
        CMemoryBuffer snapshots;
        snapshots.SetDataSize(total);
        uint32 pos=0;
        for (uint32 i=0;i<files.GetNumEntries();i++) {
            Source &f=files[i];
            const char *name=paths.get(i+1);
            char *p=snapshots.Buf()+pos;
            if (load_bounded(name,p,f.bytes)!=f.bytes) {
                err.submit(2511,name);
                return false;
            }
            // An origin must address a real header in a regular archive.
            CSList<Entry> nested;
            bool container=!strncmp(p,"!<arch>\n",8);
            if (container && !ObjArchive(p,f.bytes).valid(&nested)) return false;
            for (uint32 j=f.head;j;j=proxies[j-1].nextRef) {
                Entry &e=proxies[j-1];
                e.start=pos;
                e.bytes=f.bytes;
                if (e.origin) {
                    uint32 lo=0,hi=nested.GetNumEntries();
                    while (lo<hi) {
                        uint32 mid=(lo+hi)/2;
                        if (nested[mid].header<e.origin) lo=mid+1;
                        else hi=mid;
                    }
                    if (lo==nested.GetNumEntries() || nested[lo].header!=e.origin) {
                        err.submit(2513,int(e.origin),name);
                        return false;
                    }
                    e.start+=nested[lo].start;
                    e.bytes=nested[lo].bytes;
                    strcpy(e.label,nested[lo].label);
                } else localLabel(e.label);
            }
            pos+=f.bytes;
        }
        uint32 bytes=8;
        for (uint32 i=0;i<proxies.GetNumEntries();i++) {
            Entry &e=proxies[i];
            const char *target=obj_extract_target(e.label);
            if (target && !paths.accept(target)) { err.submit(2512,target); return false; }
            uint32 len=strlen(e.label);
            if (!obj_member_name(e.label,len)) return false;
            bytes+=60+len+e.bytes+((len+e.bytes)&1);
            if (bytes>limit || !externalObject(snapshots.Buf()+e.start,e.bytes)) {
                err.submit(2511,e.label);
                return false;
            }
        }
        CFileBuffer regular;
        regular.SetSize(bytes);
        regular.Push("!<arch>\n",8);
        for (uint32 i=0;i<proxies.GetNumEntries();i++) {
            Entry &e=proxies[i];
            uint32 n=strlen(e.label);
            char header[60];
            memset(header,' ',60);
            int end=snprintf(header,16,"#1/%u",n);
            header[end]=' ';
            end=snprintf(header+48,10,"%u",n+e.bytes);
            header[48+end]=' ';
            header[58]='\x60'; header[59]='\n';
            regular.Push(header,60);
            regular.Push(e.label,n);
            regular.Push(snapshots.Buf()+e.start,e.bytes);
            if ((n+e.bytes)&1) regular.Push("\n",1);
        }
        if (regular.GetDataSize()!=bytes || !ObjArchive(regular).valid()) return false;
        if (cmd.DumpOptions & DUMP_SECTHDR) {
            printf("\nGNU thin archive: %s",cmd.InputFile);
            ObjArchive(input).headings();
        }
        regular.SetFileType(FILETYPE_LIBRARY);
        regular >> input;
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
