#!/usr/bin/env python3
"""Check KTCC's builtin feature queries, assumptions, traps and upstream macros."""
import argparse
import os
from pathlib import Path
import re
import runpy
import subprocess
import tempfile

HERE = Path(__file__).resolve().parent
suite = runpy.run_path(str(HERE/'check-ktcc-upstream.py'))
ROOT = suite['ROOT']

SOURCE = br'''
#ifndef __has_builtin
#error missing feature query
#endif
#if !defined(__has_builtin) || !__has_builtin(__builtin_assume)
#error no assume
#endif
#define HAS(id) __has_builtin(id)
#define JOIN(name) HAS(__builtin_ ## name)
#define PROMISE __builtin_assume
#if !HAS(PROMISE) || !JOIN(trap) || !HAS(__builtin_unreachable)
#error wrapper macro failed
#endif
#if __has_builtin(PROMISE)
#error direct query expanded a macro alias
#endif
#define __builtin_trap 0
#if !__has_builtin(__builtin_trap)
#error feature detection depends on user macro replacement
#endif
#undef __builtin_trap
#if HAS(not_a_builtin) || HAS(__builtin_not_supported)
#error spurious builtin
#endif
#define QUERY __has_builtin
_Static_assert(QUERY(__builtin_choose_expr) && __has_builtin(__builtin_memcpy), "query");
_Static_assert(!__has_builtin(unknown_name), "unknown");
#define IS_VOID(expr) __builtin_types_compatible_p(__typeof__(expr),void)
_Static_assert(IS_VOID(__builtin_trap()), "trap");
_Static_assert(IS_VOID(__builtin_unreachable()), "unreachable");
_Static_assert(IS_VOID(__builtin_assume(1)), "assume");
extern int missing(void);
static inline int unused(void) { return missing(); }
static int count;
static int step(void) {return ++count;}
int check(void) {
    int x=42;
    int *p=&x;
    __builtin_assume(x++);
    __builtin_assume(missing());
    __builtin_assume(unused());
    __builtin_assume(step() == 0);
    __builtin_assume(p && *p && ++count);
    __builtin_assume(++count ? (x=9) : step());
    __builtin_assume(1.0);
    __builtin_assume(p);
    __builtin_assume(step);
#ifndef __clang__
    __builtin_assume(({ if (p) return 1; ++x; }));
#endif
    __builtin_choose_expr(1, (void)0, __builtin_trap());
    __builtin_choose_expr(0, __builtin_unreachable(), (void)0);
    if (x != 42 || count) return 2;
    return x;
}
'''
MAIN = b'int check(void);int main(void){return check();}\n'
EMBED = br'''
#include <libtcc.h>
int main(void) {
    TCCState *s = tcc_new();
    if (!s || tcc_set_output_type(s,TCC_OUTPUT_MEMORY) ||
        tcc_compile_string(s, "#if !__has_builtin(__builtin_assume) || __has_builtin(__builtin_missing)\n"
                              "#error wrong answer\n#endif\n"
                              "extern int missing(void);"
                              "int test(void){int x=41;__builtin_assume(missing() && ++x);"
                              "return x+__has_builtin(__builtin_trap);}") ||
        tcc_relocate(s,TCC_RELOCATE_AUTO)) return 1;
    int (*f)(void) = tcc_get_symbol(s,"test");
    int rc = f ? f() : 2;
    tcc_delete(s);
    return rc;
}
'''


def probes():
    # The checked-in dispatch is shared with the guest self-host build.
    # Header tokens outside these function cases must never imply support.
    tree = ROOT/'user/ktcc/source'
    names = re.findall(r'DEF\((TOK_\w+), "(__\w+)"\)', (tree/'tcctok.h').read_text())
    dispatch = set(re.findall(r'\bcase (TOK_\w+):', (tree/'tccgen.c').read_text()))
    supported = [name for token, name in names if token in dispatch
                 and name.startswith(('__builtin_', '__sync_', '__atomic_'))
                 and name != '__builtin_va_start']  # Only for PE targets.
    assert len(supported) > 120
    checks = [f'#if !__has_builtin({name})\n#error missing {name}\n#endif\n'
              for name in supported]
    for name in ('__builtin_va_start', '__builtin_ia32_pause', '__builtin_sin',
                 '__builtin_memcpy_chk', '__builtin_addressof', '__atomic_load',
                 '__sync_missing', '_Alignof', '_Static_assert', 'inline', 'memcpy'):
        checks.append(f'#if __has_builtin({name})\n#error unexpected {name}\n#endif\n')
    checks.append('int main(void){return 41+__has_builtin(__builtin_assume);}\n')
    return ''.join(checks).encode(), len(supported)


