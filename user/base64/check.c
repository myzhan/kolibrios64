// Test the same translation unit with exact-size buffers and no C-string input.
#include "base64.h"
#include <assert.h>
#include <stdlib.h>
#include <string.h>

int main(void) {
    const char *vectors[]={"","Zg==","Zm8=","Zm9v","Zm9vYg==","Zm9vYmE=","Zm9vYmFy"};
    for(int i=0;i<=6;i++) {
        char *encoded=malloc(4*((i+2)/3)+1),*decoded=malloc(i+1);
        char *source=malloc(i?i:1);
        memcpy(source,"foobar",i);
        int n=base64_encode(source,encoded,i);
        assert(n==(int)strlen(vectors[i]) && !strcmp(vectors[i],encoded));
        assert(base64_decode(encoded,decoded,n)==i && !memcmp(source,decoded,i) && !decoded[i]);
        free(source);
        free(encoded);
        free(decoded);
    }
    char out[32];
    const char *bad[]={"=","!@==","z","/x==","a=a=","AA=A","QQ==AAA=","AABB/","AAAA====","YWL="};
    for(size_t i=0;i<sizeof(bad)/sizeof(*bad);i++)
        assert(base64_decode(bad[i],out,strlen(bad[i]))==-1);
    assert(base64_decode("   ",out,3)==0 && !out[0]);
    assert(base64_decode("QQ==\n",out,5)==1 && out[0]=='A');
    assert(base64_decode("\0AAA",out,4)==-1);
    assert(base64_decode("////",out,4)==3 && !memcmp(out,"\xff\xff\xff",3));
    return 0;
}
