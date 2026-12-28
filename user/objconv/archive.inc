// SPDX-License-Identifier: GPL-3.0-or-later
// K64 adapter for CLibrary. The original reader rewrote the input name
// table on its first pass and treated every 0000:ffff header as an import.
// Parse both passes without changing the bytes used by the next member.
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
                members.Push(at);
            } else if (e.kind==linker || e.kind==linker64) {
                if (num && (num==2 || e.kind!=linker || directories[0].kind!=linker)) return false;
                directories[num++]=e;
            }
        }
        for (uint32 i=0;i<num;i++) if (!checkIndex(directories[i],members,i!=0)) return false;
        return true;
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
