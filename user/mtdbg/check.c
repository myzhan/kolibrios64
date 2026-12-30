// Assemble check-parser.asm with fasm2 and pass that file as argv[1].
// Compile for x86-64 (clang -arch x86_64 on Apple Silicon).
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/mman.h>
#include "mtdbg.c"

static int (*parse)(const char *,const Symbol *,Word *);
int evaluate(const char *s,const Symbol *table,Word *value) { return parse(s,table,value); }
static Byte sample_file[9*1024*1024+16];
static long sample_length(const char *name);
static HistoryEntry blocks[2][HISTORY_PER_PAGE];
static int allocated;
static const char *file_data;
static long file_size,file_pos;
static char large_map[2500000];
static int fail_alloc;
unsigned pixels[W*H];
void draw_text(int x,int y,unsigned ink,const char *s) {
    (void)ink;
    assert(x>=0 && y>=0 && y+16<=H && x+(int)strlen(s)*8<=W);
}
void present(int w,int h) { assert(w==W && h==H); }
unsigned key_event(void) { return 0x100; }
long native_call(long n,long a,long b,long c,long d) {
    (void)b; (void)c; (void)d;
    if (n==4) {
        if (equal((const char *)a,"map")) file_data=".text\n  0x100400018 main\r\n.debug\n0x52 skipped\n.data\n0x100400100 data\n";
        else if (equal((const char *)a,"obj.v1/app.dbg"))
            file_data="0x100400020 later\n0x100400018 first\n0x100400018 app.c:3\n";
        else if (equal((const char *)a,"obj.v1/app.map")) file_data="0x100400018 fallback";
        else if (equal((const char *)a,"wide")) file_data=large_map;
        else if (equal((const char *)a,"binary")) file_data="0x7 part\0broken";
        else if (equal((const char *)a,"empty")) file_data=".debug\n0x1 ignored\n";
        else {
            file_data=(const char *)sample_file;
            file_pos=0;
            file_size=sample_length((const char *)a);
            return file_size<0?-3:3;
        }
        file_size=equal((const char *)a,"binary")?15:strlen(file_data);
        file_pos=0;
        return 3;
    }
    if (n==7) return file_pos=c==2?file_size:0;
    if (n==5) {
        long chunk=file_size-file_pos;
        if (chunk>32768) chunk=32768;
        assert(chunk<=c);
        memcpy((void *)b,file_data+file_pos,chunk);
        file_pos+=chunk;
        return chunk;
    }
    if (n==6) return 0;
    if (n==10 && a==49) { free((void *)b); return 0; }
    if (n==10 && a==48 && b!=4096) {
        if (fail_alloc && !--fail_alloc) return -2;
        return (long)malloc(b);
    }
    if (n==10 && a==48) {
        assert(b==4096);
        return allocated<2 ? (long)blocks[allocated++] : -1;
    }
    if (n==15) return 1;
    return -1;
}
static long sample_length(const char *name) {
    Byte *dst=sample_file;
    const Byte sample[]="K64APP01\x18\0\0\0\x18\0\0\0\0\0\0\0\0\0\0\0"
        "\x48\x83\xe4\xf0\xb8\x01\0\0\0\x0f\x05\xc3";
    if (equal(name,"segment") || equal(name,"bad_entry") || equal(name,"bad_rx") ||
        equal(name,"bad_rw") || equal(name,"bad_imports") || equal(name,"bad_bss")) {
        unsigned rx=9*1024*1024;
        unsigned h[]={48,64,5,0,0,0,0,0,rx,GLOBAL_LIMIT};
        if (equal(name,"bad_entry")) h[1]=rx;
        if (equal(name,"bad_rx")) h[8]--;
        if (equal(name,"bad_rw")) h[9]=3;
        if (equal(name,"bad_imports")) h[4]=1;
        if (equal(name,"bad_bss")) h[9]++;
        memcpy(dst,"K64APP01",8);
        memcpy(dst+8,h,sizeof h);
        dst[64]=0xc3;
        memcpy(dst+rx,"INIT",4);
        return rx+4;
    }
    if (equal(name,"compact") || equal(name,"wrong_copy") || equal(name,"not_ktcc")) {
        // A minimal compact KTCC startup, with no outer -stack header.
        const unsigned meta[]={24,40,1,0,0,0,224,4};
        memset(dst,0,228);
        memcpy(dst,"K64APP01",8);
        memcpy(dst+8,meta,sizeof meta);
        memcpy(dst+40,"\xfc\x48\x83\xe4\xf0\x49\x89\xfc",8);
        Word destination=0x100600000UL;
        memcpy(dst+66,&destination,8);
        dst[80]=0xf3; dst[81]=0xa4;
        memcpy(dst+224,"TEST",4);
        if (equal(name,"wrong_copy")) dst[36]=8;
        if (equal(name,"not_ktcc")) dst[40]=0x90;
        return 228;
    }
    if (equal(name,"obj.v1/app.bin")) {
        memcpy(dst,sample,sizeof sample);
        return sizeof sample-1;
    }
    if (equal(name,"stack") || equal(name,"stack_big") ||
        equal(name,"stack_zero") || equal(name,"stack_odd")) {
        unsigned h[]={48,48,13,0,0,0,0,128*1024*1024,4096,32};
        if (equal(name,"stack_big")) h[7]+=4096;
        if (equal(name,"stack_zero")) h[7]=0;
        if (equal(name,"stack_odd")) h[7]=4095;
        memcpy(dst,"K64APP01",8);
        memcpy(dst+8,h,sizeof h);
        dst[48]=0xc3;
        return 4096;
    }
    if (equal(name,"bad_flags")) {
        memcpy(dst,sample,sizeof sample);
        ((Byte *)dst)[16]=4;
        return sizeof sample-1;
    }
    if (equal(name,"longfile")) {
        memset(dst,0x90,400);
        memcpy(dst,sample,sizeof sample-1);
        return 400;
    }
    if (equal(name,"image") || equal(name,"bad")) {
        memcpy(dst,sample,sizeof sample);
        return equal(name,"image") ? sizeof sample-1 : 24;
    }
    return -3;
}
static void run(const char *s) { char cmd[128]; strcpy(cmd,s); assert(!command(cmd)); }
static void result(const char *expr,Word n) {
    Word value=0;
    assert(expression(expr,&value));
    assert(value==n);
}

