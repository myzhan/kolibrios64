// SPDX-License-Identifier: MIT
// Port of programs/develop/clink/epep/example.c and epep.h.
// Copyright (c) 2020 Magomed Kostoev. See LICENSE.
// Read the kernel's immutable, KPCK-decoded file block. Keep the original
// report layout, using checked file offsets and full-width image pointers.
#include "coff-tools.h"

enum { LIMIT=64*1024*1024, HEADERS=1, SECTIONS=2, SYMBOLS=4, IMPORTS=8,
       EXPORTS=16, RELOCS=32, LINES=64, ALL=127 };
typedef struct { long ptr; uint64_t size; } Loaded;
extern Loaded epep_load(const char *);
extern long epep_reserve(unsigned);
static const byte *input,*sections,*symbols,*strings,*dirs;
static unsigned bytes,head,nsec,nsym,stride,strsize,ndirs,ptr_bytes,show;
static int image;
static char *report;
static unsigned used;

static void *reserve(unsigned size) {
    long p=epep_reserve(size);
    return p>0?(void *)p:0;
}
static int fits(unsigned pos,unsigned size) {
    return pos<=bytes && size<=bytes-pos;
}
static uint64_t pointer(const byte *p) {
    return ptr_bytes==4?u32(p):u32(p)|((uint64_t)u32(p+4)<<32);
}
static void put(char c) {
    if(used<LIMIT) report[used++]=c;
}
static void text(const char *s) {
    while(*s) put(*s++);
}
static void number(uint64_t value,unsigned base,unsigned digits) {
    char buf[24];
    unsigned n=0;
    do {
        buf[n++]="0123456789abcdef"[value%base];
        value/=base;
    } while(value || n<digits);
    while(n) put(buf[--n]);
}
static void field(const char *label,uint64_t value,unsigned digits) {
    text(label);
    number(value,16,digits);
    put('\n');
}
static void index_line(const char *label,unsigned i,const char *suffix) {
    text(label);
    number(i,10,1);
    text(suffix);
}
// Never send embedded control characters from object names to the terminal.
static int name(const byte *p,unsigned size,int fixed) {
    for(unsigned i=0;i<size && i<4096;i++) {
        unsigned c=p[i];
        if(!c) return 1;
        put(c<32 || c==127?'?':c);
    }
    return fixed;
}
static int long_name(unsigned off) {
    return off>=4 && off<strsize && strings[off] && name(strings+off,strsize-off,0);
}
static int section_name(const byte *s) {
    if(image || s[0]!='/') return name(s,8,1);
    unsigned off=0;
    for(unsigned i=1;i<8 && s[i];i++) {
        if(s[i]<'0' || s[i]>'9') return 0;
        off=off*10+s[i]-'0';
    }
    return long_name(off);
}

static int section_table(void) {
    if(show&SECTIONS) text("Section Table:\n");
    unsigned last=0;
    for(unsigned i=0;i<nsec;i++) {
        const byte *s=sections+40*i;
        unsigned raw=u32(s+20),size=u32(s+16),va=u32(s+12),span=u32(s+8);
        if(size && (raw || !(u32(s+36)&128)) && (raw<head || !fits(raw,size))) return 0;
        if(image) {
            if(span<size) span=size;
            if(va<last || span>~va) return 0;
            last=va+span;
        }
        if(!(show&SECTIONS)) continue;
        index_line("  Section #",i,"\n    Name:                 ");
        if(!section_name(s)) return 0;
        put('\n');
        field("    VirtualSize:          ",u32(s+8),8);
        field("    VirtualAddress:       ",va,8);
        field("    SizeOfRawData:        ",size,8);
        field("    PointerToRawData:     ",raw,8);
        field("    PointerToRelocations: ",u32(s+24),8);
        field("    PointerToLinenumbers: ",u32(s+28),8);
        field("    NumberOfRelocations:  ",u16(s+32),8);
        field("    NumberOfLinenumbers:  ",u16(s+34),8);
        field("    Characteristics:      ",u32(s+36),8);
        if(used==LIMIT) return 0;
    }
    if(show&SECTIONS) put('\n');
    return 1;
}

