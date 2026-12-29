#ifndef K64_FCNTL_H
#define K64_FCNTL_H

/* Same values as KolibriOS newlib's sys/_default_fcntl.h. The native
   filesystem uses DOS attributes. The optional creation mode is ignored. */
#define O_RDONLY 0
#define O_WRONLY 1
#define O_RDWR 2
#define O_ACCMODE 3
#define O_APPEND 0x0008
#define O_CREAT 0x0200
#define O_TRUNC 0x0400
#define O_EXCL 0x0800
#define O_BINARY 0x10000

int open(const char *path,int flags,...);
int creat(const char *path,unsigned mode);
#endif
