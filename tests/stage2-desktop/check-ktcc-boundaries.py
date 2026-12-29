#!/usr/bin/env python3
"""Verify KTCC section registries, array markers and partial links on K64."""
import argparse
import os
from pathlib import Path
import runpy
import struct
import subprocess
import tempfile

HERE = Path(__file__).resolve().parent
suite = runpy.run_path(str(HERE/'check-ktcc-upstream.py'))
sections = runpy.run_path(str(HERE/'check-ktcc-archives.py'))['sections']
symbols = runpy.run_path(str(HERE/'check-ktcc-options.py'))['symbols']
ROOT = suite['ROOT']

REGISTRY = b'''
extern const long __start_hooks[], __stop_hooks[];
static const long *const first = __start_hooks, *const last = __stop_hooks;
int total(void) {
    const long *p;
    int sum=0;
    if ((unsigned long)first <= 0xffffffffUL || first != __start_hooks ||
        last != __stop_hooks) return 81;
    for (p=first; p<last; ++p) sum+=*p;
    return sum;
}
'''
SINGLE = b'''
static const long one __attribute__((section("hooks"))) = 17;
'''
ENTRY = b'int total(void); int main(void) {return total();}\n'
ARRAYS = b'''
typedef void (*fn)(void);
extern fn __preinit_array_start[], __preinit_array_end[];
extern fn __init_array_start[], __init_array_end[];
extern fn __fini_array_start[], __fini_array_end[];
extern volatile int score;
int main(void) {
    fn *p;
    if (score || __preinit_array_end-__preinit_array_start != 1 ||
        __init_array_end-__init_array_start != 1 ||
        __fini_array_end-__fini_array_start != 1) return 79;
    for (p=__preinit_array_start; p<__preinit_array_end; ++p) (*p)();
    for (p=__init_array_start; p<__init_array_end; ++p) (*p)();
    for (p=__fini_array_end; p>__fini_array_start;) (*--p)();
    return score;
}
'''
CALLBACKS = b'''
volatile int score;
static void before(void) {score=5;}
static void __attribute__((constructor)) begin(void) {score*=8;}
static void __attribute__((destructor)) finish(void) {score+=2;}
static void (*const pre)(void) __attribute__((used,section(".preinit_array")))=before;
'''
TRACE = b'''
extern int __argc;
extern void mark(char);
static void before(void) {mark(__argc > 0 ? 'A' : '?');}
static void __attribute__((constructor)) begin(void) {mark('B');}
static void __attribute__((destructor)) finish(void) {mark('C');}
static void (*const pre)(void) __attribute__((used,section(".preinit_array")))=before;
'''
AUTO = b'''
#include <stdlib.h>
long k64_call(long,long,long,long,long);
void mark(char c) {k64_call(14,1,(long)&c,1,0);}
static void last(void) {mark('L');}
int main(int argc,char **argv) {
    if (!argc) {mark('R'); return 42;}
    if (atexit(last)) return 83;
    mark('M');
    if (argc==2 && argv[1][0]=='E') exit(37);
    if (argc==2 && argv[1][0]=='X') _Exit(39);
    return main(0,argv);
}
'''
MIXED = b'''
typedef void (*fn)(void);
extern fn __init_array_start[], __init_array_end[];
''' + AUTO.replace(b"mark('M');", b"""
    mark('M');
    fn *p;
    for(p=__init_array_start; p<__init_array_end; ++p) (*p)();
""")
MAKE_EXE = b'''
#include <libtcc.h>
int main(void) {
    TCCState *s=tcc_new();
    if (!s || tcc_set_output_type(s,TCC_OUTPUT_EXE) ||
        tcc_add_file(s,"/auto.o",TCC_FILETYPE_BINARY) ||
        tcc_add_file(s,"/trace.o",TCC_FILETYPE_BINARY) ||
        tcc_output_file(s,"/made.bin")) return 80;
    tcc_delete(s);
    return 0;
}
'''
EMBED = b'''
#include <libtcc.h>
int main(void) {
    TCCState *s=tcc_new();
    int (*f)(void);
    int result;
    if (!s || tcc_set_output_type(s,TCC_OUTPUT_MEMORY) ||
        tcc_add_file(s,"/joined.o",TCC_FILETYPE_BINARY) ||
        tcc_add_file(s,"/two.o",TCC_FILETYPE_BINARY) ||
        tcc_relocate(s,TCC_RELOCATE_AUTO)) return 80;
    f=tcc_get_symbol(s,"total");
    if (!f || tcc_get_symbol(s,"__stop_hooks")) return 81;
    result=f();
    tcc_delete(s);
    return result;
}
'''