static int object_tables(void) {
    byte *primary=nsym?reserve(nsym):0;
    if(nsym && !primary) return 0;
    if(nsym && (show&SYMBOLS)) text("Symbols:\n");
    for(unsigned i=0;i<nsym;) {
        const byte *s=symbols+stride*i;
        unsigned aux=s[stride-1];
        if(aux>=nsym-i) return 0;
        primary[i]=1;
        if(show&SYMBOLS) {
            index_line("  Symbol #",i,"\n    Name:               ");
            if(!(u32(s)?name(s,8,1):long_name(u32(s+4)))) return 0;
            put('\n');
            field("    Value:              ",u32(s+8),8);
            field("    SectionNumber:      ",stride==20?u32(s+12):u16(s+12),stride==20?8:4);
            field("    Type:               ",u16(s+stride-4),4);
            field("    StorageClass:       ",s[stride-2],2);
            field("    NumberOfAuxSymbols: ",aux,2);
            if(used==LIMIT) return 0;
        }
        i+=1+aux;
    }
    if(nsym && (show&SYMBOLS)) put('\n');
    for(unsigned lines=0;lines<2;lines++) {
        if(!(show&(lines?LINES:RELOCS))) continue;
        for(unsigned i=0;i<nsec;i++) {
            if(used==LIMIT) return 0;
            const byte *s=sections+40*i;
            unsigned off,n;
            if(lines) {
                off=u32(s+28); n=u16(s+34);
                if(n && (off<head || !fits(off,6*n))) return 0;
            } else if(!relocation_table(input,bytes,s,head,&off,&n)) return 0;
            index_line(lines?"  Linenumbers for section #":"  Relocations for section #",i," (");
            if(!section_name(s)) return 0;
            text(")\n");
            for(unsigned j=0;j<n;j++) {
                const byte *r=input+off+j*(lines?6:10);
                if(lines) {
                    index_line("    COFF Line Number #",j,"\n");
                    field("      Type: ",u32(r),4);
                    field("      Linenumber: ",u16(r+4),8);
                } else {
                    unsigned k=u32(r+4),type=u16(r+8);
                    if(type && !(ptr_bytes==8 && type==15) && !(ptr_bytes==4 && type==20 && k==~0u)
                       && (k>=nsym || !primary[k])) return 0;
                    index_line("    COFF Relocation #",j,"\n");
                    field("      VirtualAddress: ",u32(r),8);
                    field("      SymbolTableIndex: ",k,8);
                    field("      Type: ",type,4);
                }
                if(used==LIMIT) return 0;
            }
        }
    }
    return 1;
}

// Find the containing section by RVA. A virtual tail has no file bytes.
static const byte *section_at(unsigned va) {
    unsigned lo=0,hi=nsec;
    while(lo<hi) {
        unsigned i=lo+(hi-lo)/2;
        if(u32(sections+40*i+12)>va) hi=i;
        else lo=i+1;
    }
    if(!lo) return 0;
    const byte *s=sections+40*(lo-1);
    unsigned off=va-u32(s+12);
    return off<u32(s+8) || off<u32(s+16)?s:0;
}
static const byte *mapped(unsigned va,unsigned n,unsigned *available) {
    const byte *s=section_at(va);
    if(!s || !u32(s+20)) return 0;
    unsigned off=va-u32(s+12),size=u32(s+16);
    if(off>size || n>size-off) return 0;
    if(available) *available=size-off;
    return input+u32(s+20)+off;
}
static int image_name(unsigned va,unsigned max) {
    unsigned size;
    const byte *p=mapped(va,1,&size);
    return p && *p && name(p,size<max?size:max,0);
}

static int imports(const byte *data,unsigned size) {
    text("Import Directory Table:\n");
    for(unsigned i=0;size>=20;i++,size-=20,data+=20) {
        if(used==LIMIT) return 0;
        unsigned lookup=u32(data),dll=u32(data+12),iat=u32(data+16);
        if(!dll) {
            if(lookup || u32(data+4) || u32(data+8) || iat) return 0;
            put('\n');
            return 1;
        }
        index_line("  Import Directory #",i,":\n    Name:                  ");
        if(!image_name(dll,4096)) return 0;
        put('\n');
        field("    ImportLookupTableRva:  ",lookup,8);
        field("    TimeDateStamp:         ",u32(data+4),8);
        field("    ForwarderChain:        ",u32(data+8),8);
        field("    ImportAddressTableRva: ",iat,8);
        unsigned left;
        const byte *p=mapped(lookup?lookup:iat,ptr_bytes,&left);
        if(!p) return 0;
        uint64_t ordinal=1ull<<(8*ptr_bytes-1);
        while(pointer(p)) {
            uint64_t entry=pointer(p);
            text("      Lookup:              "); number(entry,16,16); text(" (");
            if(entry&ordinal) {
                if(entry&~(ordinal|65535)) return 0;
                put('#'); number(entry&65535,10,1);
            } else if(entry>0xfffffffd || !image_name(entry+2,4096)) return 0;
            text(")\n");
            left-=ptr_bytes;
            if(left<ptr_bytes || used==LIMIT) return 0;
            p+=ptr_bytes;
        }
    }
    return 0;
}

