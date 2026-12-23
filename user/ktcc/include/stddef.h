#ifndef K64_STDDEF_H
#define K64_STDDEF_H
typedef __SIZE_TYPE__ size_t;
typedef __PTRDIFF_TYPE__ ptrdiff_t;
typedef __WCHAR_TYPE__ wchar_t;
#define NULL ((void *)0)
#define offsetof(t,m) ((size_t)&((t *)0)->m)
#endif
