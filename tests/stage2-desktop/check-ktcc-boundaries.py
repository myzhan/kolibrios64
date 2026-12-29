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


def check(work, binary, tools):
    paths = suite['fixture_manifest'](suite['builder'], ROOT/'user/desktop-manifest.json')
    files = {p: paths[p] for p in ('/PROGRAMS/AR.BIN', suite['SDK']+'LIB/LIBTCC.A')}
    if tools:
        files.update({'/PROGRAMS/TCC.BIN': tools/'ktcc.bin',
                      suite['SDK']+'LIB/LIBTCC.A': tools/'libtcc.a'})
    callbacks = clang(CALLBACKS)
    inputs = {
        'reg.c': REGISTRY, 'one.c': SINGLE, 'main.c': ENTRY,
        'single.c': REGISTRY+SINGLE+ENTRY,
        'two.o': clang(b'const long two __attribute__((section("hooks")))=25;'),
        'arrays.c': ARRAYS, 'cb.o': callbacks, 'embed.c': EMBED,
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
        ('plain.c cb.o -o /arrays.bin', 1), ('absent.c -o /arrays.bin', 1),
        ('!/arrays.bin', 42),
    ]
    results = suite['run_batch'](work, binary, files, [cmd for cmd, _ in cases], memory=256)
    for (cmd, expected), (rc, log) in zip(cases, results):
        assert rc == expected, (cmd, rc, log[:500])
        if expected == 1:
            needle = (b'explicit iteration' if cmd.startswith('plain') else
                      b'__start_missing' if cmd.startswith('absent') else b'invalid ELF64 object')
            assert needle in log, (cmd, log[:500])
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


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir', type=Path, default=ROOT/'build/fasm2')
    parser.add_argument('--tools', type=Path, help='override the guest compiler and libtcc')
    args = parser.parse_args()
    with tempfile.TemporaryDirectory(prefix='k64-boundaries.', dir='/tmp') as work:
        check(Path(work), args.bin_dir.resolve(), args.tools)
