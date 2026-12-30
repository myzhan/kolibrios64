#ifndef K64_SYS_CLIPBOARD_H
#define K64_SYS_CLIPBOARD_H
#include <sys/ksys.h>
#include <string.h>

/* Function 54 from KTCC's libc.obj/include/sys/ksys.h. The KTCC type
 * numbers differ from the C-- clipboard container enumeration. Additional
 * native formats keep their type numbers on both sides of this API. */
enum KSYS_CLIP_ENCODING {
    KSYS_CLIP_UTF8 = 0, KSYS_CLIP_CP866 = 1, KSYS_CLIP_CP1251 = 2,
    KSYS_CLIP_KOI8R = 3
};
enum KSYS_CLIP_TYPES {
    KSYS_CLIP_TEXT = 0, KSYS_CLIP_IMAGE = 1, KSYS_CLIP_RAW = 2,
    KSYS_CLIP_FILES = 3, KSYS_CLIP_TEXT_BLOCK = 4
};
#define KSYS_CLIP_MAX_BYTES (8*1024*1024)
#define KSYS_CLIP_MAX_IMAGE_BYTES (64*1024*1024)

/* Publish a BGR24 rectangle of the current process's existing capture.
 * All zero arguments select the whole capture. Preserve the snapshot
 * for subsequent crops or file saves. */
static inline long k64_clip_capture(unsigned x, unsigned y, unsigned w, unsigned h)
{
    if ((x | y | w | h) > 65535u) return -1;
    return k64_call(13, 223, x | (y << 16), w | (h << 16), 0);
}

static inline int _ksys_clip_num(void)
{
    long count = k64_clip_count(NULL);
    return count < 0 ? -1 : (int)count;
}

/* ANIMAGE and IconEdit store the whole 28-byte header before their BGR
 * pixels. Also allow the extended container with explicit palette and
 * pixel offset/length fields. Never dereference offsets supplied by a slot. */
static inline int __ksys_clip_image(const char *data, unsigned bytes)
{
    uint32_t h[9];
    if (bytes < 28) return 0;
    memcpy(h, data, 28);
    if (h[1] != KSYS_CLIP_IMAGE || !h[2] || !h[3] || h[2] > bytes || h[3] > bytes)
        return 0;
    if (h[4] != 8 && h[4] != 16 && h[4] != 24 && h[4] != 32 && h[4] != 48 && h[4] != 64)
        return 0;
    uint64_t pixels = (uint64_t)h[2] * h[3] * (h[4] / 8);
    if (!h[5] && !h[6] && pixels == bytes - 28) return 1;
    if (bytes < 36) return 0;
    memcpy(h + 7, data + 28, 8);
    if (h[7] < 36 || h[7] > bytes || h[8] > bytes - h[7] || h[8] < pixels)
        return 0;
    if (!h[6]) return !h[5];
    return h[5] >= 36 && h[5] <= bytes && h[6] <= 1024 && h[6] <= bytes - h[5] &&
           (h[5] + h[6] <= h[7] || h[7] + h[8] <= h[5]);
}

/* Slot zero is the oldest. A successful read owns a private block; release
 * it with _ksys_free(). As in function 54.1, (char *)1 is an invalid slot
 * or failed copy, (char *)-1 denotes an unavailable clipboard. */
static inline char *_ksys_clip_get(int n)
{
    unsigned long revision;
    unsigned meta[2];
    long count = k64_clip_count(&revision);
    if (count < 0) return (char *)-1;
    if (n < 0 || n >= count) return (char *)1;
    long bytes = k64_clip_read(n, NULL, 0, revision, meta);
    if (bytes <= 0 || meta[0] > KSYS_CLIP_TEXT_BLOCK ||
        bytes > (meta[0] == KSYS_CLIP_IMAGE ? KSYS_CLIP_MAX_IMAGE_BYTES : KSYS_CLIP_MAX_BYTES))
        return (char *)1;
    int text = meta[0] == KSYS_CLIP_TEXT || meta[0] == KSYS_CLIP_TEXT_BLOCK;
    unsigned prefix = text ? 12 : meta[0] == KSYS_CLIP_IMAGE ? 0 : 8;
    char *slot = _ksys_alloc(prefix + bytes + 1);
    if (!slot) return (char *)1;
    /* Both calls must see the same history. A concurrent pop/replacement
     * fails the second snapshot without writing a partial result. */
    if (k64_clip_read(n, slot + prefix, bytes, revision, meta) != bytes ||
        (!prefix && !__ksys_clip_image(slot, bytes))) {
        _ksys_free(slot);
        return (char *)1;
    }
    uint32_t *h = (uint32_t *)slot;
    h[0] = prefix + bytes;
    h[1] = meta[0];
    if (text) h[2] = meta[1];
    slot[h[0]] = 0; /* Original shell uses strlen on unterminated text. */
    return slot;
}

/* Function 54.2 takes the byte count from ECX. Original KTCC applications
 * often leave the first dword zero or only fill its low byte. Never rely
 * on it to bound the read, and never modify or retain the caller's buffer. */
static inline int _ksys_clip_set(int n, char *buffer)
{
    uint32_t type, encoding;
    if (n <= 8 || n > KSYS_CLIP_MAX_IMAGE_BYTES ||
        (uintptr_t)buffer < 4096 || (uintptr_t)buffer > (uintptr_t)-1 - (unsigned)n)
        return 1;
    memcpy(&type, buffer + 4, 4);
    if (type == KSYS_CLIP_TEXT || type == KSYS_CLIP_TEXT_BLOCK) {
        if (n <= 12 || n - 12 > KSYS_CLIP_MAX_BYTES) return 1;
        memcpy(&encoding, buffer + 8, 4);
        if (encoding > KSYS_CLIP_KOI8R) return 1;
        return k64_call(13, type == KSYS_CLIP_TEXT ? 131 : 206,
                        (long)(buffer + 12), n - 12, encoding) != 0;
    }
    if (type == KSYS_CLIP_RAW || type == KSYS_CLIP_FILES) {
        if (n - 8 > KSYS_CLIP_MAX_BYTES) return 1;
        return k64_call(13, 6, (long)(buffer + 8), n - 8, type) != 0;
    }
    if (type != KSYS_CLIP_IMAGE || !__ksys_clip_image(buffer, n)) return 1;
    uint32_t length;
    memcpy(&length, buffer, 4);
    if (length == (unsigned)n)
        return k64_call(13, 6, (long)buffer, n, type) != 0;
    /* The native image format includes the size word on the wire. */
    char *copy = _ksys_alloc(n);
    if (!copy) return 1;
    memcpy(copy, &n, 4);
    memcpy(copy + 4, buffer + 4, n - 4);
    int failed = k64_call(13, 6, (long)copy, n, type) != 0;
    _ksys_free(copy);
    return failed;
}

static inline int _ksys_clip_pop(void)
{
    return k64_call(13, 7, 0, 0, 0) != 0;
}

static inline int _ksys_clip_unlock(void)
{
    /* Native copies publish atomically. No client can leave a write lock
     * behind. Function 54.4 specifies -1 when there is no lock to reset. */
    return -1;
}
#endif