static int exports(const byte *d,unsigned size,unsigned start) {
    if(size<40 || size>~start) return 0;
    unsigned base=u32(d+16),n=u32(d+20),names=u32(d+24);
    if(n>(1u<<20) || names>(1u<<20) || (n && base>~(n-1))) return 0;
    text("Export Directory:\n");
    field("  ExportFlags:           ",u32(d),8);
    field("  TimeDateStamp:         ",u32(d+4),8);
    field("  MajorVersion:          ",u16(d+8),4);
    field("  MinorVersion:          ",u16(d+10),4);
    text("  NameRva:               "); number(u32(d+12),16,8); text(" (");
    if(!image_name(u32(d+12),4096)) return 0;
    text(")\n");
    field("  OrdinalBase:           ",base,8);
    field("  AddressTableEntries:   ",n,8);
    field("  NumberOfNamePointers:  ",names,8);
    field("  ExportAddressTableRva: ",u32(d+28),8);
    field("  NamePointerRva:        ",u32(d+32),8);
    field("  OrdinalTableRva:       ",u32(d+36),8);
    text("  Exports:\n");
    if(!n) return !names;
    const byte *addr=mapped(u32(d+28),4*n,0);
    if(!addr) return 0;
    const byte *labels=0;
    unsigned *first=0,*next=0;
    // Link aliases in name-table order. Avoid a complete name scan for
    // every ordinal and do not lose unnamed or forwarded entries.
    if(names) {
        labels=mapped(u32(d+32),4*names,0);
        const byte *ord=mapped(u32(d+36),2*names,0);
        first=reserve(4*(n+names));
        if(!labels || !ord || !first) return 0;
        next=first+n;
        for(unsigned i=names;i;i--) {
            unsigned k=u16(ord+2*(i-1));
            if(k>=n) return 0;
            next[i-1]=first[k];
            first[k]=i;
        }
    }
    for(unsigned i=0;i<n;i++) {
        index_line("    Export #",i,":\n");
        index_line("      Ordinal:      ",base+i,"\n");
        for(unsigned j=first?first[i]:0;j;j=next[j-1]) {
            text("      Name:         ");
            if(!image_name(u32(labels+4*(j-1)),4096)) return 0;
            put('\n');
            if(used==LIMIT) return 0;
        }
        unsigned va=u32(addr+4*i);
        if(va>=start && va-start<size) {
            text("      ForwarderRva: "); number(va,16,8); text(" (");
            if(!image_name(va,size-(va-start))) return 0;
            text(")\n");
        } else field("      ExportRva:    ",va,8);
        if(used==LIMIT) return 0;
    }
    put('\n');
    return 1;
}

static int base_relocs(const byte *data,unsigned size) {
    static const char *const kinds[]={
        "IMAGE_REL_BASED_ABSOLUTE","IMAGE_REL_BASED_HIGH","IMAGE_REL_BASED_LOW",
        "IMAGE_REL_BASED_HIGHLOW","IMAGE_REL_BASED_HIGHADJ","MIPS/ARM/RISCV","reserved",
        "THUMB/RISCV","RISCV","MIPS","IMAGE_REL_BASED_DIR64"
    };
    text("Base Relocations:\n");
    for(unsigned i=0;size;i++) {
        if(size<8 || used==LIMIT) return 0;
        unsigned len=u32(data+4);
        if(len<8 || len>size || (len&1)) return 0;
        index_line("  Base Relocation Block #",i,":\n");
        field("    PageRva:   ",u32(data),8);
        field("    BlockSize: ",len,8);
        text("    Relocations:\n");
        for(unsigned j=0;j<(len-8)/2;j++) {
            unsigned v=u16(data+8+2*j),type=v>>12;
            index_line("      Relocation #",j,":\n        Type:   ");
            number(type,16,1); text(" ("); text(type<11?kinds[type]:"unknown");
            text(")\n        Offset: "); number(v&4095,16,3);
            text(" ("); number(v&4095,10,1); text(")\n");
            if(used==LIMIT) return 0;
        }
        size-=len;
        data+=len;
    }
    put('\n');
    return 1;
}

