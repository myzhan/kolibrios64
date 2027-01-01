#pragma once
using size_t = __SIZE_TYPE__;

// The only resource of the original program is the embedded logo.
struct FILE {
    const unsigned char *data;
    size_t size, pos;
    bool open;
};
static FILE *fopen(const char *, const char *);
static size_t fread(void *, size_t, size_t, FILE *);
static int fclose(FILE *);
