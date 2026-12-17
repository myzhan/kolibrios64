// Isolated host tests for the native Libs v2 handles and registry.
#include "array.c"
#include "library.c"
#include <stdlib.h>
#include <string.h>
#include <stdio.h>
#include <assert.h>
static int fail,live,opened;
long native_call(long n,long a,long b,long c,long d) {
 assert(n==10);
 if(a==48) { if(fail) return -1; live++; return (long)malloc(b); }
 if(a==49) {live--;free((void*)b);return 0;}
 if(a==23) {assert(!strcmp((char*)b,"/LIB/ARRAY.K64")); opened++;return 1;}
 if(a==24) return (long)&key_integer_get;
 if(a==25) {opened--;return 0;}
 abort();
}
long export_name(long h,unsigned n,char *s) {
 if(n==0) {strcpy(s,"array.key_integer_get"); return strlen(s);}
 return -3;
}
int main(void) {
 Array *a=0;
 assert(hash_string("abcd")==0x61626364 && hash_binary("ab\0c",4)==0x61620063);
 assert(key_integer_set(&a,0,&a));
 assert(key_string_set(&a,"",&a));
 assert(key_binary_set(&a,0,(void*)55,0));
 assert(array_count(&a)==3);
 assert(key_integer_set(&a,0,(void*)44));
 assert(array_count(&a)==3 && key_integer_get(&a,0)==(void*)44);
 assert(key_string_get(&a,"")==&a && key_binary_get(&a,0,0)==(void*)55);
 for(unsigned i=1;i<190;i++) assert(key_integer_set(&a,i,(void*)(0x100000000ul+i)));
 fail=1;
 assert(!key_integer_set(&a,190,(void*)33));
 assert(array_count(&a)==192);
 fail=0;
 for(unsigned i=190;i<8192;i++) assert(key_integer_set(&a,i,(void*)(0x100000000ul+i)));
 for(unsigned i=1;i<8192;i++) assert(key_integer_get(&a,i)==(void*)(0x100000000ul+i));
 assert(array_count(&a)==8194);
 array_free(&a);
 assert(!a && !live);
 assert(load_module("array") && load_module("ARRAY") && opened==1);
 assert(get("array.key_integer_get")==&key_integer_get && !get("missing"));
 close_all();
 assert(!live && !opened);
 puts("PASS Libs v2: integer/string/embedded binary, 64-bit data, growth failure, duplicate load and registry cleanup");
}
