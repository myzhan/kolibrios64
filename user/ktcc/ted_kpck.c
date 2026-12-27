/* Joined with the 7-Zip SDK and KPack decoder by gen-ktcc.py. */
#include <stdlib.h>
#include "filters.h"

char *ted_unpack(Byte *in, unsigned bytes, unsigned *length)
{
    if (bytes < 16) return NULL;
    unsigned size = load32(in + 4), method = load32(in + 8);
    if (!size || size > 0x7fffffff || (method != 1 && method != 65 && method != 129))
        return NULL;
    unsigned footer = method == 1 ? 0 : 5;
    if (bytes < 16 + footer) return NULL;
    Byte *out = malloc(size + 1);
    if (!out) return NULL;
    for (int i = 0; i < 2; ++i) {
        Byte b = in[12+i];
        in[12+i] = in[15-i];
        in[15-i] = b;
    }
    if (!decode_kp(out, size, in + 11, bytes - 11 - footer) ||
        (footer && !restore(out, size, method == 129, load32(in + bytes - 5), in[bytes - 1]))) {
        free(out);
        return NULL;
    }
    *length = size;
    return (char *)out;
}
