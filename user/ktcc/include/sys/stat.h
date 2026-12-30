#ifndef K64_SYS_STAT_H
#define K64_SYS_STAT_H

#include <sys/dirent.h>
#include <time.h>

typedef unsigned mode_t;
typedef unsigned dev_t;
#ifndef K64_OFF_T
#define K64_OFF_T
typedef long off_t;
#endif

#define S_IFMT  0170000
#define S_IFREG 0100000
#define S_IFDIR 0040000
#define S_IFCHR 0020000
#define S_IFIFO 0010000
#define S_IFSOCK 0140000
#define S_ISCHR(m) (((m) & S_IFMT) == S_IFCHR)
#define S_ISFIFO(m) (((m) & S_IFMT) == S_IFIFO)
#define S_ISSOCK(m) (((m) & S_IFMT) == S_IFSOCK)
#define S_ISREG(m) (((m) & S_IFMT) == S_IFREG)
#define S_ISDIR(m) (((m) & S_IFMT) == S_IFDIR)

#define S_IRUSR 0400
#define S_IWUSR 0200
#define S_IXUSR 0100
#define S_IRWXU 0700
#define S_IREAD S_IRUSR
#define S_IWRITE S_IWUSR
#define S_IEXEC S_IXUSR
#define S_IRGRP 0040
#define S_IWGRP 0020
#define S_IXGRP 0010
#define S_IRWXG 0070
#define S_IROTH 0004
#define S_IWOTH 0002
#define S_IXOTH 0001
#define S_IRWXO 0007

/* The kernel supplies DOS attributes, 64-bit sizes and three timestamps.
   st_ctime reports creation time, st_atime has day resolution and absent
   dates are zero. st_dev and st_ino are normalized path keys for include
   directory comparison. They cannot identify hard links or track renames. */
#pragma pack(push,8)
struct stat {
    dev_t st_dev;
    ino_t st_ino;
    mode_t st_mode;
    unsigned st_attr;
    off_t st_size;
    time_t st_atime, st_mtime, st_ctime;
};
#pragma pack(pop)

int stat(const char *path,struct stat *out);
int fstat(int fd,struct stat *out);
#endif
