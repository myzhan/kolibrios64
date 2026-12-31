/* KolibriOS64 adaptation of the KolibriOS port of Info-ZIP UnZip 6.0.
 * This is an independent port. See the accompanying LICENSE. */
#include <stdio.h>
#include <string.h>

int uz_main(int argc, char **argv);
int main(int argc, char **argv) {
    if (argc == 1 || (argc == 2 && (!strcmp(argv[1], "-v") ||
        !strcmp(argv[1], "-h") || !strcmp(argv[1], "-hh"))))
        puts("KolibriOS64 x86-64 port, based on UnZip 6.0 (see LICENSE)");
    return uz_main(argc, argv);
}
