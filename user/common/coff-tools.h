// SPDX-License-Identifier: GPL-3.0-or-later
#include <stdint.h>
typedef uint8_t byte;
static char arguments[4096];
static char *paths[2048];
extern long console_out(const char *,long);
extern long load_bounded(const char *,byte *,long);
extern long save_output(const char *,const char *,long);
static unsigned length(const char *s) {
    unsigned i=0;
    while(s[i]) i++;
    return i;
}
static int same(const char *s,const char *t) {
    while(*s && *s==*t) { s++; t++; }
    return *s==*t;
}
static void print(const char *s) {
    long n=length(s);
    while(n) {
        long r=console_out(s,n);
        if(r<=0) return;
        s+=r;
        n-=r;
    }
}
static unsigned u16(const byte *p) { return p[0] | p[1]<<8; }
static unsigned u32(const byte *p) { return u16(p) | u16(p+2)<<16; }
static int split_args(const char *args) {
    int count=0;
    if(!args) return 0;
    char *p=arguments;
    while(*args) {
        while(*args==' ' || *args=='\t') args++;
        if(!*args) break;
        char *word=p;
        int quoted=0;
        while(*args && (quoted || (*args!=' ' && *args!='\t'))) {
            if(*args=='"') quoted=!quoted;
            else {
                if((byte)*args<32 || p>=arguments+sizeof arguments-1) return -1;
                *p++=*args;
            }
            args++;
        }
        if(quoted || p==word) return -1;
        *p++=0;
        paths[count++]=word;
    }
    return count;
}

enum { COFF_I386=0x14c, COFF_AMD64=0x8664 };
/* binutils/bfd/coff-i386.c includes both PE and GNU byte/word fixups.
   In particular, 15 is a one-byte R_RELBYTE here, not an AMD64 PAIR. */
static inline unsigned i386_width(unsigned type) {
    switch(type) {
    case 13: case 15: case 18: return 1;  /* SECREL7, RELBYTE, PCRBYTE */
    case 1: case 2: case 9: case 10: case 16: case 19: return 2;
    case 6: case 7: case 11: case 12: case 17: case 20: return 4;
    default: return 0;
    }
}

// In a COFF overflow record the first count includes the record itself.
// A plain count of 65535 without the overflow flag is still a regular table.
enum { RELOC_OVERFLOW=0x01000000 };
static int relocation_table(const byte *file,unsigned size,const byte *section,
                            unsigned header_end,unsigned *offset,unsigned *count) {
    unsigned pos=u32(section+24),n=u16(section+32);
    if(u32(section+36)&RELOC_OVERFLOW) {
        if(n!=65535 || pos<header_end || pos>size || size-pos<10) return 0;
        const byte *marker=file+pos;
        if(u32(marker)<65536 || u32(marker+4) || u16(marker+8)) return 0;
        n=u32(marker)-1;
        pos+=10;
    }
    if(n && (pos<header_end || pos>size || n>(size-pos)/10)) return 0;
    *offset=pos;
    *count=n;
    return 1;
}
