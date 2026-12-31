/* SPDX-License-Identifier: MIT
 * LP64 bindings for the unmodified Clink/EPEP example. The parser and
 * report live in the upstream header and example.c respectively. */
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static void invalid(void) {
    fputs("epep: invalid or unsupported input\n", stderr);
    exit(1);
}

static void *allocate(size_t bytes) {
    void *p = malloc(bytes);
    if (!p) invalid();
    return p;
}

/* The original report uses %u and %016x for both unsigned and size_t /
 * uint64_t. Only widen a conversion when its argument actually is long. */
static const char *long_format(const char *format) {
    static char buffer[128];
    const char *end = strchr(format, '%');
    if (!end) return format;
    end++;
    while (*end >= '0' && *end <= '9') end++;
    if (*end != 'u' && *end != 'x') return format;
    if (strlen(format)+2 > sizeof(buffer)) invalid();
    size_t n = end-format;
    memcpy(buffer, format, n);
    buffer[n] = 'l';
    strcpy(buffer+n+1, end);
    return buffer;
}

#define FIELD(fmt, value, ...) printf(__builtin_types_compatible_p(__typeof__(value), unsigned long) \
                                   ? long_format(fmt) : (fmt), (value), ##__VA_ARGS__)
#define CHOOSE(_1,_2,_3,_4,fn,...) fn
#define printf(...) CHOOSE(__VA_ARGS__,printf,FIELD,FIELD,printf)(__VA_ARGS__)
#define malloc allocate

static long position(void *);
static void read_block(void *, size_t, void *);
#define EPEP_READER FILE *
#define EPEP_READER_GET(p) fgetc(*(p))
#define EPEP_READER_SEEK(p, off) fseek(*(p), off, SEEK_SET)
#define EPEP_READER_SEEK_END(p, off) fseek(*(p), off, SEEK_END)
#define EPEP_READER_TELL(p) position(epep)
#define EPEP_READER_GET_BLOCK(p, n, buf) read_block(epep, n, buf)
#include "example.c"
#undef printf
#undef malloc

static void read_block(void *context, size_t n, void *buf) {
    Epep *e = context;
    size_t got = fread(buf, 1, n, e->reader);
    /* The image reader requests fixed-size buffers even near EOF. */
    if (e->kind == EPEP_IMAGE && (n == 256 || n == 1024)) {
        if (!memchr(buf, 0, got)) invalid();
    } else if (got != n) invalid();
    if (e->kind == EPEP_IMAGE && n == sizeof(EpepImportDirectory)) {
        EpepImportDirectory *entry = buf;
        if (!entry->ImportLookupTableRva)
            entry->ImportLookupTableRva = entry->ImportAddressTableRva;
    }
}

static void read_at(Epep *e, long pos, void *buf, size_t n) {
    if (fseek(e->reader, pos, SEEK_SET) || fread(buf, 1, n, e->reader) != n)
        invalid();
}

/* EPEP asks for the cursor at EOF, after the optional header and before
 * the section table. Check variable lengths before the example allocates
 * its string table or walks the records, restoring the cursor on return. */
static long position(void *context) {
    Epep *e = context;
    long pos = ftell(e->reader);
    if (pos < 20 || pos > 64*1024*1024) invalid();
    if (!e->file_size || e->first_data_directory_offset) return pos;
    if (e->coffFileHeader.Machine != 0x14c && e->coffFileHeader.Machine != 0x8664)
        invalid();
    size_t count = e->coffFileHeader.NumberOfSections;
    if (!count) invalid();
    if (e->kind == EPEP_IMAGE) {
        int wide = e->optionalHeader.Magic == 0x20b;
        size_t base = e->signature_offset + 24;
        size_t opt = e->coffFileHeader.SizeOfOptionalHeader;
        size_t dirs = e->optionalHeader.NumberOfRvaAndSizes;
        if ((!wide && e->optionalHeader.Magic != 0x10b) || dirs > 16 ||
            opt != (wide ? 112 : 96) + 8*dirs || base+opt+40*count > e->file_size)
            invalid();
        /* The old parser shifts a promoted byte in a 32-bit expression.
         * Read all five PE32+ pointers at their on-disk width instead.
         * MinorSubsystemVersion precedes Win32VersionValue on disk. */
        if (wide) {
            read_at(e, base+24, &e->optionalHeader.ImageBase, 8);
            read_at(e, base+72, &e->optionalHeader.SizeOfStackReserve, 8);
            read_at(e, base+80, &e->optionalHeader.SizeOfStackCommit, 8);
            read_at(e, base+88, &e->optionalHeader.SizeOfHeapReserve, 8);
            read_at(e, base+96, &e->optionalHeader.SizeOfHeapCommit, 8);
        }
        read_at(e, base+50, &e->optionalHeader.MinorSubsystemVersion, 2);
        read_at(e, base+52, &e->optionalHeader.Win32VersionValue, 4);
    } else {
        size_t sym = e->coffFileHeader.PointerToSymbolTable;
        size_t n = e->coffFileHeader.NumberOfSymbols;
        size_t table = sym + 18*n;
        if (e->coffFileHeader.SizeOfOptionalHeader || sym < 20+40*count ||
            table+4 > e->file_size) invalid();
        uint32_t size;
        read_at(e, table, &size, 4);
        if (size < 4 || table+size > e->file_size) invalid();
        if (size > 4) {
            char last;
            read_at(e, table+size-1, &last, 1);
            if (last) invalid();
        }
        /* example.c uses both classes of long-name offset directly. */
        for (size_t i = 0; i < count; i++) {
            char name[9] = {0};
            read_at(e, 20+40*i, name, 8);
            if (*name == '/') {
                unsigned long off = strtoul(name+1, NULL, 10);
                if (off < 4 || off >= size || !memchr(name, 0, 8)) invalid();
            }
        }
        for (size_t i = 0; i < n; i++) {
            EpepCoffSymbol s = {0};
            if (!epep_get_symbol_by_index(e, &s, i)) invalid();
            if (!s.symbol.Zeroes && (s.symbol.Offset < 4 || s.symbol.Offset >= size))
                invalid();
            i += s.symbol.NumberOfAuxSymbols;
            if (i >= n) invalid();
        }
    }
    if (fseek(e->reader, pos, SEEK_SET)) invalid();
    return pos;
}
