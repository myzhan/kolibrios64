/* The same source is linked with the CRT, libc.a, direct newlib objects
   and libtcc's embedded runtime. Search expectations come from Python. */
#include <stdio.h>
#include <stdlib.h>
#include <strings.h>
#include <unistd.h>
#include <kolibri.h>

#define CHECK(test) do { if (!(test)) { printf("bytes line %d sample %d\n",__LINE__,sample); return 1; } } while (0)

int main(void) {
    int sample=0;
    unsigned char *p=malloc(8192), *q=malloc(8192);
    CHECK(sizeof(long)==8 && p && q);
    FILE *f=fopen("/cases","rb");
    CHECK(f);
    for (;sample<2048;sample++) {
        int row[4];
        CHECK(fread(row,sizeof row,1,f)==1);
        int n=row[0], k=row[1];
        /* The terminator is the last byte of each mapped block. */
        char *s=(char *)p+8191-n, *a=(char *)q+8191-k;
        CHECK(fread(s,1,n+1,f)==n+1 && fread(a,1,k+1,f)==k+1);
        CHECK(memmem(s,n,a,k)==(row[2]<0 ? NULL : s+row[2]));
        CHECK(strcasestr(s,a)==(row[3]<0 ? NULL : s+row[3]));
    }
    CHECK(fgetc(f)==EOF && !fclose(f));
    /* Search from both ends without committing the intervening 4 GiB.
       An implementation truncating n to 32 bits sees a different match. */
    size_t hinge=1UL<<32, n=hinge+64;
    unsigned char *span=k64_reserve(n);
    CHECK(span);
    span[56]=span[n-8]=0xf7;
    CHECK(memrchr(span,0xf7,n)==span+n-8);
    CHECK(memrchr(span,0xf7,n-1)==span+n-8);
    CHECK(memmem(span,n,"\0\0",2)==span);
    CHECK(!memmem(span,64,span,n));
    CHECK(mempcpy(span+hinge-2,"ABCD",4)==span+hinge+2);
    CHECK(memmem(span+hinge-32,64,"ABCD",4)==span+hinge-2);
    free(span);
    for (sample=0;sample<128;sample++) {
        size_t n=sample;
        for (int off=0;off<8;off++) {
            unsigned char *src=p+off, *dst=q+8+off;
            memset(src,0x7c,n);
            src[n]=255;
            memset(q,0x55,152);
            CHECK(rawmemchr(src,-1)==src+n && !memrchr(src,255,n));
            CHECK(memrchr(src,511,n+1)==src+n);
            if (n) CHECK(memrchr(src,0x7c,n)==src+n-1);
            CHECK(mempcpy(dst,src,n)==dst+n);
            CHECK(!bcmp(dst,src,n) && dst[-1]==0x55 && dst[n]==0x55);
            src[n]=0;
            CHECK(stpcpy((char *)dst,(char *)src)==(char *)dst+n);
            CHECK(!memcmp(dst,src,n+1) && dst[n+1]==0x55);
            CHECK(stpncpy((char *)dst,(char *)src,n+4)==(char *)dst+n);
            CHECK(!dst[n+1] && !dst[n+2] && !dst[n+3] && dst[n+4]==0x55);
            CHECK(stpncpy((char *)dst,(char *)src,n)==(char *)dst+n);
        }
    }
    char b[16]="012345";
    bcopy(b,b+2,4);
    CHECK(!strcmp(b,"010123"));
    bzero(b+2,2);
    CHECK(!memcmp(b,"01\0\0" "23",6));
    explicit_bzero(b,6);
    CHECK(!memcmp(b,"\0\0\0\0\0",6));
    CHECK(strlcpy(b,"abCd",4)==4 && !strcmp(b,"abC"));
    CHECK(strlcat(b,"dEfg",6)==7 && !strcmp(b,"abCdE"));
    CHECK(strlcat(b,"z",2)==3 && !strcmp(b,"abCdE"));
    CHECK(strlcpy(b,"hi",0)==2 && !strcmp(b,"abCdE"));
    CHECK(strlwr(b)==b && !strcmp(b,"abcde"));
    CHECK(strupr(b)==b && !strcmp(b,"ABCDE"));
    CHECK(strchrnul(b,'Z')==b+5 && strchrnul(b,'B')==b+1);
    CHECK(index(b,'A')==b && rindex(b,'E')==b+4);
    swab("01234",b,5);
    CHECK(!memcmp(b,"1032\0",5));
    char *s=strndup("a::b,c!",6), *cursor=s;
    CHECK(s && !strcmp(s,"a::b,c"));
    CHECK(!strcmp(strsep(&cursor,":,"),"a"));
    CHECK(!strcmp(strsep(&cursor,":,"),""));
    CHECK(!strcmp(strsep(&cursor,":,"),"b"));
    CHECK(!strcmp(strsep(&cursor,":,"),"c"));
    CHECK(!cursor && !strsep(&cursor,":,"));
    cursor=b;
    b[0]=0;
    CHECK(!strsep(&cursor,":,") && !cursor);
    free(s);
    free(q);
    free(p);
    puts("byte string checks passed");
    return 0;
}
