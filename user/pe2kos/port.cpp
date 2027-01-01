// Freestanding C++ adapter for contrib/sdk/sources/pe2kos.
extern "C" {
#include "../common/coff-tools.h"
#include "../common/file-ops.h"
long native_call(long,long,long,long,long);
extern const byte pe_template[160];
}
#include <string.h>

enum : unsigned {
    limit=16*1024*1024, code_limit=0x200000, data_limit=0x3e0000,
    max_sections=96, writable=0x80000000u, executable=0x20000000u
};
struct Section {
    unsigned rva, offset, raw, span;
    bool rw;
};
static Section sections[max_sections];
static byte *source,*output,*scratch;
static unsigned nsections,entry,capacity,table,rw_count;
static bool native,bad;

// The upstream program allocates one input array. Reserve its storage
// before main so that allocation failure never reaches the parser.
void *operator new[](unsigned long) { return scratch; }
void operator delete[](void *) noexcept {}
#include <stdio.h>
#include <io.h>

// Compile both upstream variants unchanged. The optional --path switch
// selects the version with the extra 2048-byte executable path buffer.
#pragma pack(push)
namespace classic {
#include "upstream/pe2kos.cpp"
}
#define TARGET_USES_PATH
namespace with_path {
#include "upstream/pe2kos.cpp"
}
#undef TARGET_USES_PATH
#pragma pack(pop)
static_assert(sizeof(classic::kos_Header)==36 && sizeof(with_path::kos_Header)==36);

static bool fits(unsigned pos,unsigned size,unsigned end) {
    return pos<=end && size<=end-pos;
}

static bool layout() {
    if(in.size<64 || u16(source)!=0x5a4d) return false;
    unsigned nt=u32(source+60);
    if(nt<64 || nt%4 || !fits(nt,24,in.size) || u32(source+nt)!=0x4550) return false;
    const byte *coff=source+nt+4;
    unsigned count=u16(coff+2), size=u16(coff+16);
    if(!count || count>max_sections || (u16(coff+18)&0x2002)!=2) return false;
    unsigned end=nt+24+size+count*40;
    if(size<96 || end>in.size) return false;
    const byte *opt=coff+20;
    native=u16(coff)==COFF_AMD64 && u16(opt)==0x20b;
    if(native) {
        if(size<112 || u32(opt+24)!=0x400000 || u32(opt+28)!=1) return false;
    } else {
        // The original addresses the first section at PE signature + F8h.
        if(u16(coff)!=COFF_I386 || u16(opt)!=0x10b || size!=224 || u32(opt+28))
            return false;
    }
    unsigned first=native?112:96;
    unsigned dirs=u32(opt+first-4);
    if(dirs>(size-first)/8) return false;
    for(unsigned d=0;d<dirs;d++) {
        // Imports, TLS, delay imports and CLR all require loader services.
        if(d!=1 && d!=9 && d!=13 && d!=14) continue;
        const byte *dir=opt+first+d*8;
        if(u32(dir) || u32(dir+4)) return false;
    }

    bool found=false;
    entry=u32(opt+16);
    unsigned packed=0;
    for(unsigned i=0;i<count;i++) {
        const byte *h=opt+size+40*i;
        unsigned flags=u32(h+36);
        if(!native && h[36]!=0x20 && h[36]!=0x40) continue;
        Section s={u32(h+12),u32(h+20),u32(h+16),u32(h+8),native && (flags&writable)};
        if(s.span<s.raw) s.span=s.raw;
        if(!fits(s.offset,s.raw,in.size) || (s.raw && s.offset<end)) return false;
        if(!s.span) { if(native) continue; return false; }
        if(s.rva<(native?sizeof pe_template:36) || !fits(s.rva,s.span,limit)) return false;
        unsigned last=s.rva+s.span;
        for(unsigned j=0;j<nsections;j++) {
            const Section &prev=sections[j];
            if(s.rva<prev.rva+prev.span && prev.rva<last) return false;
        }
        if(s.rw) {
            if(s.rva<code_limit || last>data_limit || (flags&executable)) return false;
            packed+=s.raw;
            ++rw_count;
        } else {
            if(native && last>code_limit) return false;
            if(entry>=s.rva && entry<s.rva+s.raw &&
               (native ? (flags&executable)!=0 : h[36]==0x20)) found=true;
            if(last>table) table=last;
        }
        sections[nsections++]=s;
    }
    if(!found) return false;
    capacity=table+16*rw_count+packed;
    return !native || capacity<=code_limit;
}

