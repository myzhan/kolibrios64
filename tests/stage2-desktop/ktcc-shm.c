/* Exercise original 68.22 and 68.23 from two independently compiled
 * programs. Keep the owner alive while the receiver changes one pixel. */
#include <sys/ksys.h>
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#define MIB (1024L*1024)
#define PIXELS (3840*2160)
#define BYTES (4*PIXELS)
#define LENGTH (BYTES+13)
#define ROUNDED (BYTES+4096)
/* One index page holds 512 physical addresses. The root is inline. */
#define REGION_BYTES (ROUNDED+((ROUNDED/4096+511)/512)*4096)
#define NAME "K64.Frame"
#define SECRET "K64.Private"
#define KEY 0xda55123400000001UL
#define CHECK(expr) do { if(!(expr)) return __LINE__; } while(0)
extern long run_child(const char *);
extern long free_bytes(int);
static unsigned pixel(unsigned n) {
    return (n*0xabcdefu+0x13579bu)|0xff000000u;
}

#ifdef PEER
int main(void) {
    char *p,*s;
    /* Warm the next window slot without opening a shared object. */
    if(_ksys_shm_open(SECRET,KSYS_SHM_READ,0,&s)==5 && !s) return 73;
    _ksys_shm_close(SECRET);
    CHECK(_ksys_shm_open(SECRET,KSYS_SHM_WRITE,0,&s)==10 && s==0);
    CHECK(_ksys_shm_open(SECRET,KSYS_SHM_READ,0,&s)==ROUNDED && s);
    CHECK(s[BYTES+12]==17);
    const char *alias=k64_region_read(KEY,0);
    if(alias) {
        CHECK(alias==s && !k64_region_read(KEY,LENGTH-1));
        CHECK(k64_region_publish(KEY,"K64.Other")==-5);
        CHECK(!k64_region_close(alias));
        CHECK(s[BYTES+12]==17);
    }
#ifdef FAULT
    s[BYTES+12]=99;
    return 1;
#else
    CHECK(_ksys_shm_open(NAME,KSYS_SHM_WRITE,0,&p)==ROUNDED && p);
    unsigned *frame=(unsigned *)p;
    for(unsigned n=0;n<PIXELS;n++) CHECK(frame[n]==pixel(n));
    CHECK(p[BYTES+12]==13);
    frame[PIXELS-1]=0x11223344u;
    _ksys_shm_close(NAME);
    /* The thread owns the remaining read-only reference until exit. */
    return alias ? 43 : 42;
#endif
}
#else
static int private_blocks(void) {
    static const unsigned short wide[]={'/','p','x','.','d','a','t',0};
    CHECK(_ksys_get_cpu_clock()==(uint32_t)k64_call(13,118,0,0,0));
    /* A 100-tick sample can change between consecutive system calls. */
    uint32_t previous=(uint32_t)k64_call(13,174,0,0,0);
    uint32_t idle=_ksys_get_idle();
    CHECK(idle==previous || idle==(uint32_t)k64_call(13,174,0,0,0));
    size_t available=_ksys_get_ram_size();
    CHECK(available==free_bytes(85)/1024 && available>0);
    CHECK(_ksys_get_full_ram()==k64_call(13,85,0,0,0)/1024);
    CHECK(_ksys_get_full_ram()>available);
    CHECK(!_ksys_free(0));
    char *ptr=_ksys_alloc(8192);
    CHECK(ptr && !ptr[0] && !ptr[8191]);
    ptr[0]=31;
    ptr[8191]=47;
    CHECK(!_ksys_free(ptr+1));
    ptr=_ksys_realloc(ptr,12288);
    CHECK(ptr && ptr[0]==31 && ptr[8191]==47 && !ptr[12287]);
    ptr[8192]=51;
    CHECK(!_ksys_unmap(ptr,12288,4096));
    CHECK(_ksys_unmap(ptr,4097,1));
    CHECK(ptr[0]==31 && !ptr[8191] && ptr[8192]==51);
    CHECK(_ksys_free(ptr));
    ksys_ufile_t f=_ksys_load_file("/unknown.dat");
    CHECK(!f.data && !f.size);
    f=_ksys_load_file_enc("/px.dat",99);
    CHECK(!f.data && !f.size);
    ksys_ufile_t plain=_ksys_load_file("/px.dat");
    CHECK(plain.data && plain.size==17);
    CHECK(*(unsigned *)plain.data==0x11223344 && ((char *)plain.data)[16]==13);
    for(unsigned enc=1;enc<=3;enc++) {
        f=_ksys_load_file_enc(enc==2?(const char *)wide:"/px.dat",enc);
        CHECK(f.data && f.data!=plain.data && f.size==plain.size);
        CHECK(!memcmp(f.data,plain.data,f.size) && _ksys_free(f.data));
    }
    CHECK(_ksys_free(plain.data));
    CHECK(_ksys_get_ram_size()==available);
    puts("private blocks and encoded file loads OK");
    return 0;
}
static int pressure(int full) {
    char *p;
    long baseline=free_bytes(85);
    for(int i=0;i<2;i++) {
        int n=_ksys_shm_open(NAME,KSYS_SHM_CREATE,1024*MIB,&p);
        if(full) {
            CHECK(n==0 && p);
            p[0]=29;
            p[1024*MIB-1]=71;
            CHECK(p[0]==29 && p[1024*MIB-1]==71);
            _ksys_shm_close(NAME);
        } else {
            CHECK(n==30 && p==0);
        }
        CHECK(free_bytes(85)==baseline);
        CHECK(_ksys_shm_open(NAME,KSYS_SHM_OPEN,0,&p)==5 && p==0);
    }
    puts(full?"1 GiB final page and release OK":"allocation rollback OK");
    return 0;
}
int main(int argc,char **argv) {
    char *p,*q,*s;
    int publish=argc>1 && argv[1][0]=='a';
    if(argc>1 && !publish) return pressure(argv[1][0]=='f');
    CHECK(_ksys_shm_open(NAME,KSYS_SHM_CREATE,0,&p)==33 && !p);
    CHECK(_ksys_shm_open(NAME,KSYS_SHM_CREATE,1024*MIB+1,&p)==33 && !p);
    CHECK(_ksys_shm_open(NAME,KSYS_SHM_OPEN,0,&p)==5 && !p);
    CHECK(_ksys_shm_open(NAME,KSYS_SHM_CREATE,4096,0)==33);
    /* Supervisor window page tables stay pinned on first use. A
     * control launch accounts for that before checking exact recovery. */
    CHECK(run_child("/peer.bin")==73);
    long before=free_bytes(85),high=free_bytes(221);
    CHECK(_ksys_shm_open(NAME,KSYS_SHM_OPEN_ALWAYS|KSYS_SHM_WRITE,LENGTH,&p)==0 && p);
    CHECK(_ksys_shm_open(NAME,KSYS_SHM_CREATE,4096,&q)==10 && !q);
    CHECK(_ksys_shm_open(NAME,KSYS_SHM_OPEN_ALWAYS,1,&q)==ROUNDED && q==p);
    _ksys_shm_close(NAME);
    if(publish) {
        s=k64_region_create(KEY,LENGTH);
        CHECK(s && s!=p && k64_region_read(KEY,LENGTH)==s);
        CHECK(k64_region_publish(KEY,NAME)==-4);
        CHECK(k64_region_publish(KEY,SECRET)==0);
        CHECK(_ksys_shm_open(SECRET,KSYS_SHM_READ,0,&q)==ROUNDED && q==s);
        CHECK(!k64_region_close(s));
    } else {
        CHECK(_ksys_shm_open(SECRET,KSYS_SHM_CREATE,LENGTH,&s)==0 && s && p!=s);
    }
    CHECK((unsigned long)p>0xffffffffUL && (unsigned long)s>0xffffffffUL);
    if(high>=2*REGION_BYTES) {
        long used=high-free_bytes(221);
        if(used!=2*REGION_BYTES)
            printf("high memory used %ld, expected %ld bytes\n",used,(long)(2*REGION_BYTES));
        CHECK(used==2*REGION_BYTES);
    }
    unsigned *frame=(unsigned *)p;
    for(unsigned n=0;n<PIXELS;n++) {
        CHECK(frame[n]==0);
        frame[n]=pixel(n);
    }
    CHECK(!s[BYTES+12]);
    p[BYTES+12]=13;
    s[BYTES+12]=17;
    CHECK(run_child("/peer.bin")==(publish?43:42));
    CHECK(frame[PIXELS-1]==0x11223344u);
    CHECK(run_child("/fault.bin")==-9 && s[BYTES+12]==17);
    /* Use a direct kernel read of a buffer spanning the last two pages. */
    CHECK(!k64_call(11,0,(long)"/px.dat",(long)(p+BYTES-4),17));
    _ksys_shm_close(NAME);
    _ksys_shm_close(SECRET);
    if(publish) {
        CHECK(!k64_region_read(KEY,0));
        CHECK(_ksys_shm_open(SECRET,KSYS_SHM_READ,0,&q)==5 && !q);
        puts("published frame released");
    }
    long left=free_bytes(85),left_high=free_bytes(221);
    if(left!=before || left_high!=high) {
        printf("unrecovered bytes total=%ld high=%ld\n",before-left,high-left_high);
        return __LINE__;
    }
    CHECK(_ksys_shm_open(NAME,0,0,&q)==5 && !q);
    /* Mix numeric large and compact slots, including an index above 1.
     * A wrong-base close must never detach an unrelated mapping. */
    long small=k64_call(10,27,14,3,4096);
    CHECK(small>0);
    long mid=k64_call(10,27,15,3,MIB+1);
    long big=k64_call(10,27,16,3,4*MIB+1);
    CHECK(mid>0 && big>mid);
    CHECK(k64_call(10,28,small+2*MIB,0,0)==-1);
    CHECK(k64_call(10,28,big+4096,0,0)==-1);
    CHECK(k64_call(10,28,big+1024*MIB,0,0)==-1);
    CHECK(k64_call(10,27,16,0,0)==big);
    CHECK(!((char *)big)[4*MIB]);
    CHECK(!k64_call(10,28,big,0,0));
    CHECK(!k64_call(10,28,mid,0,0));
    CHECK(!k64_call(10,28,small,0,0));
    CHECK(free_bytes(85)==before);
    int status=private_blocks();
    if(status) return status;
    puts("4K frame, private view, peer update and release OK");
    return 0;
}
#endif
