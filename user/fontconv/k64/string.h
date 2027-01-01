// SPDX-License-Identifier: GPL-3.0-only
#pragma once
#include <stddef.h>
static size_t strlen(const char *s) { return length(s); }
static int strcmp(const char *s,const char *t) {
    while(*s && *s==*t) { ++s; ++t; }
    return (unsigned char)*s-(unsigned char)*t;
}
void *memcpy(void *dst,const void *src,size_t n) {
    for(size_t i=0;i<n;i++) ((byte *)dst)[i]=((const byte *)src)[i];
    return dst;
}
