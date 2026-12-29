#!/usr/bin/env python3
"""Compile GCC-style constructor/destructor declarations on native KTCC."""
import argparse
from pathlib import Path
import runpy
import struct
import tempfile

HERE = Path(__file__).resolve().parent
boundaries = runpy.run_path(str(HERE/'check-ktcc-boundaries.py'))
suite = boundaries['suite']
ROOT = suite['ROOT']
HEADER = b'''
void mark(char);
#define BASE 100
void reg(void) __attribute__((constructor(BASE+20)));
'''
LEFT = b'''
#include "common.h"
static void first(void) __attribute__((constructor(0)));
static void first(void) {mark('A');}
void reg(void) __attribute__((__constructor__(120)));
void reg(void) {mark('B');}
static void both(void) __attribute__((constructor(500), destructor(30))) {mark('C');}
static void __attribute__((destructor(120))) closeleft(void) {mark('D');}
__attribute__((destructor)) static void after(void) {mark('E');}
'''
RIGHT = b'''
#include "common.h"
static inline void another(void) __attribute__((__constructor__(120))) {mark('F');}
static void unnumbered(void) __attribute__((constructor)) {mark('G');}
static void both(void) __attribute__((__destructor__(BASE+20))) {mark('H');}
'''
# These functions have ordinary identifiers matching attribute names.
PLAIN = b'''
int constructor(int a) {return a+2;}
int destructor(int b) {return b*2;}
int main(void) {return constructor(destructor(20));}
'''
MODULE = b'''
typedef void (*fn)(void);
extern fn __init_array_start[], __init_array_end[];
extern fn __fini_array_start[], __fini_array_end[];
static int value;
static void __attribute__((constructor(500))) later(void) {value*=8;}
static void __attribute__((constructor(101))) earlier(void) {value=5;}
static void __attribute__((destructor)) after(void) {value+=2;}
int total(void) {
    fn *p;
    if (value) return 80;
    for (p=__init_array_start; p<__init_array_end; ++p) (*p)();
    for (p=__fini_array_end; p>__fini_array_start;) (*--p)();
    return value;
}
'''
EMBED = br'''
#include <libtcc.h>
int main(void) {
    TCCState *s=tcc_new();
    if(!s || tcc_set_output_type(s,TCC_OUTPUT_EXE) ||
       tcc_compile_string(s,"int v;"
         "static void init(void) __attribute__((constructor));"
         "static void init(void) {v=42;}"
         "int main(void) {return v;}") ||
       tcc_output_file(s,"/made.bin")) return 1;
    tcc_delete(s);
    return 0;
}
'''


def inspect(obj, expected):
    # Check the actual ELF types, widths, symbol names and RELA slots.
    parts = boundaries['sections'](obj)
    assert {n for n in parts if n.startswith(('.init_array', '.fini_array'))} == set(expected)
    sym = parts['.symtab'][1]
    strings = parts['.strtab'][1][4]
    for name, names in expected.items():
        hdr = parts[name][1]
        assert (hdr[1], hdr[2], hdr[5], hdr[8], hdr[9]) == (
            14 if name.startswith('.init') else 15, 3, 8*len(names), 8, 8)
        reloc = parts['.rela'+name][1]
        assert (reloc[1], reloc[5], reloc[9]) == (4, 24*len(names), 24)
        for i, target in enumerate(names):
            off, info, addend = struct.unpack_from('<QQq', obj, reloc[4]+24*i)
            assert (off, info & 0xffffffff, addend) == (i*8, 1, 0)
            idx, typ, _, section = struct.unpack_from('<IBBH', obj, sym[4]+24*(info >> 32))
            assert typ & 15 == 2 and section
            start = strings+idx
            assert obj[start:obj.index(b'\0', start)].decode() == target


