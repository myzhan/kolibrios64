#ifndef K64_OPENJPEG_COMPAT_H
#define K64_OPENJPEG_COMPAT_H

/* Select opj_malloc.h's 16-byte-aligned AMD64 allocation path. */
#if defined(__x86_64__) && !defined(__amd64__)
#define __amd64__ 1
#endif

/* KTCC selects the upstream SSE kernels. The separate TinyCC frontend
   does not define __SSE__ and keeps the scalar reference path. */
#include <math.h>
/* Upstream lrintf.c contains only a commented-out implementation. */
#define lrintf(x) ((long)rint((float)(x)))

#endif
