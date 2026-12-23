// Run check.c through a locally built K64LIB02 on an x86-64 host.
// Map only a trusted local build, just as for a host shared library.
#include <assert.h>
#include <fcntl.h>
#include <stdint.h>
#include <string.h>
#include <sys/mman.h>
#include <sys/stat.h>
#include <unistd.h>

static const unsigned char *image;
static void *resolve(const char *name) {
    const uint32_t *table = (const uint32_t *)image;
    for (unsigned i=0; i<table[3]; i++) {
        unsigned entry = table[8+2*i], label = table[9+2*i];
        assert(entry>=table[7] && entry<table[2]);
        assert(label>=32+table[3]*8 && label<table[7]);
        assert(memchr(image+label, 0, table[7]-label));
        if (!strcmp(name,(const char *)image+label)) return (void *)(image+entry);
    }
    assert(0 && "missing export");
    return NULL;
}

#define main check_vectors
#include "check.c"
#undef main

#define FORWARD(name, args, params) \
    void name args { ((void (*) args)resolve(#name)) params; }
#define API(name) \
    FORWARD(name##_init,(void *c),(c)) \
    FORWARD(name##_update,(void *c,const void *p,Length n),(c,p,n)) \
    FORWARD(name##_oneshot,(void *c,const void *p,Length n),(c,p,n))
#define STREAM(name) API(name) FORWARD(name##_finish,(void *c),(c))
STREAM(crc32)
STREAM(md5)
STREAM(sha2_224)
STREAM(sha2_256)
API(sha256)
FORWARD(sha256_finish,(void *c,void *out),(c,out))

int main(int argc,char **argv) {
    assert(argc==2);
    int fd=open(argv[1],O_RDONLY);
    struct stat st;
    assert(fd>=0 && !fstat(fd,&st) && st.st_size>=32 && st.st_size<=65536);
    image=mmap(NULL,st.st_size,PROT_READ|PROT_EXEC,MAP_PRIVATE,fd,0);
    close(fd);
    assert(image!=MAP_FAILED && !memcmp(image,"K64LIB02",8));
    const uint32_t *h=(const uint32_t *)image;
    assert(h[2]==st.st_size && h[3]==20 && h[7]>=32+8*h[3] && h[7]<h[2]);
    assert(h[4]==h[2] && h[5]==h[2] && !h[6]);
    int status=check_vectors();
    munmap((void *)image,st.st_size);
    return status;
}
