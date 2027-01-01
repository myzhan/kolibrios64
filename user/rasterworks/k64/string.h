#ifndef RW_STRING_H
#define RW_STRING_H
void *memset(void *dst, int byte, unsigned long n) {
    unsigned char *p = dst;
    while (n--) *p++ = byte;
    return dst;
}
#endif
