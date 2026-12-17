// Assemble check-convert.asm using fasm2, then pass its path to this
// x86-64 executable. On Apple Silicon compile using clang -arch x86_64.
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <string.h>
#include <sys/mman.h>

static int (*convert)(const char *,unsigned,uint64_t *,char *);

static void decimal(const char *s) {
    for (int mode=0; mode<2; mode++) {
        char result[33];
        uint64_t got=~0ULL, expected=0;
        if (mode) {
            double d=strtod(s,NULL);
            memcpy(&expected,&d,8);
        } else {
            float f=strtof(s,NULL);
            memcpy(&expected,&f,4);
        }
        assert(!convert(s,mode,&got,result));
        assert(got==expected && !strcmp(s,result));
    }
}
static void reverse(const char *s, unsigned raw, const char *expected) {
    uint64_t bits=0;
    char text[33];
    assert(!convert(s,2,&bits,text));
    if (bits!=raw || strcmp(text,expected)) {
        fprintf(stderr,"%s: expected %08x %s, got %llx %s\n",s,raw,expected,(unsigned long long)bits,text);
        abort();
    }
}
static void invalid(const char *s,unsigned mode) {
    uint64_t bits=123;
    char text[33];
    assert(convert(s,mode,&bits,text)==1 && bits==123);
}
int main(int argc,char **argv) {
    assert(argc==2);
    FILE *f=fopen(argv[1],"rb");
    assert(f);
    char *m=mmap(NULL,16384,PROT_READ|PROT_WRITE,MAP_PRIVATE|MAP_ANON,-1,0);
    assert(m!=MAP_FAILED);
    size_t n=fread(m+16,1,16368,f);
    assert(n>0 && n<16368);
    fclose(f);
    assert(!mprotect(m,16384,PROT_READ|PROT_EXEC));
    convert=(void *)(m+16);
    decimal("0"); decimal("-0"); decimal("1.25"); decimal(" -1.25 ");
    decimal("3.141592653589793"); decimal("-9.125e+12"); decimal(".125");
    decimal("123456789012345678"); decimal("1e-45"); decimal("1e-324");
    decimal("1.7976931348623157E308"); decimal("1e999"); decimal("1e-999");
    reverse("0x3fa00000",0x3fa00000,"1.25");
    reverse("1067450368",0x3fa00000,"1.25");
    reverse("-1082130432",0xbf800000,"-1");
    reverse("0X80000000",0x80000000,"-0");
    reverse("0x3dcccccd",0x3dcccccd,"0.1");
    reverse("0x7f800000",0x7f800000,"Inf");
    reverse("0xff800000",0xff800000,"-Inf");
    reverse("0x7fc00000",0x7fc00000,"NaN");
    reverse("1",1,"1.40129846e-45");
    reverse("0x7f7fffff",0x7f7fffff,"3.40282347e+38");
    invalid(".",0); invalid("12..9",1); invalid("1e",0); invalid("x",0);
    invalid("1234567890123456789",1); invalid("0x",2); invalid("0x1g",2);
    invalid("4294967296",2); invalid("-2147483649",2); invalid("-",2);
    invalid("+",2); invalid("23 4",2); invalid("",0);
    return 0;
}
