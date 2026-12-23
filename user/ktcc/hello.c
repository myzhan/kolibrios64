#include <stdio.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>

#ifndef LIMIT
#define LIMIT 10
#endif

static char *greeting = "Hello from KolibriOS64";
static uint64_t total;

int main(int argc, char **argv) {
    char *buffer = malloc(80);
    if (!buffer || sizeof(void *) != 8 || sizeof(uint64_t) != 8) return 1;
    /* Packed signed coordinates must truncate before sign extension. */
    volatile uint64_t packed = 0x123456780023ff80UL;
    if ((short)packed != -128 || (signed char)packed != -128 ||
        (unsigned short)packed != 65408 || (short)(packed >> 16) != 35) return 2;
    strcpy(buffer, greeting);
    for (int i = 1; i <= LIMIT; ++i) total += i;
    puts(buffer);
    free(buffer);
    printf("sum = %lu\r\n", total);
    if (argc > 1) puts(argv[1]);
    return 0;
}
