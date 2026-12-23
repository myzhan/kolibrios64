#ifndef K64_API_H
#define K64_API_H
#include <stddef.h>
long k64_call(long service, long rdi, long rsi, long rdx, long r10);
int k64_write(const char *bytes, size_t length);
#endif
