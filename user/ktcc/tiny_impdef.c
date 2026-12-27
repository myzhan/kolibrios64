/* -------------------------------------------------------------- */
/*
 * tiny_impdef creates an export definition file (.def) from a dll
 * on MS-Windows. Usage: tiny_impdef library.dll [-o outputfile]"
 *
 *  Copyright (c) 2005,2007 grischka
 *
 * This program is free software; you can redistribute it and/or modify
 * it under the terms of the GNU General Public License as published by
 * the Free Software Foundation; either version 2 of the License, or
 * (at your option) any later version.
 *
 * This program is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 * GNU General Public License for more details.
 *
 * You should have received a copy of the GNU General Public License
 * along with this program; if not, write to the Free Software
 * Foundation, Inc., 675 Mass Ave, Cambridge, MA 02139, USA.
 */

/* KolibriOS64 port of ktcc/source/win32/tools/tiny_impdef.c.
   Read PE32 and PE32+ directly instead of using host Windows headers.
   Native K64LIB02/03 exports are read without loading the dependencies. */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
#include <kolibri.h>

extern int __k64_absolute_path(char *path, const char *name);

enum { MODULE_BYTES=8<<20, MODULE_SPAN=64<<20 };
enum { INPUT_LIMIT = 16*1024*1024, DEF_LIMIT = 4*1024*1024-32 };
typedef unsigned char Byte;
typedef struct {
    char *text;
    size_t used, capacity;
    unsigned count;
} Definition;

static const char *file_basename(const char *name)
{
    const char *p = strchr(name, 0);
    while (p > name && p[-1] != '/' && p[-1] != '\\') --p;
    return p;
}

static int equal(const char *a, const char *b)
{
    while (*a && *b) {
        unsigned x = (unsigned char)*a++, y = (unsigned char)*b++;
        if ('a' <= x && x <= 'z') x -= 32;
        if ('a' <= y && y <= 'z') y -= 32;
        if (x != y) return 0;
    }
    return *a == *b;
}

static int append(Definition *def, const char *s)
{
    size_t len = strlen(s), need = def->used + len;
    if (need > DEF_LIMIT) return 0;
    if (need > def->capacity) {
        size_t capacity = def->capacity ? def->capacity : 256;
        while (capacity < need) capacity *= 2;
        char *p = realloc(def->text, capacity);
        if (!p) return 0;
        def->text = p;
        def->capacity = capacity;
    }
    memcpy(def->text + def->used, s, len);
    def->used = need;
    return 1;
}

/* Preserve PE decorations. Quote native names that KTCC would interpret
   as directives, comments, aliases or ordinal references. */
static int emit(Definition *def, const char *name, int native, int library)
{
    if (!*name) return 0;
    int quote = native && !library && (equal(name, "LIBRARY") || equal(name, "EXPORTS"));
    for (const unsigned char *p = (const unsigned char *)name; *p; ++p) {
        unsigned c = *p;
        if (c < 32 || c == 127 || c == '"') return 0;
        if (c == ' ' || c == ';' || c == '=') quote = 1;
        if (native && !library && !(c >= 'a' && c <= 'z') &&
            !(c >= 'A' && c <= 'Z') && !(c >= '0' && c <= '9') &&
            !strchr("_.$?-", c)) quote = 1;
    }
    if (quote && !append(def, "\"")) return 0;
    if (!append(def, name) || (quote && !append(def, "\""))) return 0;
    if (!library) ++def->count;
    return append(def, "\n");
}

static unsigned word(const Byte *p)
{
    return p[0] | (unsigned)p[1] << 8;
}

static uint32_t dword(const Byte *p)
{
    return word(p) | (uint32_t)word(p+2) << 16;
}

typedef struct {
    const Byte *data, *table;
    size_t size;
    unsigned headers, sections;
} PE;

/* Resolve each RVA independently. The directory, pointer tables and name
   strings can reside in different sections. Never read virtual zero-fill. */