def check(work, binary, tools):
    files = suite['fixture_manifest'](suite['builder'], ROOT/'user/desktop-manifest.json')
    sdk = suite['SDK']
    extra = {p: files[p] for p in (sdk+'LIB/LIBTCC.A', '/PROGRAMS/AR.BIN')}
    if tools:
        extra.update({'/PROGRAMS/TCC.BIN': tools/'ktcc.bin', sdk+'LIB/LIBTCC.A': tools/'libtcc.a'})
    invalid = [f'static void f(void) __attribute__((constructor({expr}))) {{}}'
               for expr in ('-1', '65536', '1ULL<<32', '1.5', '1,2', '"42"')]
    invalid += [
        'extern int v; static void f(void) __attribute__((destructor(v))) {}',
        'static int v __attribute__((constructor));',
        'void f(int x) __attribute__((destructor)) {}',
        'int f(void) __attribute__((constructor)) {return 1;}',
        'void f(void) __attribute__((constructor(120),constructor(121)));',
        'void f(void) __attribute__((destructor(120)));'
        'void f(void) __attribute__((destructor(121))) {}',
        'int main(void) {int a __attribute__((constructor));return 0;}',
    ]
    inputs = {
        'common.h': HEADER, 'a.c': LEFT, 'b.c': RIGHT, 'auto.c': boundaries['AUTO'],
        'declaration.c': HEADER, 'plain.c': PLAIN, 'mix.c': boundaries['MIXED'],
        'module.c': MODULE, 'client.c': boundaries['ENTRY'], 'embed.c': EMBED,
        'clang.o': boundaries['clang'](b'''
            void mark(char);
            static void __attribute__((constructor(110))) op(void) {mark('X');}
            static void __attribute__((destructor(120))) cl(void) {mark('Z');}
        '''),
        'tail.c': b'''
            void mark(char);
            static void a(void) __attribute__((constructor(120))), b(void);
            static void a(void) {mark('1');}
            static void b(void) {mark('?');}
            static void __attribute__((constructor(120))) c(void) {mark('2');}
        ''',
    }
    for i, source in enumerate(invalid):
        inputs[f'bad{i}.c'] = source.encode()
    for name, data in inputs.items():
        path = work/name
        path.write_bytes(data)
        extra['/'+name] = path
    cases = [
        ('-run plain.c', 42, b''), ('-c declaration.c -o /decl.o', 0, None),
        ('-Wall -c a.c -o /a.o', 0, None), ('-c b.c -o /b.o', 0, None),
        ('-c tail.c -o /tail.o', 0, None), ('tail.o -run auto.c', 42, b'12MRL'),
        ('a.c b.c -run auto.c', 42, b'ABFCGMRLEHDC'),
        ('-r a.o clang.o -o /mid.o', 0, None), ('-r mid.o b.o -o /all.o', 0, None),
        ('auto.c all.o -o /run.bin', 0, None), ('!/run.bin', 42, b'AXBFCGMRLEHZDC'),
        ('!/run.bin E', 37, b'AXBFCGMLEHZDC'), ('!/run.bin X', 39, b'AXBFCGM'),
        ('all.o -run mix.c', 42, b'MAXBFCGRLEHZDC'),
        ('!/programs/ar.bin rcs /hooks.a /b.o /a.o', 0, None),
        ('--whole-archive hooks.a -run auto.c', 42, b'AFBCGMRLEDHC'),
        ('-shared module.c -o /math.k64', 0, None),
        ('client.c math.def -o /client.bin', 0, None), ('!/client.bin', 42, b''),
        ('-Wl,--whole-archive -ltcc -run embed.c', 0, None), ('!/made.bin', 42, b''),
        *[(f'-c bad{i}.c -o /all.o', 1, None) for i in range(len(invalid))],
        ('auto.c all.o -o /again.bin', 0, None), ('!/again.bin', 42, b'AXBFCGMRLEHZDC'),
    ]
    results = suite['run_batch'](work, binary, extra, [cmd for cmd, _, _ in cases], memory=256)
    for (cmd, expected, trace), (rc, log) in zip(cases, results):
        assert rc == expected and (trace is None or trace == log), (cmd, rc, log[:500])
        if expected == 1:
            assert b'error:' in log and b'callback' in log, (cmd, log[:500])
    disk = suite['fat']['Fat32']((work/'disk.img').read_bytes(), long_names=True)
    inspect(disk.read('/decl.o'), {})
    inspect(disk.read('/a.o'), {
        '.init_array.0': ['first'], '.init_array.120': ['reg'], '.init_array.500': ['both'],
        '.fini_array.30': ['both'], '.fini_array.120': ['closeleft'], '.fini_array': ['after'],
    })
    inspect(disk.read('/b.o'), {'.init_array.120': ['another'], '.init_array': ['unnumbered'],
                               '.fini_array.120': ['both']})
    inspect(disk.read('/tail.o'), {'.init_array.120': ['a', 'c']})
    assert disk.read('/again.bin') == disk.read('/run.bin')
    print('PASS KTCC callback attributes, inline retention, ELF64 arrays, declaration inheritance')
    print('PASS Clang interop, nested -r, archives, modules, libtcc, normal and early exit')
    print('PASS', len(invalid), 'invalid callback declarations preserve the linked inputs')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir', type=Path, default=ROOT/'build/fasm2')
    parser.add_argument('--tools', type=Path)
    args = parser.parse_args()
    with tempfile.TemporaryDirectory(prefix='k64-attrs.', dir='/tmp') as work:
        check(Path(work), args.bin_dir.resolve(), args.tools)
