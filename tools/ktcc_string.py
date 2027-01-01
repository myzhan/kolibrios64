"""Build byte-string extensions from the original KolibriOS newlib sources."""
from pathlib import Path
import re

# The Two-Way header specializes its static routines for each caller.
# Keep those callers in separate translation units.
EXPORTS = {
    'memmem': ['memmem'],
    'strcasestr': ['strcasestr'],
    'memscan': ['memrchr', 'rawmemchr', 'mempcpy'],
    'bsdmem': ['bcmp', 'bcopy', 'bzero', 'explicit_bzero', 'index', 'rindex', 'swab'],
    'strcopy': ['stpcpy', 'stpncpy', 'strlcpy', 'strlcat'],
    'strcase': ['strchrnul', 'strlwr', 'strupr'],
    'strsplit': ['strndup', 'strsep'],
}
UNITS = dict(EXPORTS, strsplit=['strndup_r', 'strndup', 'strtok_r', 'strsep'])
SOURCES = ['string/'+name+'.c' for group in UNITS.values() for name in group]
HEADERS = ['string/str-two-way.h']


def recipe():
    sdk = '/kolibrios/develop/tcc/newlib/'
    return '\n'.join(['-I'+sdk+'k64', '-include', 'bytes.h', '-r',
                      *(sdk+name for name in SOURCES)])+'\n'


def compact(text):
    text = re.sub(r'/\*.*?\*/', ' ', text, flags=re.S)
    text = re.sub(r'(?m)^[ \t]*#\s*include[^\n]*', '', text)
    return ''.join(line.rstrip()+'\n' for line in text.splitlines() if line.strip())


def build(app: Path, source: Path):
    local = app/'newlib'
    upstream = source/'contrib/sdk/sources/newlib/libc'
    for name in SOURCES + HEADERS:
        if (upstream/name).exists() and (local/name).read_bytes() != (upstream/name).read_bytes():
            raise ValueError('Changed newlib source '+name)
    if (local/'bytes.rsp').read_text() != recipe():
        raise ValueError('Stale newlib byte-string response file')
    # KTCC's implicit runtime also works with -nostdinc. Keep the original
    # sources and includes on disk for rebuilding bytes.o inside the guest.
    prefix = '''typedef unsigned long size_t;
typedef long ssize_t;
#define NULL ((void *)0)
#define SIZE_MAX 18446744073709551615UL
#define LONG_MAX 9223372036854775807L
#define CHAR_BIT 8
void *malloc(size_t);
void *memchr(const void *,int,size_t);
void *memcpy(void *,const void *,size_t);
void *memmove(void *,const void *,size_t);
int memcmp(const void *,const void *,size_t);
char *strchr(const char *,int);
char *strrchr(const char *,int);
size_t strlen(const char *);
int strncasecmp(const char *,const char *,size_t);
int tolower(int);
int toupper(int);
'''
    for name in ('_ansi.h','sys/cdefs.h','bytes.h'):
        prefix += compact((local/'k64'/name).read_text())
    two_way = compact((local/HEADERS[0]).read_text())
    units = {}
    for unit, names in UNITS.items():
        code = prefix
        for name in names:
            body = (local/'string'/(name+'.c')).read_text()
            body = compact(body.replace('# include "str-two-way.h"', two_way))
            code += body
            # The original C files are independent translation units.
            for macro in dict.fromkeys(re.findall(r'(?m)^#define (\w+)', body)):
                code += '#undef '+macro+'\n'
        units[unit] = code
    return units
