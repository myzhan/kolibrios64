#include <stdio.h>
extern unsigned long wide_add(unsigned long);

int main(void) {
    unsigned long n = wide_add(4294967303UL);
    printf("wide_add returned %lu\n", n);
    return n == 8589934599UL ? 0 : 1;
}
