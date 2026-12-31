/* Bind the unchanged 1.01e implementation to the original word sizes.
 * Parse public interfaces first. Pointers, uLong, z_stream, the ioapi
 * callbacks and their file offsets all retain the SDK's LP64 ABI. */
#include <stdio.h>
#include <stdlib.h>
#include <stddef.h>
#include <string.h>
#include <time.h>
#include <errno.h>
#include <zlib.h>
#ifdef K64_MINIUNZ
#include <unzip.h>
#else
#include <zip.h>
#endif

_Static_assert(sizeof(unsigned int) == 4 && sizeof(z_crc_t) == 4,
               "MiniZip requires 32-bit words and zlib CRC table entries");

/* zip.c: the signed cur_pos_inzip temporary is passed to an unsigned
 * seek callback. Widen its ZIP32 bit pattern without sign extension,
 * while leaving native uLong expressions intact. */
#undef ZSEEK
#define ZSEEK(io, stream, offset, origin) \
    ((io).zseek_file((io).opaque, (stream), \
        sizeof(offset) == 4 ? (unsigned int)(offset) : (offset), (origin)))

/* In these implementation files the three state words and the CRC table
 * elements are written as unsigned long, i.e. unsigned int on K64. */
#define long int
#ifdef K64_MINIUNZ
#include <unzip.c>
#else
#include <zip.c>
#endif
#undef long
