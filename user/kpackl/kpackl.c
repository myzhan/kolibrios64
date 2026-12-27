/* Native port of programs/other/kpack/kpackl.asm. The original utility
 * quietly replaces one file in place. Do not open a desktop window or
 * send progress messages to the invoking build script. */
#include "../kpack/pack.h"

static int kernel_name(const char *file) {
    const char *base=file;
    for(;*file;file++) if(*file=='/') base=file+1;
    for(const char *p="kernel.mnt";*p;p++,base++) {
        unsigned ch=(Byte)*base;
        if(ch>='A' && ch<='Z') ch+='a'-'A';
        if(ch!=(unsigned)*p) return 0;
    }
    return !*base;
}

// KERNPACK carries its own 32-bit startup code for the original BIOS kernel.
// The native process only copies and patches the embedded loader template.
struct Loader {
    unsigned size, source, copy_bytes, code, end, count, tag;
    Byte image[];
};
extern const struct Loader kernel_loader;

static const char *pack_kernel(Byte *src,unsigned bytes,const char *dest) {
    const struct Loader *ldr=&kernel_loader;
    if(bytes<12 || bytes>300*1024) return "Invalid kernel size.";
    if(load32(src+bytes-8)==0x4e52454b && load32(src+bytes-4)==0x4b434150)
        return "Already packed.";
    // Keep the setup through mov fs/gs/ss,ax and mov esp,imm32 intact.
    unsigned off=0;
    while(off+11<bytes && (load32(src+off)!=0xe88ee08e ||
                           load32(src+off+4)!=0x00bcd08e)) ++off;
    off+=11;
    if(off>=bytes || bytes-off<=ldr->size+8) return "Missing kernel entry.";
    unsigned body=bytes-off, cap=align16(bytes+bytes/8+1024+ldr->size+8);
    Byte *out=workspace(cap+align16(body)+0x509000+((1u<<18)*19/2));
    if(!out) return "Not enough memory.";
    Byte *tmp=out+cap,*work=tmp+align16(body);
    Byte tag=0;
    unsigned count=filter(src+off,tmp,body,1,&tag);
    lzma_set_dict_size(18);
    Byte *loader=out+off,*stream=loader+ldr->size-5;
    unsigned n=lzma_compress(count?tmp:src+off,stream,body,work);
    if(n<5) return "Invalid stream.";
    unsigned copy_bytes=ldr->size+n-5;
    unsigned total=off+copy_bytes+8;
    // The decompressor relocates to 0x280000 and uses probability tables
    // at 0x2c0000. Never let compressed data overlap those tables.
    if(copy_bytes>0x40000 || total>=bytes) return "Packed file would be larger.";
    unsigned code=__builtin_bswap32(load32(stream+1));
    memcpy(out,src,off);
    memcpy(loader,ldr->image,ldr->size);
    store32(loader+ldr->source,0x10000+off);
    store32(loader+ldr->copy_bytes,copy_bytes);
    store32(loader+ldr->code,code);
    store32(loader+ldr->end,0x10000+bytes);
    store32(loader+ldr->count,count);
    loader[ldr->tag]=tag;
    memcpy(out+total-8,"KERNPACK",8);
    return save(dest,out,total)?"OK":"Cannot save kernel.";
}

static char path[4096];
void kpackl_main(const char *arg) {
    if(!arg) return;
    while(*arg==' ' || *arg=='\t') ++arg;
    int quoted=*arg=='"';
    if(quoted) ++arg;
    unsigned n=0;
    while(*arg && (quoted?*arg!='"':*arg!=' ' && *arg!='\t')) {
        if(n==sizeof path-1) return;
        path[n++]=*arg++;
    }
    if(!n || (quoted && *arg!='"')) return;
    if(quoted) ++arg;
    while(*arg==' ' || *arg=='\t') ++arg;
    if(*arg) return;
    path[n]=0;
    process_file(path,path,kernel_name(path)?pack_kernel:pack_file);
}
