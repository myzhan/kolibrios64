#ifndef K64_UNISTD_H
#define K64_UNISTD_H
#include <sys/dir.h>
#include <sys/types.h>

#define STDIN_FILENO 0
#define STDOUT_FILENO 1
#define STDERR_FILENO 2
#define SEEK_SET 0
#define SEEK_CUR 1
#define SEEK_END 2

#define F_OK 0
#define X_OK 1
#define W_OK 2
#define R_OK 4
extern char *optarg;
extern int optind,opterr,optopt,optreset;
int getopt(int,char *const *,const char *);
int access(const char *path,int mode);
int isatty(int fd);

ssize_t read(int fd,void *buf,size_t count);
ssize_t write(int fd,const void *buf,size_t count);
void swab(const void *,void *,ssize_t);
off_t lseek(int fd,off_t offset,int whence);
int close(int fd);
/* Files and the process console. Native endpoints cannot be duplicated. */
int dup(int fd);
int ftruncate(int fd,off_t length);
int truncate(const char *path,off_t length);
int unlink(const char *path);
void _exit(int status);
#endif
