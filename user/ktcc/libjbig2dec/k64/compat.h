#ifndef K64_JBIG2_COMPAT_H
#define K64_JBIG2_COMPAT_H

/* The 32-bit config.h assumes a four-byte long and enables PNG
   writers not present in the KolibriOS source distribution. */
#define HAVE_STDINT_H 1
#include <stddef.h>
#include <stdint.h>
#include <stdlib.h>
#include <stdio.h>
#include <string.h>

#endif