static void put(unsigned pos,unsigned value) {
    memcpy(output+pos,&value,4);
}

static void convert_native() {
    // Read-only sections stay at their linked RVA. START64 initializes
    // each private RW section, including the zero tail, before jumping.
    memcpy(output,pe_template,sizeof pe_template);
    put(24,entry);
    put(28,table);
    put(32,rw_count);
    unsigned record=table,next=table+16*rw_count;
    for(unsigned i=0;i<nsections;i++) {
        const Section &s=sections[i];
        unsigned dst=s.rva;
        if(s.rw) {
            put(record,s.rva);
            put(record+4,next);
            put(record+8,s.raw);
            put(record+12,s.span);
            record+=16;
            dst=next;
            next+=s.raw;
        }
        memcpy(output+dst,source+s.offset,s.raw);
    }
    out.size=capacity;
}

static byte *reserve(unsigned bytes) {
    long p=OS(SYS_PROCESS,92,bytes,0,0);
    return p>0?(byte *)p:nullptr;
}
static bool publish(const char *path) {
    enum { begin=6, append, commit, abort_stream };
    if(OS(SYS_MUTATE,begin,path,0,0)) return false;
    for(unsigned pos=0;pos<out.size;) {
        unsigned bytes=out.size-pos;
        if(bytes>16384) bytes=16384;
        if(OS(SYS_MUTATE,append,output+pos,bytes,0)) {
            OS(SYS_MUTATE,abort_stream,0,0,0);
            return false;
        }
        pos+=bytes;
    }
    if(!OS(SYS_MUTATE,commit,0,0,0)) return true;
    OS(SYS_MUTATE,abort_stream,0,0,0);
    return false;
}

static int fail(const char *why) {
    print("pe2kos: ");
    print(why);
    print("\r\n");
    return 1;
}
extern "C" int tool_main(const char *args) {
    int argc=split_args(args);
    bool path=argc>0 && same(paths[0],"--path");
    if(argc!=2+path) {
        print("pe2kos [--path] <input.exe> <output>\r\n");
        return argc?1:0;
    }
    char *src=paths[path],*dst=paths[path+1];
    uint64_t stat[8];
    if(OS(SYS_MUTATE,38,src,stat,0) || (stat[1]&16) || !stat[0] || stat[0]>limit)
        return fail("cannot read input or file too large");
    in.size=stat[0];
    source=reserve(in.size);
    if(!source || load_bounded(src,source,in.size)!=in.size) return fail("cannot read input");
    if(!layout() || (native && path)) return fail("invalid or unsupported PE image");
    output=reserve(capacity);
    if(!output) return fail("out of memory");
    memset(output,0,capacity);
    long status=OS(SYS_MUTATE,38,dst,stat,0);
    if(status && status!=-3) return fail("cannot inspect output");
    // Like EXE2KOS, also protect the input through FAT long/short aliases.
    bool compare=!status && stat[0]==in.size;
    if(!native || compare) {
        scratch=reserve(in.size);
        if(!scratch) return fail("out of memory");
    }
    if(compare) {
        if(load_bounded(dst,scratch,in.size)!=in.size) return fail("cannot inspect output");
        unsigned i=0;
        while(i<in.size && scratch[i]==source[i]) ++i;
        if(i==in.size) return fail("input and output must differ");
    }
    if(native) convert_native();
    else {
        char name[]="pe2kos";
        char *argv[]={name,src,dst,nullptr};
        if(path) with_path::main(3,argv);
        else classic::main(3,argv);
        if(bad || out.size<=entry) return fail("invalid or empty PE image");
    }
    if(!publish(dst)) return fail("cannot write output");
    print(native?"K64APP01\r\n":"MENUET01\r\n");
    return 0;
}
