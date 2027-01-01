/* Private declarations for the unmodified newlib string sources. */
#include <_ansi.h>
#include <stddef.h>
#define _CONST const
#define _VOID void
#define _malloc_r(r,n) malloc(n)
#define _REENT ((struct _reent *)0)
struct _reent;
char *_strndup_r(struct _reent *,const char *,size_t);
/* strsep uses newlib's internal tokenizer. The CRT owns strtok_r. */
#define strtok_r __newlib_strtok_r