static const Byte *map_rva(const PE *pe, unsigned rva, size_t need, size_t *available)
{
    size_t offset = rva, limit = pe->headers;
    if (!rva) return NULL;
    if (rva >= limit) {
        unsigned i;
        for (i = 0; i < pe->sections; ++i) {
            const Byte *s = pe->table + i*40;
            unsigned start = dword(s+12), raw = dword(s+16);
            if (rva >= start && rva-start < raw) {
                offset = (size_t)dword(s+20) + (rva-start);
                limit = raw - (rva-start);
                break;
            }
        }
        if (i == pe->sections) return NULL;
    } else {
        limit -= rva;
    }
    if (offset > pe->size || limit > pe->size-offset || need > limit) return NULL;
    if (available) *available = limit;
    return pe->data + offset;
}

static int get_export_names(Definition *def, const Byte *data, size_t size)
{
    if (size < 64 || word(data) != 0x5a4d) return 0;
    size_t offset = dword(data+60);
    if (offset < 64 || offset > size-24 || dword(data+offset) != 0x4550) return 0;
    const Byte *coff = data+offset+4, *opt = coff+20;
    unsigned machine = word(coff), sections = word(coff+2), bytes = word(coff+16);
    if (bytes < 2 || bytes > size-offset-24 || !sections || sections > 96) return 0;
    unsigned directory;
    if (machine == 0x14c && word(opt) == 0x10b) directory = 96;
    else if (machine == 0x8664 && word(opt) == 0x20b) directory = 112;
    else return 0;
    if (bytes < directory+8 || !dword(opt+directory-4) || dword(opt+directory+4) < 40)
        return 0;
    PE pe = {data, opt+bytes, size, dword(opt+60), sections};
    if (pe.headers > size || offset+24+bytes+40*sections > pe.headers) return 0;
    const Byte *exports = map_rva(&pe, dword(opt+directory), 40, NULL);
    if (!exports) return 0;
    unsigned functions = dword(exports+20), names = dword(exports+24);
    if (!functions || !names || names > DEF_LIMIT/2) return 0;
    const Byte *addresses = map_rva(&pe, dword(exports+28), (size_t)functions*4, NULL);
    const Byte *pointers = map_rva(&pe, dword(exports+32), (size_t)names*4, NULL);
    const Byte *ordinals = map_rva(&pe, dword(exports+36), (size_t)names*2, NULL);
    if (!addresses || !pointers || !ordinals) return 0;
    for (unsigned i = 0; i < names; ++i) {
        size_t remaining;
        unsigned index = word(ordinals+2*i);
        if (index >= functions || !dword(addresses+4*index)) return 0;
        const char *name = (const char *)map_rva(&pe, dword(pointers+4*i), 1, &remaining);
        if (!name || !memchr(name, 0, remaining) || !emit(def, name, 0, 0)) return 0;
    }
    return 1;
}

static int native_exports(Definition *def, const Byte *data, size_t size)
{
    unsigned header = data[7] == '3' ? 40 : 32;
    if (size < header || size > MODULE_BYTES || size != dword(data+8)) return 0;
    unsigned count = dword(data+12), rw = dword(data+16), span = dword(data+20);
    unsigned patches = dword(data+24), end = dword(data+28), deps = 0, imports = 0;
    if (header == 40) {
        deps = dword(data+32);
        imports = dword(data+36);
    }
    if (!count || count > 256 || patches > MODULE_BYTES/8 || deps > 7 || imports > 256 ||
        rw%4096 || end >= rw || rw > size || span < size || span > MODULE_SPAN) return 0;
    unsigned strings = header + count*8 + patches*4 + deps*4 + imports*12;
    if (strings > end) return 0;
    for (unsigned i = 0; i < count; ++i) {
        const Byte *entry = data + header + i*8;
        unsigned target = dword(entry), offset = dword(entry+4);
        if (target & 0x80000000U) {
            if ((target & 0x7fffffffU) >= imports) return 0;
        } else if (target < end || target >= (header == 40 ? span : rw)) return 0;
        if (!offset) continue;  /* Anonymous exports have no name for the .def. */
        if (offset < strings || offset >= end ||
            !memchr(data+offset, 0, end-offset < 64 ? end-offset : 64)) return 0;
        if (!emit(def, (const char *)data+offset, 1, 0)) return 0;
    }
    return def->count != 0;
}

