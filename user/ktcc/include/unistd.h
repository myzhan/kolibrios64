#ifndef K64_UNISTD_H
#define K64_UNISTD_H
#include <stddef.h>
#include <sys/dir.h>

typedef long ssize_t;
#ifndef K64_OFF_T
#define K64_OFF_T
typedef long off_t;
#endif
#define STDIN_FILENO 0
#define STDOUT_FILENO 1
#define STDERR_FILENO 2
#define SEEK_SET 0
#define SEEK_CUR 1
#define SEEK_END 2

ssize_t read(int fd,void *buf,size_t count);
ssize_t write(int fd,const void *buf,size_t count);
off_t lseek(int fd,off_t offset,int whence);
int close(int fd);
/* Files and the process console. Native endpoints cannot be duplicated. */
int dup(int fd);
int ftruncate(int fd,off_t length);
int truncate(const char *path,off_t length);
int unlink(const char *path);
void _exit(int status);
#endif
