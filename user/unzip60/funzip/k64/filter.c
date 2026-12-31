/* Independent KolibriOS64 port of the Info-ZIP 6.0 filter. See LICENSE.
   Keep the original decompressor and its stdout interface. K64 also has
   console clients which send binary stdin and share stdout with stderr. */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

static int explicit_stdin;
static const char *pending_output;

static FILE *archive_open(const char *name, const char *mode)
{
    /* inflate.c pulls one byte at a time. Buffer regular files, never
       read ahead from a blocking console or pipe. */
    FILE *f = fopen(name, mode);
    if (f) setvbuf(f, NULL, _IOFBF, 32768);
    return f;
}

static int archive_byte(FILE *input)
{
    /* A premature EOF in the original stored-entry loop would otherwise
       turn into a byte of 0xff for every missing byte. The inflater has
       its own EOF checks and is compiled separately. */
    int c = fgetc(input);
    if (c == EOF) {
        fputs("funzip error: input ended prematurely\n", stderr);
        exit(3);
    }
    return c;
}

#define main funzip_main
#define fopen archive_open
#define isatty(fd) (!explicit_stdin && isatty(fd))
#undef getc
#define getc archive_byte
#include <funzip.c>
#undef getc
#undef isatty
#undef fopen
#undef main

/* funzip.c calls exit directly on format, CRC or write errors. Only
   remove a new file created exclusively by this invocation. */
static void discard_output(void)
{
    if (pending_output) {
        fclose(stdout);
        remove(pending_output);
    }
}

int main(int argc, char **argv)
{
    const char *destination = NULL;
    if (argc >= 3 && !strcmp(argv[1], "-o")) {
        destination = argv[2];
        argc -= 2;
        argv += 2;
    }
    if (argc == 2 && !strcmp(argv[1], "-")) {
        explicit_stdin = 1;
        argc = 1;
    }
    if (!explicit_stdin && argc == 1 && isatty(0)) {
        fputs("KolibriOS64 x86-64 port, based on fUnZip (see LICENSE)\n"
              "usage: funzip [-o newfile] archive.zip|archive.gz|-\n", stderr);
        return funzip_main(argc, argv);
    }
    if (argc > 2 || (argc == 2 && !strcmp(argv[1], "-o"))) {
        fputs("usage: funzip [-o newfile] archive.zip|archive.gz|-\n", stderr);
        return 3;
    }
    if (destination) {
        if (atexit(discard_output) || !freopen(destination, "wbx", stdout)) {
            fputs("funzip error: cannot create new output file\n", stderr);
            return 9;
        }
        pending_output = destination;
    }
    int rc = funzip_main(argc, argv);
    if (ferror(stdout) || fflush(stdout)) return 9;
    if (!rc) pending_output = NULL;
    return rc;
}