static void optional(const byte *p) {
    text("Optional Header:\n");
    field("  Magic:                       ",u16(p),4);
    field("  MajorLinkerVersion:          ",p[2],2);
    field("  MinorLinkerVersion:          ",p[3],2);
    field("  SizeOfCode:                  ",u32(p+4),8);
    field("  SizeOfInitializedData:       ",u32(p+8),8);
    field("  SizeOfUninitializedData:     ",u32(p+12),8);
    field("  AddressOfEntryPoint:         ",u32(p+16),8);
    field("  BaseOfCode:                  ",u32(p+20),8);
    field("  BaseOfData:                  ",ptr_bytes==4?u32(p+24):0,8);
    field("  ImageBase:                   ",pointer(p+32-ptr_bytes),16);
    field("  SectionAlignment:            ",u32(p+32),8);
    field("  FileAlignment:               ",u32(p+36),8);
    field("  MajorOperatingSystemVersion: ",u16(p+40),4);
    field("  MinorOperatingSystemVersion: ",u16(p+42),4);
    field("  MajorImageVersion:           ",u16(p+44),4);
    field("  MinorImageVersion:           ",u16(p+46),4);
    field("  MajorSubsystemVersion:       ",u16(p+48),4);
    field("  MinorSubsystemVersion:       ",u16(p+50),4);
    field("  Win32VersionValue:           ",u32(p+52),8);
    field("  SizeOfImage:                 ",u32(p+56),8);
    field("  SizeOfHeaders:               ",u32(p+60),8);
    field("  CheckSum:                    ",u32(p+64),8);
    field("  Subsystem:                   ",u16(p+68),4);
    field("  DllCharacteristics:          ",u16(p+70),4);
    field("  SizeOfStackReserve:          ",pointer(p+72),16);
    field("  SizeOfStackCommit:           ",pointer(p+72+ptr_bytes),16);
    field("  SizeOfHeapReserve:           ",pointer(p+72+2*ptr_bytes),16);
    field("  SizeOfHeapCommit:            ",pointer(p+72+3*ptr_bytes),16);
    field("  LoaderFlags:                 ",u32(p+72+4*ptr_bytes),8);
    field("  NumberOfRvaAndSizes:         ",ndirs,8);
    text("\nData directories:\n");
    static const char *const kinds[]={
        "Export Table","Import Table","Resource Table","Exception Table","Certificate Table",
        "Base Relocation Table","Debug","Architecture","Global Ptr","TLS Table","Load Config Table",
        "Bound Import","Import Address Table","Delay Import Descriptor","CLR Runtime Header",
        "Reserved, must be zero"
    };
    for(unsigned i=0;i<ndirs;i++) {
        unsigned va=u32(dirs+8*i);
        index_line("  Data directory #",i,":\n    Type:           ");
        text(kinds[i]); put('\n');
        field("    VirtualAddress: ",va,16);
        field("    Size:           ",u32(dirs+8*i+4),16);
        // Directory four stores a file offset, not an RVA.
        const byte *s=va && i!=4?section_at(va):0;
        if(s) {
            text("    Section:        "); section_name(s); put('\n');
        }
    }
    put('\n');
}
static int image_tables(void) {
    for(unsigned phase=0;phase<3;phase++) {
        unsigned i=phase==0?1:phase==1?0:5;
        if(i>=ndirs || !(show&(i==1?IMPORTS:i==0?EXPORTS:RELOCS))) continue;
        unsigned va=u32(dirs+8*i),size=u32(dirs+8*i+4);
        if(!va && !size) continue;
        if(!va || !size) return 0;
        const byte *data=mapped(va,size,0);
        if(!data || !(i==1?imports(data,size):i==0?exports(data,size,va):base_relocs(data,size)))
            return 0;
    }
    return 1;
}
static int inspect(void) {
    static const byte uuid[]={0xc7,0xa1,0xba,0xd1,0xee,0xba,0xa9,0x4b,
                              0xaf,0x20,0xfa,0xf6,0x6a,0xa4,0xdc,0xb8};
    if(bytes<20) return 0;
    unsigned pos=0;
    image=u16(input)==0x5a4d;
    if(image) {
        if(bytes<64) return 0;
        pos=u32(input+60);
        if(pos<64 || !fits(pos,24) || u32(input+pos)!=0x4550) return 0;
        pos+=4;
    }
    const byte *p=input+pos;
    unsigned big=!image && u32(p)==0xffff0000u;
    unsigned machine,opt,attrs,stamp,table;
    if(big) {
        if(bytes<56 || u16(p+4)!=2 || u32(p+28) || u32(p+32) || u32(p+36) || u32(p+40)) return 0;
        for(unsigned i=0;i<16;i++) if(p[12+i]!=uuid[i]) return 0;
        machine=u16(p+6); stamp=u32(p+8); nsec=u32(p+44);
        table=u32(p+48); nsym=u32(p+52); stride=20;
        opt=attrs=0;
        head=56;
    } else {
        machine=u16(p); nsec=u16(p+2); stamp=u32(p+4);
        table=u32(p+8); nsym=u32(p+12); stride=18;
        opt=u16(p+16); attrs=u16(p+18);
        if(!image && (opt || (attrs&0x2002))) return 0;
        head=pos+20+opt;
    }
    if(machine!=COFF_I386 && machine!=COFF_AMD64) return 0;
    ptr_bytes=machine==COFF_I386?4:8;
    if(!nsec || head>bytes || nsec>(bytes-head)/40) return 0;
    sections=input+head;
    head+=40*nsec;
    if(image) {
        unsigned standard=80+ptr_bytes*4;
        if(opt<standard || u16(p+20)!=(ptr_bytes==4?0x10b:0x20b)) return 0;
        dirs=p+20+standard;
        ndirs=u32(dirs-4);
        if(ndirs>16 || ndirs>(opt-standard)/8) return 0;
    } else if(table) {
        if(table<head || !fits(table,4) || nsym>(bytes-table-4)/stride) return 0;
        symbols=input+table;
        strings=symbols+nsym*stride;
        strsize=u32(strings);
        if(strsize<4 || !fits(strings-input,strsize)) return 0;
    } else if(nsym) return 0;
    if(show&HEADERS) {
        text(big?"BigObj v2 COFF File Header:\n":"COFF File Header:\n");
        field("  Machine:              ",machine,4);
        field("  NumberOfSections:     ",nsec,big?8:4);
        field("  TimeDateStamp:        ",stamp,8);
        field("  PointerToSymbolTable: ",table,8);
        field("  NumberOfSymbols:      ",nsym,8);
        field("  SizeOfOptionalHeader: ",opt,4);
        field("  Characteristics:      ",attrs,4);
        put('\n');
        if(image) optional(p+20);
    }
    return section_table() && (image?image_tables():object_tables()) && used<LIMIT;
}

