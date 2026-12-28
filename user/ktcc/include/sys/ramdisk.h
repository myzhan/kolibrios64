#ifndef K64_SYS_RAMDISK_H
#define K64_SYS_RAMDISK_H
#include <sys/ksys.h>

extern long k64_generation(void);

/* 16. Save the complete original-size image on drive A or B. */
static inline int _ksys_save_ramdisk_fd(uint32_t floppy_id)
{
    return k64_call(13, 222, floppy_id, 0, 0) != 0;
}

/* 18.6. Stage a complete firmware RAM disk on a distinct FAT32 medium.
 * Source writes invalidate SYSTEM_RAMDISK_READ's generation. A separate
 * media token guards every write against removal or slot reuse. */
static inline uint32_t _ksys_save_ramdisk_hd(const char *ramdisk_path)
{
    if ((uintptr_t)ramdisk_path < 4096 || (intptr_t)ramdisk_path < 0)
        return KSYS_FS_ERR_7;
    k64_file_reply image = k64_file_transfer(13, 44, 0, 0, 0, 0, 0);
    if (image.result <= 0) return KSYS_FS_ERR_11;

    /* Keep a private tagged path for both the device check and STREAM_BEGIN.
     * Like function 70, unmarked paths use the original CP866 encoding. */
    unsigned char path[4097];
    unsigned n = 0;
    if (k64_file_encoding(ramdisk_path)) path[n++] = KSYS_FILE_CP866;
    unsigned tag = ramdisk_path[0] == '/';
    unsigned width = ramdisk_path[tag] == KSYS_FILE_UTF16LE ? 2 : 1;
    if (width == 2) {
        if (tag) path[n++] = '/';
        path[n++] = KSYS_FILE_UTF16LE;
        ramdisk_path += tag + 1;
    }
    for (;;) {
        if (n + width > sizeof(path)) return KSYS_FS_ERR_7;
        unsigned c = path[n++] = *ramdisk_path++;
        if (width == 2) c |= path[n++] = *ramdisk_path++;
        if (!c) break;
    }
    long media = k64_generation();
    long slot = k64_call(12, 0x32504d56, (long)path, 0, 0);
    if (slot < 0) return k64_file_error(slot, 2);
    long medium = k64_call(12, 0x32444d56, slot, 0, 0);
    if (medium < 0) return k64_file_error(medium, 2);
    /* Raw floppy snapshots boot from a separate FAT32 medium zero. */
    if (!medium && image.result != 1440 * 1024) return KSYS_FS_ERR_10;

    const long checked = 1L << 32;
    void *buffer = _ksys_alloc(32768);
    if (!buffer) return KSYS_FS_ERR_12;
    long rc = k64_call6(11, checked | 6, (long)path, 0, 0, media, 0);
    if (!rc) {
        for (long offset = 0; offset < image.result;) {
            long chunk = image.result - offset;
            if (chunk > 32768) chunk = 32768;
            long read = k64_call6(13, 44, (long)buffer, offset, chunk, image.count, 0);
            if (read != chunk) {
                rc = read < 0 ? read : -9;
                break;
            }
            rc = k64_call6(11, checked | 7, (long)buffer, chunk, 0, media, 0);
            if (rc) break;
            offset += chunk;
        }
        if (!rc) rc = k64_call6(11, checked | 8, 0, 0, 0, media, 0);
        if (rc) k64_call(11, 9, 0, 0, 0);
    }
    _ksys_free(buffer);
    return k64_file_error(rc, 2);
}
#endif
