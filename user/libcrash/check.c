#include <stdio.h>
#include <string.h>
typedef unsigned char u8;
void crc32_oneshot(void *,const void *,unsigned long long);
void md5_oneshot(void *,const void *,unsigned long long);
void sha256_oneshot(void *,const void *,unsigned long long);
static int hex(const u8*p,int n,const char*w){char s[129];for(int i=0;i<n;i++)sprintf(s+2*i,"%02x",p[i]);s[2*n]=0;return strcmp(s,w)==0;}
int main(void){u8 c[256];crc32_oneshot(c,"123456789",9);if(memcmp(c,"\xcb\xf4\x39\x26",4))return 1;md5_oneshot(c,"abc",3);if(!hex(c,16,"900150983cd24fb0d6963f7d28e17f72"))return 2;sha256_oneshot(c,"abc",3);if(!hex(c,32,"ba7816bf8f01cfea414140de5dae2223b00361a396177a9cb410ff61f20015ad"))return 3;puts("PASS libcrash CRC32 MD5 SHA256 vectors");return 0;}