static int usage(int status) {
    print("Usage: epep [options] file.obj|file.exe|file.dll\n"
          "Inspect i386 and AMD64 COFF, BigObj, PE32 and PE32+.\n"
          "  --headers --sections --symbols --imports --exports --relocations --lines\n"
          "Without a selection, display the entire report.\n");
    return status;
}
int tool_main(const char *args) {
    int argc=split_args(args),options=1;
    const char *path=0;
    if(argc<0) return usage(1);
    for(int i=0;i<argc;i++) {
        const char *arg=paths[i];
        if(options && arg[0]=='-') {
            if(same(arg,"--")) options=0;
            else if(same(arg,"-h") || same(arg,"--help")) return usage(0);
            else if(same(arg,"--headers")) show|=HEADERS;
            else if(same(arg,"--sections")) show|=SECTIONS;
            else if(same(arg,"--symbols")) show|=SYMBOLS;
            else if(same(arg,"--imports")) show|=IMPORTS;
            else if(same(arg,"--exports")) show|=EXPORTS;
            else if(same(arg,"--relocations")) show|=RELOCS;
            else if(same(arg,"--lines")) show|=LINES;
            else return usage(1);
        } else {
            if(path) return usage(1);
            path=arg;
        }
    }
    if(!path) return usage(argc!=0);
    if(!show) show=ALL;
    Loaded f=epep_load(path);
    if(f.ptr<=0) { print("File not found: "); print(path); print("\n"); return 1; }
    input=(const byte *)f.ptr;
    report=reserve(LIMIT);
    if(!report || f.size>LIMIT) { print("epep: file too large or out of memory\n"); return 1; }
    bytes=f.size;
    if(!inspect()) {
        print(used==LIMIT?"epep: report exceeds 64 MiB. Select fewer tables.\n":
                         "epep: invalid or unsupported COFF or PE file\n");
        return 1;
    }
    for(unsigned at=0;at<used;) {
        unsigned count=used-at;
        if(count>4096) count=4096;
        long n=console_out(report+at,count);
        if(n<=0 || n>count) return 1;
        at+=n;
    }
    return 0;
}
