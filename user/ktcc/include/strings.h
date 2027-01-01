#ifndef K64_STRINGS_H
#define K64_STRINGS_H
#include <string.h>
int bcmp(const void *,const void *,size_t);
void bcopy(const void *,void *,size_t);
char *index(const char *,int);
char *rindex(const char *,int);
#endif
