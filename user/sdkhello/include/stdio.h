#pragma once
/* Only the literal-string printf used by the SDK hello.c sample. */
int sdk_write(const char *);
#define printf(literal) sdk_write("" literal)
