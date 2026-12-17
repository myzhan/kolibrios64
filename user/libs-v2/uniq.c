// Native text utility backed by library.load/get and the ARRAY binary-key API.
#include "coff-tools.h"
#include "array.h"
extern long native_call(long,long,long,long,long);
#define OS(n,a,b,c,d) native_call(n,(long)(a),(long)(b),(long)(c),(long)(d))
typedef struct { unsigned start,length,count; } Row;
typedef struct {
    __typeof__(&key_binary_set) set;
    __typeof__(&key_binary_get) get;
    __typeof__(&array_free) release;
} Methods;
static int usage(void) {
    print("uniq [-c] [-d|-u] [-i] INPUT [OUTPUT]\n"
          "Distinct lines in first-seen order. -c counts occurrences.\n"
          "-d repeated only, -u unique only, -i ignore ASCII case.\n");
    return 1;
}
static int write_bytes(int file,const void *ptr,unsigned n) {
    const char *p=ptr;
    while(n) {
        long chunk=n>32768?32768:n;
        if(file) {
            if(OS(11,7,p,chunk,0)<0) return 0;
        } else {
            chunk=console_out(p,chunk);
            if(chunk<=0) return 0;
        }
        p+=chunk; n-=chunk;
    }
    return 1;
}
static int save(const char *dst,const Row *rows,unsigned n,const byte *data,int counts,int filter) {
    if(dst && OS(11,6,dst,0,0)<0) return 1;
    for(unsigned i=0;i<n;i++) {
        unsigned count=rows[i].count;
        if((filter==1 && count>1) || (filter==2 && count==1)) continue;
        if(counts) {
            char digits[11];
            unsigned pos=10;
            digits[pos]=' ';
            do { digits[--pos]='0'+count%10; count/=10; } while(count);
            if(!write_bytes(!!dst,digits+pos,11-pos)) goto fail;
        }
        if(!write_bytes(!!dst,data+rows[i].start,rows[i].length) ||
           !write_bytes(!!dst,"\n",1)) goto fail;
    }
    if(!dst || OS(11,8,0,0,0)>=0) return 0;
fail:
    if(dst) OS(11,9,0,0,0);
    return 1;
}
static int process(Methods *api,const char *src,const char *dst,int counts,int filter,int fold) {
    long fd=OS(4,src,0,0,0);
    if(fd<0) return 1;
    long size=OS(7,fd,0,2,0),addr=0;
    if(size>=0 && size<=0x3fffffff && OS(7,fd,0,0,0)==0)
        addr=OS(13,57,size?size*(1+fold):1,0,0);
    byte *data=(byte*)addr;
    long used=0;
    while(addr>0 && used<size) {
        long r=OS(5,fd,data+used,size-used,0);
        if(r<=0) break;
        used+=r;
    }
    OS(6,fd,0,0,0);
    if(addr<=0 || used!=size) return 1;
    unsigned lines=1;
    byte *keys=fold?data+size:data;
    for(unsigned i=0;i<size;i++) {
        unsigned c=data[i];
        if(c=='\r' || c=='\n') lines++;
        if(fold) keys[i]=c>='A' && c<='Z'?c+32:c;
    }
    long memory=OS(10,48,(unsigned long)lines*sizeof(Row),0,0);
    if(memory<=0) return 1;
    Row *rows=(Row*)memory;
    Array *seen=0;
    unsigned count=0;
    int rc=1;
    for(unsigned start=0;start<size;) {
        unsigned end=start;
        while(end<size && data[end]!='\r' && data[end]!='\n') end++;
        unsigned n=end-start;
        Row *row=api->get(&seen,keys+start,n);
        if(!row) {
            row=&rows[count++];
            *row=(Row){start,n,0};
            if(!api->set(&seen,keys+start,row,n)) goto out;
        }
        row->count++;
        start=end+1;
        if(start<size && data[end]=='\r' && data[start]=='\n') start++;
    }
    rc=save(dst,rows,count,data,counts,filter);
out:
    api->release(&seen);
    OS(10,49,memory,0,0);
    return rc;
}
static int execute(long h,const char *src,const char *dst,int counts,int filter,int fold) {
    long load_addr=OS(10,29,h,"library.load",0);
    long get_addr=OS(10,29,h,"library.get",0);
    long close_addr=OS(10,29,h,"library.close_all",0);
    if(load_addr<=0 || get_addr<=0 || close_addr<=0) return 1;
    int (*load_module)(const char*)=(void*)load_addr;
    void *(*get)(const char*)=(void*)get_addr;
    void (*close_all)(void)=(void*)close_addr;
    if(!load_module("array")) return 1;
    Methods api={get("array.key_binary_set"),get("array.key_binary_get"),get("array.array_free")};
    int rc=1;
    if(api.set && api.get && api.release) rc=process(&api,src,dst,counts,filter,fold);
    close_all();
    return rc;
}
int tool_main(const char *args) {
    int n=split_args(args),counts=0,filter=0,fold=0;
    const char *src=0,*dst=0;
    for(int i=0;i<n;i++) {
        const char *s=paths[i];
        if(same(s,"-c")) counts=1;
        else if(same(s,"-i")) fold=1;
        else if(same(s,"-u") && filter!=2) filter=1;
        else if(same(s,"-d") && filter!=1) filter=2;
        else if(*s=='-') return usage();
        else if(!src) src=s;
        else if(!dst) dst=s;
        else return usage();
    }
    if(!src) return usage();
    long h=OS(10,23,"/LIB/LIBRARY.K64",0,0);
    if(h<0) { print("Cannot load LIBRARY.K64\n"); return 1; }
    int rc=execute(h,src,dst,counts,filter,fold);
    OS(10,25,h,0,0);
    if(rc) print("Cannot process file\n");
    else if(dst) { print("Saved "); print(dst); print("\n"); }
    return rc;
}
