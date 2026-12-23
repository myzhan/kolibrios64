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
    strcpy(buffer, greeting);
    for (int i = 1; i <= LIMIT; ++i) total += i;
    puts(buffer);
    free(buffer);
    printf("sum = %lu\r\n", total);
    if (argc > 1) puts(argv[1]);
    return 0;
}
