#pragma once
extern "C" void *memcpy(void *dst,const void *src,unsigned long n) {
    for(unsigned long i=0;i<n;i++) ((byte *)dst)[i]=((const byte *)src)[i];
    return dst;
}
extern "C" void *memset(void *dst,int c,unsigned long n) {
    for(unsigned long i=0;i<n;i++) ((byte *)dst)[i]=c;
    return dst;
}
