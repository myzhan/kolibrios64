/* File access for the command-line tools. libjpeg itself accepts the
 * caller's FILE streams. Keep each batch of pixel or marker bytes local
 * until a full block is ready for the FAT driver. */
#include <stdio.h>
static inline FILE *jpeg_open(const char *path, const char *mode)
{
    FILE *f = fopen(path, mode[0] == 'w' ? "wbx" : mode);
    if (f) setvbuf(f, NULL, _IOFBF, 16384);
    return f;
}
#define fopen jpeg_open