int main(int argc,char **argv) {
    assert(argc==2);
    FILE *f=fopen(argv[1],"rb");
    assert(f);
    void *mem=mmap(NULL,16384,PROT_READ|PROT_WRITE,MAP_PRIVATE|MAP_ANON,-1,0);
    assert(mem!=MAP_FAILED);
    size_t count=fread((Byte *)mem+16,1,16368,f);
    assert(count && count<16368);
    fclose(f);
    assert(!mprotect(mem,16384,PROT_READ|PROT_EXEC));
    parse=(void *)((Byte *)mem+16);
    mtdbg_main("image");
    assert(base==0x100400000 && entry==base+24 && offset==24 && size==36);
    result("1 + 2 * 3",7);
    result("(10 + 2)*4",72);
    result("0xffffFFFFffffFFFF/3",~0UL/3);
    result("-10 + 2",0UL-14);
    result("entry - base",24);
    result("$",entry);
    Word n;
    assert(evaluate("1/(2-2)",symbols,&n)==2);
    assert(evaluate("10000000000000000",symbols,&n)==1);
    assert(evaluate("(((((((((((((((((((((((((((((((((1",symbols,&n)==1);
    assert(evaluate("1+",symbols,&n)==1);
    assert(evaluate("10+()",symbols,&n)==1);
    char *dest=large_map;
    for (int i=0;i<70000;++i) dest+=snprintf(dest,large_map+sizeof large_map-dest,"0x%lx sym%d\r\n",0x400000000UL+i,i);
    run("load-symbols wide");
    assert(map_end==70004);
    result("sym69999",0x400000000UL+69999);
    location(0x400000000UL+69999,22); assert(equal(line,"sym69999"));
    location(0x400000000UL+999,22); assert(equal(line,"sym999"));
    run("load-symbols missing");
    run("load-symbols binary");
    run("load-symbols empty");
    fail_alloc=2;
    run("load-symbols map");
    result("sym69999-sym0",69999);
    run("load-symbols map");
    result("main+4",entry+4);
    result("data-main",0xe8);
    assert(!expression("skipped",&n));
    run("D main+2"); render(); assert(offset==26 && !code);
    run("load bad_flags"); assert(offset==26 && !code && size==36);
    run("load bad"); assert(offset==26 && !code && size==36);
    run("U entry"); render(); assert(offset==24 && code && following==size);
    run("u 9999"); assert(offset==24);
    run("reload"); assert(!expression("main",&n));
    begin(""); assert(instruction(image+24,12,entry)==4 && equal(line,"and rsp, -10"));
    begin(""); assert(instruction(image+33,2,entry)==2 && equal(line,"syscall"));
    for (int op=0; op<256; ++op) {
        const Byte byte=op;
        begin(""); assert(instruction(&byte,1,0)==1);
    }
    run("load obj.v1/app.bin");
    assert(map_end==7 && !expression("fallback",&n));
    result("app.c:3",entry);
    assert(!near_symbol(entry-1));
    location(entry,22); assert(equal(line,"first"));
    location(entry+7,22); assert(equal(line,"first+0x7"));
    location(entry+8,22); assert(equal(line,"later"));
    begin(""); assert(instruction((Byte *)"\xe8\x03\0\0\0",5,entry)==5);
    assert(equal(line,"call 0000000100400020 <later>"));
    fail_alloc=2;
    run("load-symbols map");
    location(entry,22); assert(equal(line,"first"));
    run("load compact"); assert(rx_bytes==224 && base+rw_offset==0x100600000UL);
    run("d 100600000"); render();
    assert(!memcmp(image_row(offset),"TEST\0\0\0\0",8));
    key(0x4900); assert(offset==rw_offset);
    run("d 1007eefff"); render();
    assert(following==rw_offset+global_bytes && !*image_row(offset));
    run("d 1007ef000"); assert(offset+1==following);
    run("load wrong_copy"); run("d 100600000"); assert(!global_bytes && offset==40);
    run("load not_ktcc"); run("d 100600000"); assert(!global_bytes && offset==40);
    run("load stack"); assert(entry==0x400000030UL && map_end==4);
    run("load stack_big"); run("load stack_zero"); run("load stack_odd");
    assert(equal(path,"stack") && entry==0x400000030UL);
    run("load segment");
    assert(size==9*1024*1024+4 && entry==0x400000040UL && base==0x400000000UL);
    run("d 408000000"); render();
    assert(offset==GLOBAL_OFFSET && following==offset+IMAGE_ROWS*16);
    assert(!memcmp(image_row(offset),"INIT\0\0\0\0",8));
    key(0x4900); assert(offset==GLOBAL_OFFSET);
    key(0x5100); render(); assert(offset==GLOBAL_OFFSET+IMAGE_ROWS*16);
    key(0x4900); assert(offset==GLOBAL_OFFSET);
    run("d 417ffffff"); render(); assert(following==GLOBAL_OFFSET+GLOBAL_LIMIT);
    assert(*image_row(offset)==0);
    run("d 418000000"); assert(offset==GLOBAL_OFFSET+GLOBAL_LIMIT-1);
    run("u entry"); render(); result("$",0x400000040UL);
    run("load bad_entry"); run("load bad_rx"); run("load bad_rw");
    run("load bad_imports"); run("load bad_bss");
    assert(offset==64 && code && base==0x400000000UL && global_bytes==GLOBAL_LIMIT);
    run("load longfile"); render(); key(0x5100);
    assert(offset==44);
    render(); key(0x4900); assert(offset==24);
    for (int i=0;i<120;i++) key('a');
    assert(caret==COLS && len==COLS);
    render();
    key(0x100); assert(!len);
    key('?'); key(' '); key('1'); key(0x1c00);
    key(0x4800); assert(equal(input,"? 1"));
    key(0x4b00); key('2'); assert(equal(input,"? 21"));
    key(0xe00); assert(equal(input,"? 1"));
    key(0x5000); assert(!len);
    for (unsigned i=1;i<2*HISTORY_PER_PAGE;i++) {
        len=caret=snprintf(input,sizeof input,"? %x",i);
        key(0x1c00);
    }
    assert(allocated==2);
    HistoryEntry *end=latest;
    key('?'); key(' '); key('f'); key(0x1c00);
    assert(latest==end); // failed allocation preserves the old chain
    key('a'); key('b'); key(0x4b00);
    key(0x5000); assert(equal(input,"ab") && caret==1);
    for (unsigned i=0;i<2*HISTORY_PER_PAGE+1;i++) key(0x4800);
    assert(browsing==blocks[0] && equal(input,"? 1"));
    for (unsigned i=0;i<2*HISTORY_PER_PAGE;i++) key(0x5000);
    assert(!browsing && equal(input,"ab") && caret==1);
    key('x'); assert(equal(input,"axb"));
    return 0;
}