def upstream():
    sdk = suite['REFERENCE'].resolve().parents[2]/'contrib/sdk/sources'
    cdefs = sdk/'newlib/libc/include/sys/cdefs.h'
    mesa = sdk/'Mesa/mesa-10.6.0/src/util/macros.h'
    if not cdefs.is_file() or not mesa.is_file():
        return None
    defs = cdefs.read_bytes().replace(b'\r\n', b'\n')
    parts = []
    for start in (b'#ifndef\t__has_builtin', b'#if __GNUC_PREREQ__(4, 6) || __has_builtin'):
        i = defs.index(start)
        parts.append(defs[i:defs.index(b'#endif', i)+6]+b'\n')
    return (b'#define __GNUC_PREREQ__(x,y) 0\n#define assert(expr) ((void)0)\n'
            b'#define HAVE___BUILTIN_EXPECT 1\n#define HAVE___BUILTIN_UNREACHABLE 1\n'
            + b''.join(parts) + mesa.read_bytes() + br'''
int main(int argc, char **argv) {
    int x = 42;
    assume(x++ == 42);
    if (unlikely(argc == 2)) __unreachable();
    if (unlikely(argc == 3)) unreachable("mesa");
    return x;
}
''')


def check(work, binary, host):
    sdk = suite['SDK']
    files = suite['fixture_manifest'](suite['builder'], ROOT/'user/desktop-manifest.json')
    extra = {p: f for p, f in files.items() if p.startswith(sdk+'SOURCE')
             or p in (sdk+'BOOT.TXT', sdk+'LIB/LIBTCC.A')}
    clang = [os.environ.get('CLANG','clang'), '-target','x86_64-unknown-linux-gnu',
             '-O0','-std=gnu11','-ffreestanding','-fPIC','-Wno-assume','-Wno-pointer-bool-conversion',
             '-x','c','-c','-','-o','-']
    query, count = probes()
    inputs = {'has.c': SOURCE, 'main.c': MAIN, 'embed.c': EMBED, 'query.c': query,
              'ref.o': subprocess.check_output(clang, input=SOURCE),
              'trap.c': b'int main(void){__builtin_trap();return 2;}',
              'stop.c': b'int main(void){__builtin_unreachable();return 3;}',
              'undef.c': b'#undef __has_builtin\n#ifdef __has_builtin\n#error undef failed\n'
                         b'#endif\n#define __has_builtin(x) 42\nint main(void){return __has_builtin(y);}'}
    cases = [
        ('ref.o -run main.c', 42), ('-Werror -c has.c -o /has.o', 0),
        ('has.o -run main.c', 42), ('-Werror -run query.c',42),
        ('-E -P0 -o /out.i /has.c',0), ('out.i -run main.c',42),
        ('-E -dM /has.c',0), ('-run undef.c',42),
        ('-Wl,--whole-archive -ltcc -run embed.c',42),
        ('-o /trap.bin trap.c',0), ('!/trap.bin',-9),
        ('-o /stop.bin stop.c',0), ('!/stop.bin',-9),
        ('@'+sdk+'BOOT.TXT -o /self.bin',0), ('!/self.bin -c has.c -o /self.o',0),
        ('self.o -run main.c',42), ('!/self.bin -run query.c',42),
    ]
    original = upstream()
    if original:
        inputs['sdk.c'] = original
        cases += [('-Werror -o /sdk.bin sdk.c',0), ('!/sdk.bin',42),
                  ('!/sdk.bin a',-9), ('!/sdk.bin a b',-9), ('!/self.bin -run sdk.c',42)]
    bad = ['__has_builtin()', '__has_builtin(1)', '__has_builtin(x,y)', '__has_builtin(x+y)',
           '__has_builtin(__builtin_trap())', '__builtin_trap(x)', '__builtin_unreachable(x)',
           '__builtin_assume()', '__builtin_assume(1,2)', '__builtin_assume((void)0)',
           '__builtin_assume(y)', '__builtin_assume(point)', 'x=__builtin_trap()']
    for i, expr in enumerate(bad):
        inputs[f'bad{i}.c'] = ('int f(int x){struct{int x;} point;'+expr+';return x;}').encode()
        cases.append((f'-c bad{i}.c -o /has.o',1))
    cases.append(('has.o -run main.c',42))
    for name, data in inputs.items():
        (work/name).write_bytes(data)
        extra['/'+name] = work/name
    if host:
        subprocess.run([host, '-c has.c -o host.o'], cwd=work, check=True)
        extra['/host.o'] = work/'host.o'
        cases.append(('host.o -run main.c',42))
    results = suite['run_batch'](work, binary, extra, [cmd for cmd,_ in cases], memory=256)
    for (cmd, expected), (rc, out) in zip(cases, results, strict=True):
        assert rc == expected, (cmd, rc, out[:400])
        if expected == 1:
            assert b'error:' in out, (cmd, out[:400])
        if cmd == '-E -dM /has.c':
            assert b'#define __has_builtin(x)' in out, out[:500]
    disk = suite['fat']['Fat32']((work/'disk.img').read_bytes(), long_names=True)
    assert b'__has_builtin' not in disk.read('/out.i')
    obj = disk.read('/has.o')
    assert obj == disk.read('/self.o') and b'missing' not in obj
    if host:
        assert obj == (work/'host.o').read_bytes()
    print('PASS', len(cases), 'cases,', count, 'supported builtin probes, trap, assume and libtcc')
    if original:
        print('PASS original newlib __unreachable and Mesa assume/unreachable macros')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir', type=Path, default=ROOT/'build/fasm2')
    parser.add_argument('--host', type=Path)
    args = parser.parse_args()
    with tempfile.TemporaryDirectory(prefix='k64-has.', dir='/tmp') as temp:
        check(Path(temp), args.bin_dir.resolve(), args.host and args.host.resolve())
