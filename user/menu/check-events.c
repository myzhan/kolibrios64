// Assemble check-events.asm to a temporary file. Pass it as argv[1] to
// this x86-64 host executable (on macOS compile using clang -arch x86_64).
#include <assert.h>
#include <stdio.h>
#include <sys/mman.h>

int main(int argc, char **argv) {
    assert(argc==2);
    FILE *f=fopen(argv[1],"rb");
    assert(f);
    unsigned char *image=mmap(NULL,4194304,PROT_READ|PROT_WRITE,MAP_PRIVATE|MAP_ANON,-1,0);
    assert(image!=MAP_FAILED);
    size_t n=fread(image,1,2097152,f);
    fclose(f);
    assert(n>4 && n<2097152);
    unsigned entry;
    __builtin_memcpy(&entry,image+n-4,4);
    assert(entry<n);
    assert(mprotect(image,2097152,PROT_READ|PROT_EXEC)==0);
    int (*play)(const char *)=(int (*)(const char *))(image+entry);
    assert(play("\x00\xff")==1);                     // lost focus
    assert(play("\x50\xd0\x00\xff")==2);             // release before focus loss
    assert(play("\x50\x4d\x01\x01\xff")==4);         // Esc pops, then closes
    assert(play("\xfe\xff")==1);                     // outside press without focus change
    assert(play("\x50\x4d\xfe\xff")==3);             // outside press with submenu
    return 0;
}
