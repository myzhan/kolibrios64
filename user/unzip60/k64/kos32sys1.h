/* K64 alternative to the 32-bit interrupt wrappers used by kolibri/kos32.c.
 * The BDFE fixed fields share the original binary date and time encoding. */
#ifndef K64_UZ_FILEINFO_H
#define K64_UZ_FILEINFO_H
#include <kolibri.h>
enum {
    FS_HIDDEN = 2, FS_SYSTEM = 4, FS_SUBDIR = 16, FS_ARCHIV = 32
};
typedef struct {
    unsigned flags, encoding;
    unsigned cr_time, cr_date, acc_time, acc_date, mod_time, mod_date;
    unsigned long size;
} fileinfo_t;

static int get_fileinfo(const char *name, fileinfo_t *info) {
    return k64_call6(11, 34, (long)name, (long)info, sizeof(*info), 0, 0) != 0;
}

static int set_fileinfo(const char *name, fileinfo_t *info) {
    /* Only DOS file flags are writable. Keep volume and directory bits
     * out of the update. Set all three timestamps in one metadata call. */
    info->flags &= 1 | FS_HIDDEN | FS_SYSTEM | FS_ARCHIV;
    if (k64_call6(11, 35, (long)name, (long)info, 32, 0, 15)) {
        errno = EIO;
        return -1;
    }
    return 0;
}
#endif
