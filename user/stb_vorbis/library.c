/* Native port of contrib/media/stb_vorbis/libvorbis.c. */
#include "vorbis_io.h"
#include <string.h>
#include "qsort.c"

extern double cos(double),sin(double),ldexp(double,int);
enum { EOF=-1, SEEK_SET=0, SEEK_END=2 };
#define fopen(name,mode) NULL
#define fclose(file) ((void)0)

static long ftell(FILE *f) { return f->pos; }
static int fseek(FILE *f,long offset,int origin) {
    if (origin==SEEK_END) offset+=f->size;
    if (offset<0 || offset>f->size) return -1;
    if (offset<f->begin || offset>f->end) {
        if (!f->seek(f->user,offset)) return -1;
        f->begin=f->end=offset;
    }
    f->pos=offset;
    return 0;
}
static int fgetc(FILE *f) {
    if (f->pos==f->end) {
        f->begin=f->pos;
        f->end+=f->read(f->user,f->data,sizeof(f->data));
        if (f->pos==f->end) return EOF;
    }
    return f->data[f->pos++-f->begin];
}
static size_t fread(void *out,size_t n,size_t count,FILE *f) {
    unsigned char *p=out;
    for (size_t i=0;i<count;i++) {
        for (size_t j=0;j<n;j++) {
            int c=fgetc(f);
            if (c==EOF) return i;
            *p++=c;
        }
    }
    return count;
}
#include "stb_vorbis.c"
