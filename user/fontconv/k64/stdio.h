// SPDX-License-Identifier: GPL-3.0-only
#pragma once
#include <stddef.h>

// The converter only redirects stdin and stdout. Keep output private
// until the last row (or both complete input sheets) has been checked.
enum { stdin, stdout, stderr };
static int freopen(const char *path,const char *mode,int stream);
static char *fgets(char *line,int count,int stream);
static int putchar(int value);
// The installed CLI uses a short usage line and numeric error statuses.
// The SDK build uses its real libc for the original verbose diagnostics.
#define vfprintf(stream,format,args) ((void)0)