/* Publish a complete definition with the same transaction as tiny_libmaker. */
static int save(const char *path, const Definition *def)
{
    if (k64_call(11, 6, (long)path, 0, 0)) return 0;
    size_t pos = 0;
    while (pos < def->used) {
        size_t n = def->used-pos;
        if (n > 16384) n = 16384;
        if (k64_call(11, 7, (long)(def->text+pos), n, 0)) break;
        pos += n;
    }
    if (pos == def->used && !k64_call(11, 8, 0, 0, 0)) return 1;
    k64_call(11, 9, 0, 0, 0);
    return 0;
}

int main(int argc, char **argv)
{
    int ret = 1, v = 0;
    const char *file = NULL, *outfile = NULL;
    char automatic[FILENAME_MAX], source[FILENAME_MAX], dest[FILENAME_MAX];
    Definition def = {0};
    FILE *fp = NULL;
    Byte *data = NULL;
    for (int i = 1; i < argc; ++i) {
        const char *a = argv[i];
        if (*a == '-') {
            if (!strcmp(a, "-v")) v = 1;
            else if (!strcmp(a, "-o") && ++i < argc) outfile = argv[i];
            else goto usage;
        } else if (!file) file = a;
        else goto usage;
    }
    if (!file || !*file || (outfile && !*outfile)) {
usage:
        fprintf(stderr, "tiny_impdef: create export definition file (.def) from a dll\n"
                        "Usage: tiny_impdef library.dll [-o outputfile] [-v]\n");
        goto the_end;
    }
    if (!outfile) {
        const char *leaf = file_basename(file), *ext = strrchr(leaf, '.');
        size_t len = ext ? (size_t)(ext-leaf) : strlen(leaf);
        if (!len || len+5 > sizeof automatic) goto usage;
        memcpy(automatic, leaf, len);
        strcpy(automatic+len, ".def");
        outfile = automatic;
    }
    if (__k64_absolute_path(source, file) < 0 || __k64_absolute_path(dest, outfile) < 0 ||
        equal(source, dest)) {
        fprintf(stderr, "tiny_impdef: invalid paths or input equals output\n");
        goto the_end;
    }
    fp = fopen(source, "rb");
    if (!fp) {
        fprintf(stderr, "tiny_impdef: no such file: %s\n", file);
        goto the_end;
    }
    if (v) printf("--> %s\n", file);
    if (fseek(fp, 0, SEEK_END)) goto invalid;
    long size = ftell(fp);
    if (size < 8 || size > INPUT_LIMIT || fseek(fp, 0, SEEK_SET)) goto invalid;
    data = malloc(size);
    if (!data || fread(data, 1, size, fp) != (size_t)size) goto invalid;
    int native = !memcmp(data, "K64LIB02", 8) || !memcmp(data, "K64LIB03", 8);
    if (!append(&def, "LIBRARY ") ||
        !emit(&def, native ? source : file_basename(file), native, 1) ||
        !append(&def, "\nEXPORTS\n") ||
        !(native ? native_exports(&def, data, size) : get_export_names(&def, data, size))) {
invalid:
        fprintf(stderr, "tiny_impdef: could not get exported function names.\n");
        goto the_end;
    }
    if (!save(dest, &def)) {
        fprintf(stderr, "tiny_impdef: could not create output file: %s\n", outfile);
        goto the_end;
    }
    if (v) {
        printf("<-- %s\n", outfile);
        printf("%u symbol(s) found\n", def.count);
    }
    ret = 0;
the_end:
    if (fp) fclose(fp);
    free(data);
    free(def.text);
    return ret;
}
