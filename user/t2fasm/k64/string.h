#pragma once
#include <stddef.h>
extern "C" {
    void *memmove(void *dst,const void *src,size_t n);
    void *memcpy(void *dst,const void *src,size_t n);
}
inline size_t strlen(const char *s) {
    size_t n=0;
    while(s[n]) n++;
    return n;
}
inline char *strcpy(char *dst,const char *src) {
    return static_cast<char *>(memcpy(dst,src,strlen(src)+1));
}
