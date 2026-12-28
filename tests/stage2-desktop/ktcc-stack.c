#include <stdio.h>
#include <sys/ksys.h>
#define MIB (1024UL*1024)
#define TOP 0x430000000UL
#define REQUIRE(expr) do { if (!(expr)) { printf("failed at %d\n",__LINE__); return 1; } } while (0)
#ifdef IMPORT
extern unsigned long utf8_count_codepoints(const char *);
#endif
#ifdef BIG
static volatile char bss[3*MIB];
#endif

static volatile long result;
static void worker(void *arg) {
    char local;
    if ((unsigned long)&local < 0x100800000UL && *(volatile int *)arg==42)
        result=42;
    k64_call(10,3,0,0,0);
}

static unsigned long resident(void) {
    static ksys_thread_t info;
    if (_ksys_thread_info(&info,-1)<=0) return 0;
    return info.memused+1;
}

static int large_frame(void) {
    volatile char frame[5*MIB];
    unsigned long start=(unsigned long)frame;
    REQUIRE(start>=TOP-6*MIB && start<=TOP-5*MIB);
    frame[0]=13;
    frame[5*MIB-1]=29;
    volatile int local=42;
    REQUIRE(k64_call(10,2,(long)worker,(long)&local,0)>0);
    for(int i=0;i<200 && !result;i++) k64_call(15,0,1,0,0);
    REQUIRE(result==42);
    return frame[0]+frame[5*MIB-1];
}

int main(int argc,char **argv) {
    int local;
    REQUIRE((unsigned long)&local<TOP && (unsigned long)&local>TOP-16384);
    REQUIRE(argc==2 && argv[1][0]=='K' && !argv[1][1]);
    unsigned long before=resident();
    REQUIRE(before && before<8*MIB);
    volatile char *edge=(volatile char *)(TOP-32*MIB);
    REQUIRE(!*edge);
    *edge=42;
    /* Let a syscall populate two completely untouched pages. */
    ksys_memory_info_t *info=(ksys_memory_info_t *)(TOP-16*MIB-8);
    REQUIRE(_ksys_get_memory_info(info)>0 && info->total_ram_pages>0);
    REQUIRE(resident()==before+3*4096);
    REQUIRE(large_frame()==42 && *edge==42);
#ifdef IMPORT
    REQUIRE(utf8_count_codepoints("hello")==5);
#endif
#ifdef BIG
    REQUIRE((unsigned long)bss>=0x408000000UL && !bss[3*MIB-1]);
    bss[0]=1;
#endif
    puts("sparse stack OK");
    return 42;
}
