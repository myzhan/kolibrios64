#include <stdlib.h>

/* e80.c assumes every allocation succeeds. Zero the Spectrum RAM at
   power-on and stop safely if either a screen or RAM allocation fails. */
static void *e80_allocate(size_t size)
{
    void *p = size==65536 ? calloc(1,size) : malloc(size);
    if (!p) exit(1);
    return p;
}
#define malloc e80_allocate
