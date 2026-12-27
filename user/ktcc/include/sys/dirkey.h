#ifndef K64_SYS_DIRKEY_H
#define K64_SYS_DIRKEY_H
#include <kolibri.h>
#include <stdint.h>

/* Original 30.3 takes two adjacent inline fields, independent of pointer
 * size. The key is copied literally. K64 requires a valid UTF-8 root name. */
typedef struct {
    char key[64];
    char path[64];
} ksys_dir_key_t;

static inline int _ksys_set_kernel_dir(ksys_dir_key_t *table)
{
    if ((uintptr_t)table < 4096 || (intptr_t)table < 0) return -11;

    /* Never let an unterminated field borrow bytes from its neighbour.
     * Reject truncation before publishing the one session-wide binding. */
    char key[64];
    unsigned n = 0;
    while (n < sizeof(key) && table->key[n]) {
        key[n] = table->key[n];
        ++n;
    }
    if (!n || n == sizeof(key)) return -1;
    key[n] = 0;

    /* The original path is CP866, e.g. "HD0/1", without the initial '/'.
     * Accept native path tags before or after '/' as in the file API.
     * The kernel decodes the tagged input and checks the physical target. */
    const unsigned char *p = (const unsigned char *)table->path;
    unsigned slash = p[0] == '/', pos = slash;
    unsigned encoding = 1;
    if (p[pos] >= 1 && p[pos] <= 3) encoding = p[pos++];
    unsigned width = encoding == 2 ? 2 : 1;
    unsigned end = pos;
    for (;;) {
        if (end + width > sizeof(table->path)) return -1;
        if (!p[end] && (width == 1 || !p[end+1])) break;
        end += width;
    }
    if (!slash && end == pos) return -1;

    /* A numeric volume is already absolute. The kernel accepts /<tag>name
     * and /<tag>/name for all three encodings, including unaligned UTF-16. */
    int volume = !slash && end-pos >= 3*width && p[pos] >= '0' && p[pos] <= '9'
        && p[pos+width] == ':' && p[pos+2*width] == '/'
        && (width == 1 || !(p[pos+1] | p[pos+3] | p[pos+5]));
    unsigned char path[66];
    n = 0;
    if (!volume) path[n++] = '/';
    path[n++] = encoding;
    while (pos < end + width) path[n++] = p[pos++];

    /* Select 30.3 compatibility so SearchAP's "kolibrios" key can bind
     * independently of /k. The original call specified no status. Return
     * the native result, including -4 for collisions and -12 if busy. */
    return k64_call(13, 186, (long)key, (long)path, 0x3033444b);
}
#endif
