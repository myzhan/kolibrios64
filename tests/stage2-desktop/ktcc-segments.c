/* Large initialized section, an imported pointer after the first 4 MiB,
   and a larger uninitialized tail. Run twice with independently zeroed data. */
#include <stdio.h>
#include <stdlib.h>
#include <kolibri.h>
#define MIB (1024UL*1024)
extern unsigned long utf8_count_codepoints(const char *);
extern long balance;
struct Payload {
    unsigned char data[9*MIB];
    unsigned long (*count)(const char *);
    long *counter;
};
static volatile struct Payload payload = { { 17, 39 }, utf8_count_codepoints, &balance };
static volatile unsigned char scratch[12*MIB];
static volatile long done;
static void worker(void *p) {
    done=(long)p;
    k64_call(10,3,0,0,0);
}
int main(void) {
    if ((unsigned long)main<0x400000000UL || (unsigned long)&payload<0x408000000UL) return 1;
    if (payload.data[0]!=17 || payload.data[1]!=39 || payload.data[9*MIB-1]) return 2;
    if (payload.count("Kolibri")!=7 || utf8_count_codepoints("hello")!=5) return 3;
    if (payload.counter!=&balance || *payload.counter!=0x100000007L) return 9;
    *payload.counter=99;
    if (balance!=99) return 10;
    if (scratch[0] || scratch[12*MIB-1]) return 4;
    payload.data[9*MIB-1]=88;
    scratch[12*MIB-1]=payload.data[9*MIB-1];
    if (scratch[12*MIB-1]!=88) return 5;
    if (k64_call(10,2,(long)worker,71,0)<0) return 6;
    for (int i=0;i<100 && !done;i++) k64_call(15,0,1,0,0);
    if (done!=71) return 7;
    FILE *fp=fopen("/trace.dat","wb");
    if(!fp || fwrite((const void *)payload.data,1,2,fp)!=2 || fclose(fp)) return 8;
    puts("large globals and imports OK");
    return 0;
}