def clang(source):
    return subprocess.check_output([
        os.environ.get('CLANG', 'clang'), '-target', 'x86_64-unknown-linux-gnu',
        '-O1', '-ffreestanding', '-fPIC', '-x', 'c', '-c', '-', '-o', '-'], input=source)


def priority_unit(label, suffix, clang_attributes=False):
    source = ['void mark(char);']
    for kind, char in [('preinit', label), ('init', label.upper()),
                       ('fini', str(ord(label)-ord('a')+1))]:
        name = kind+label
        if clang_attributes and kind != 'preinit':
            attr = 'constructor' if kind == 'init' else 'destructor'
            source.append(f"static void __attribute__(({attr}({suffix[1:]}))) {name}(void)"
                          f"{{mark('{char}');}}")
        else:
            source.append(f"static void {name}(void) {{mark('{char}');}}")
            source.append(f'void (*const p{name})(void) '
                          f'__attribute__((section(".{kind}_array{suffix}")))={name};')
    return '\n'.join(source).encode()


def check(work, binary, tools):
    paths = suite['fixture_manifest'](suite['builder'], ROOT/'user/desktop-manifest.json')
    files = {p: paths[p] for p in ('/PROGRAMS/AR.BIN', suite['SDK']+'LIB/LIBTCC.A',
                                   suite['SDK']+'LIB/CRT0.O', suite['SDK']+'LIB/LIBC.A')}
    if tools:
        files.update({'/PROGRAMS/TCC.BIN': tools/'ktcc.bin',
                      suite['SDK']+'LIB/LIBTCC.A': tools/'libtcc.a'})
    callbacks = clang(CALLBACKS)
    inputs = {
        'reg.c': REGISTRY, 'one.c': SINGLE, 'main.c': ENTRY,
        'single.c': REGISTRY+SINGLE+ENTRY,
        'two.o': clang(b'const long two __attribute__((section("hooks")))=25;'),
        'arrays.c': ARRAYS, 'cb.o': callbacks, 'embed.c': EMBED,
        'auto.c': AUTO, 'mix.c': MIXED, 'make.c': MAKE_EXE,
        'abc.o': clang(TRACE), 'xyz.o': clang(TRACE.replace(b"'A'", b"'X'")
                                               .replace(b"'B'", b"'Y'").replace(b"'C'", b"'Z'")),
        'direct.c': AUTO+b'''
            static void init(void) {mark('I');}
            static void fini(void) {mark('F');}
            static void (*i)(void) __attribute__((section(".init_array")))=init;
            static void (*f)(void) __attribute__((section(".fini_array")))=fini;
        ''',
        'broken.c': b'int bad __attribute__((section(".init_array")))=1; int main(void){return 0;}',
        'empty.c': b'''
            extern char _etext[], _edata[], _end[];
            extern char __preinit_array_start[], __preinit_array_end[];
            extern char __init_array_start[], __init_array_end[];
            extern char __fini_array_start[], __fini_array_end[];
            int data=9, bss[64];
            int main(void) {
                return (unsigned long)_etext > (unsigned long)&main &&
                    (unsigned long)_edata >= (unsigned long)(&data+1) &&
                    (unsigned long)_end >= (unsigned long)(bss+64) &&
                    __init_array_start==__init_array_end &&
                    __preinit_array_start==__preinit_array_end &&
                    __fini_array_start==__fini_array_end ? 42 : 83;
            }
        ''',
        'own.c': SINGLE+b'''
            long __start_hooks=37;
            extern char __stop_hooks[];
            int main(void) {return __start_hooks+(long)__stop_hooks;}
        ''',
        'absent.c': b'extern int __start_missing; int main(void) {return __start_missing;}',
        'plain.c': b'int main(void) {return 0;}',
    }
    # b, c and d have equal numeric priorities and distinct spellings.
    # c is emitted by KTCC. Padded and plain sections must stay interleaved.
    for label, suffix in zip('abcdefgh', ('.300', '.120', '.00120', '.120',
                                          '.20', '.65535', '', '.0')):
        src = priority_unit(label, suffix, label in 'abd')
        if label == 'c':
            inputs['c.c'] = src
        else:
            inputs[label+'.o'] = clang(src)
    for i, suffix in enumerate(('.', '.-1', '.0x5', '.1a', '.65536', '.4294967296')):
        inputs[f'prio{i}.c'] = priority_unit('a', suffix)
    inputs['d.c'] = priority_unit('d', '.120')
    # Corrupt a real Clang section in place without changing its file bounds.
    assert b'.init_array.300\0' in inputs['a.o']
    inputs['invalid.o'] = inputs['a.o'].replace(b'.init_array.300\0', b'.init_array.3xx\0')
    # Invalid array geometry must fail before replacing a good partial object.
    pos, header = sections(callbacks)['.init_array']
    assert header[1] == 14 and header[5] == 8
    for i, (offset, value) in enumerate([(32, 7), (48, 3), (56, 4), (8, 7)]):
        data = bytearray(callbacks)
        struct.pack_into('<Q', data, pos+offset, value)
        inputs[f'bad{i}.o'] = data
    for name, data in inputs.items():
        path = work/name
        path.write_bytes(data)
        files['/'+name] = path
    cases = [
        ('-run single.c', 17), ('-run empty.c', 42),
        ('-Wl,--defsym,__stop_hooks=5 -run own.c', 42),
        ('-c reg.c -o /reg.o', 0), ('-c one.c -o /one.o', 0),
        ('-r /one.o /reg.o -o /joined.o', 0),
        ('!/programs/ar.bin rcs /hooks.a /two.o', 0),
        ('main.c joined.o hooks.a -o /part.bin', 0), ('!/part.bin', 17),
        ('main.c joined.o --whole-archive hooks.a -o /all.bin', 0), ('!/all.bin', 42),
        ('-shared joined.o two.o -o /hooks.k64', 0),
        ('main.c hooks.def -o /client.bin', 0), ('!/client.bin', 42),
        ('-Wl,--whole-archive -ltcc -run embed.c', 42),
        ('-r cb.o -o /callbacks.o', 0),
        *[(f'-r bad{i}.o -o /callbacks.o', 1) for i in range(4)],
        ('arrays.c callbacks.o -o /arrays.bin', 0), ('!/arrays.bin', 42),
        ('-Wl,-e,main plain.c cb.o -o /arrays.bin', 1), ('absent.c -o /arrays.bin', 1),
        ('broken.c -o /arrays.bin', 1),
        ('!/arrays.bin', 42),
        ('-r abc.o xyz.o -o /trace.o', 0), ('-c auto.c -o /auto.o', 0),
        ('auto.o trace.o -o /auto.bin', 0),
        ('!/auto.bin', 42), ('!/auto.bin E', 37), ('!/auto.bin X', 39),
        ('trace.o -run auto.c', 42), ('trace.o -run mix.c', 42),
        ('-run direct.c', 42), ('-run plain.c', 0),
        ('-Wl,--whole-archive -ltcc -run make.c', 0), ('!/made.bin', 42),
        (suite['SDK']+'LIB/CRT0.O auto.o trace.o -lc -o /crt.bin', 0), ('!/crt.bin', 42),
        ('-c c.c -o /c.o', 0),
        ('-r a.o b.o c.o d.o -o /early.o', 0),
        ('-r early.o e.o f.o g.o -o /late.o', 0),
        *[(f'-r prio{i}.c -o /late.o', 1) for i in range(6)],
        ('-r invalid.o -o /late.o', 1),
        ('-Wl,--section-alignment=1000 auto.o late.o h.o -o /ordered.bin', 0),
        ('!/ordered.bin', 42),
        ('a.o b.o c.o d.o e.o f.o g.o h.o -run mix.c', 42),
        ('b.o c.c d.c -run auto.c', 42),
        ('!/programs/ar.bin rcs /prio.a /d.o /c.o /b.o', 0),
        ('--whole-archive prio.a -run auto.c', 42),
    ]
    traces = {
        '!/auto.bin': b'AXBYMRLZC', '!/auto.bin E': b'AXBYMLZC', '!/auto.bin X': b'AXBYM',
        'trace.o -run auto.c': b'AXBYMRLZC', 'trace.o -run mix.c': b'AXMBYRLZC',
        '-run direct.c': b'IMRLF', '!/made.bin': b'AXBYMRLZC', '!/crt.bin': b'AXBYMRLZC',
        '!/ordered.bin': b'hebcdafgHEBCDAFGMRL76143258',
        'a.o b.o c.o d.o e.o f.o g.o h.o -run mix.c': b'hebcdafgMHEBCDAFGRL76143258',
        'b.o c.c d.c -run auto.c': b'bcdBCDMRL432',
        '--whole-archive prio.a -run auto.c': b'dcbDCBMRL234',
    }
    results = suite['run_batch'](work, binary, files, [cmd for cmd, _ in cases], memory=256)
    for (cmd, expected), (rc, log) in zip(cases, results):
        assert rc == expected, (cmd, rc, log[:500])
        if expected == 1:
            needle = (b'explicit iteration' if cmd.startswith('-Wl,-e') else
                      b'invalid callback array' if cmd.startswith(('broken', '-r prio')) else
                      b'__start_missing' if cmd.startswith('absent') else b'invalid ELF64 object')
            assert needle in log, (cmd, log[:500])
        if cmd in traces:
            assert log == traces[cmd], (cmd, log)
    disk = suite['fat']['Fat32']((work/'disk.img').read_bytes(), long_names=True)
    exports = disk.read('/hooks.def').split(b'EXPORTS')[1].split()
    assert exports == [b'total', b'two'], exports
    table = symbols(disk.read('/joined.o'))
    assert all(not table[s][1] for s in ('__start_hooks', '__stop_hooks'))
    table = sections(disk.read('/callbacks.o'))
    for name, typ in [('preinit', 16), ('init', 14), ('fini', 15)]:
        h = table['.'+name+'_array'][1]
        assert (h[1], h[5], h[9]) == (typ, 8, 8)
        assert table['.rela.'+name+'_array'][1][5] == 24
    print('PASS KTCC section boundaries, archives, partial links, K64LIB03 and libtcc')
    print('PASS Clang ELF64 array types, callback order, explicit definitions and output protection')
    print('PASS automatic callbacks, mixed iteration, argv, recursion, return, exit, _Exit and CRT0')
    table = sections(disk.read('/late.o'))
    for kind in ('preinit', 'init', 'fini'):
        for suffix in ('.00120', '.300', '.20', '.65535', ''):
            name = '.'+kind+'_array'+suffix
            assert table[name][1][5] == 8 and table['.rela'+name][1][5] == 24
    print('PASS stable decimal priorities, padded suffixes, nested partial links and invalid priorities')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir', type=Path, default=ROOT/'build/fasm2')
    parser.add_argument('--tools', type=Path, help='override the guest compiler and libtcc')
    args = parser.parse_args()
    with tempfile.TemporaryDirectory(prefix='k64-boundaries.', dir='/tmp') as work:
        check(Path(work), args.bin_dir.resolve(), args.tools)
