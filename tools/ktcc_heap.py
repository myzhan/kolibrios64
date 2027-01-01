"""Bind the original newlib allocation wrappers to the K64 block ABI."""
from pathlib import Path
import re

SOURCES = ('stdlib/malloc.c', 'stdlib/realloc.c', 'stdlib/calloc.c')
HEADERS = ('include/malloc.h',)
EXPORTS = ('memalign', 'aligned_alloc', 'posix_memalign', 'valloc', 'pvalloc',
           'malloc_usable_size', 'cfree', 'reallocf', 'reallocarray')


def build(app: Path, source: Path):
    local = app/'newlib'
    upstream = source/'contrib/sdk/sources/newlib/libc'
    for name in SOURCES + HEADERS:
        if (upstream/name).exists() and (local/name).read_bytes() != (upstream/name).read_bytes():
            raise ValueError('Changed newlib source '+name)
    # The guest compiles the same bodies without access to the private
    # newlib headers. Keep the original files intact on the SDK volume.
    wrappers = ''
    for name in SOURCES:
        text = (local/name).read_text()
        text = re.sub(r'/\*.*?\*/', '', text, flags=re.S)
        text = re.sub(r'(?m)^#include[^\n]*', '', text)
        wrappers += '\n'.join(line.rstrip() for line in text.splitlines() if line.strip())+'\n'
    errors = (app/'include/errno.h').read_text()
    adapter = (local/'heap.h').read_text()
    adapter = adapter.replace('#include "k64/_ansi.h"\n', (local/'k64/_ansi.h').read_text())
    # The standalone guest build uses separate translation units. Only
    # the embedded CRT must clean up macros before the remaining C code.
    macros = re.findall(r'^#define (\w+)', adapter, re.M)
    cleanup = ''.join('#undef '+name+'\n' for name in reversed(macros))
    crt = errors + 'void *malloc(size_t);\n' + adapter + wrappers + '\n' + cleanup
    extra = 'typedef unsigned long size_t;\n' + errors + (app/'alloc.c').read_text()
    return crt, extra
