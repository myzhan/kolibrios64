/* Shared by the desktop and silent command-line packers. */
#include "io.h"
// Match PROCESS_LOAD_FILE. Keep the source in its own private block and
// reserve workspace separately so unused candidates cost no data pages.
#define FILE_LIMIT (256UL*1024*1024)
static Byte *scratch;
static Byte *workspace(unsigned long bytes) {
    long ptr=OS(10,92,bytes,0,0);
    return scratch=ptr>0?(Byte *)ptr:0;
}
static char ratio_message[38];
static const char *pack_file(Byte *src,unsigned bytes,const char *dest) {
    if(bytes<17) return "Packed file would be larger.";
    unsigned dict=4096,logdict=12;
    while(dict<bytes && dict<(1u<<20)) { dict*=2; ++logdict; }
    unsigned srcstep=align16(bytes), cap=align16(bytes+bytes/8+1024);
    unsigned long required=srcstep+2UL*cap+0x509000+dict*19UL/2;
    Byte *tmp=workspace(required);
    if(!tmp) return "Not enough memory.";
    Byte *best=tmp+srcstep,*candidate=best+cap,*work=candidate+cap;
    lzma_set_dict_size(logdict);
    unsigned best_size=0,best_method=0;
    for(int pass=0;pass<3;++pass) {
        Byte tag=0; unsigned count=0;
        if(pass && !(count=filter(src,tmp,bytes,pass==2,&tag))) continue;
        unsigned n=lzma_compress(pass?tmp:src,candidate+11,bytes,work)+11;
        store32(candidate+12,__builtin_bswap32(load32(candidate+12)));
        if(pass) { store32(candidate+n,count); candidate[n+4]=tag; n+=5; }
        if(!best_size || n<best_size) {
            Byte *swap=best; best=candidate; candidate=swap;
            best_size=n; best_method=pass==1?65:(pass==2?129:1);
        }
    }
    if(best_size>=bytes) return "Packed file would be larger.";
    store32(best,0x4b43504b); store32(best+4,bytes); store32(best+8,best_method);
    if(!save(dest,best,best_size)) return "Cannot save output file.";
    const char *prefix="OK! Compression ratio: ";
    int i=0; while(prefix[i]) { ratio_message[i]=prefix[i]; ++i; }
    unsigned percent=(unsigned)(100UL*best_size/bytes);
    ratio_message[i++]='0'+percent/10; ratio_message[i++]='0'+percent%10;
    ratio_message[i++]='%'; ratio_message[i]=0; return ratio_message;
}
typedef const char *(*Operation)(Byte *,unsigned,const char *);
static const char *process_file(const char *input,const char *dest,Operation apply) {
    long fd=OS(4,input,0,0,0);
    if(fd<0) return "Cannot open input file.";
    long size=OS(7,fd,0,2,0);
    const char *message="Cannot read input file.";
    if(size>0 && (unsigned long)size<=FILE_LIMIT && OS(7,fd,0,0,0)==0) {
        long addr=OS(10,48,size,0,0);
        if(addr<=0) message="Not enough memory.";
        else {
            Byte *src=(Byte *)addr;
            unsigned read=0;
            while(read<(unsigned)size) {
                unsigned n=size-read;
                long got=OS(5,fd,src+read,n>32768?32768:n,0);
                if(got<=0) break;
                read+=got;
            }
            Byte extra;
            int complete=read==size && OS(5,fd,&extra,1,0)==0;
            OS(6,fd,0,0,0); fd=-1;
            if(complete) message=apply(src,(unsigned)size,dest);
            if(scratch) OS(10,49,scratch,0,0);
            scratch=0;
            OS(10,49,src,0,0);
        }
    }
    if(fd>=0) OS(6,fd,0,0,0);
    return message;
}
