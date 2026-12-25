#ifndef _DIR_H_
#define _DIR_H_

#include <stddef.h>
#define PATH_MAX 4096
int chdir(const char *path);

char* getcwd(char* buf, unsigned size);
void setcwd(const char* cwd);
int rmdir(const char* dir);
int mkdir(const char* dir);

#endif
