#!/usr/bin/env python3
"""Check original TinyCC aliases and ELF64 binding in guest executables and modules."""
import argparse
from pathlib import Path
import runpy
import tempfile

HERE = Path(__file__).resolve().parent
suite = runpy.run_path(str(HERE/'check-ktcc-upstream.py'))
symbols = runpy.run_path(str(HERE/'check-ktcc-options.py'))['symbols']
ROOT = suite['ROOT']

LIB = b'''
extern int forward(int n) __attribute__((alias("step")));
extern int step(int n) __attribute__((__alias__("actual")));
extern long *get(void);
extern long weakdata __attribute__((weak, alias("cell")));
extern long data __attribute__((alias("cell")));
int fallback(void);
static int (*const before)(void)=fallback;
static int original(void) {return 17;}
int fallback(void) __attribute__((weak, alias("original")));
static int actual(int n) {return n+1;}
static long guard=19;
static long cell=25;
static long zero[3];
extern long storage[3] __attribute__((alias("zero")));
static int local(int n) __attribute__((alias("actual")));
static inline int small(int n) {return n-1;}
extern int minus(int n) __attribute__((alias("small")));
long *get(void) {return &cell;}
int status(void) {
    if (get()!=&data || &storage[1]!=&zero[1] || data!=25 || guard!=19 ||
        step!=forward || local!=actual || forward(39)!=40 || minus(43)!=42) return 80;
    storage[1]=4;
    if (zero[1]!=4 || fallback!=before) return 81;
    return before()+weakdata;
}
'''
MAIN = b'int status(void); int main(void) {return status();}\n'
STRONG = b'int fallback(void) {return 40;} long weakdata=3;'
EMBED = br'''
#include <libtcc.h>
int main(void) {
    TCCState *s=tcc_new();
    if (!s || tcc_set_output_type(s,TCC_OUTPUT_MEMORY) ||
        tcc_compile_string(s,"int value(void) __attribute__((alias(\"body\")));"
          "int body(void) {return 42;}") ||
        tcc_relocate(s,TCC_RELOCATE_AUTO)) return 1;
    int (*f)(void)=tcc_get_symbol(s,"value");
    int result=(f && f==tcc_get_symbol(s,"body"))?f():82;
    tcc_delete(s);
    return result;
}
'''


def original():
    # The original combined test disables the weak-symbol block with
    # #ifdef __0. Compile the unchanged alias declarations on their own.
    source = (suite['UPSTREAM']/'tcctest.c').read_bytes()
    start = source.index(b'static const size_t dummy = 0;')
    stop = source.index(b'int weak_toolate()', start)
    return b'#include <stddef.h>\n'+source[start:stop]+b'''
        int main(void) {
            return some_lib_func()==444 && some_lib_func==dummy_impl_of_slf &&
                &weak_dummy1==&dummy && &weak_dummy2==&dummy &&
                &weak_dummy3==&dummy ? 42 : 1;
        }
    '''


def inspect(data, pairs):
    table = symbols(data)
    for alias, target, binding in pairs:
        a, t = table[alias], table[target]
        assert a[0] == binding and a[1:] == t[1:] and a[1] and a[3], (alias, a, target, t)


def check(work, binary, tools):
    files = suite['fixture_manifest'](suite['builder'], ROOT/'user/desktop-manifest.json')
    lib = suite['SDK']+'LIB/LIBTCC.A'
    extra = {p: files[p] for p in (lib, '/PROGRAMS/AR.BIN')}
    if tools:
        extra.update({'/PROGRAMS/TCC.BIN': tools/'ktcc.bin', lib: tools/'libtcc.a'})
    inputs = {'up.c': original(), 'lib.c': LIB, 'main.c': MAIN, 'strong.c': STRONG,
              'embed.c': EMBED, 'simple.c': b'''
                int real(int x) {return x+2;}
                int other(int x) __attribute__((alias("real")));
              ''',
              'long.c': ('\n'.join(f'int a{i}(void) __attribute__((alias("a{i+1}")));'
                                  for i in range(1024))+
                         '\nint a1024(void){return 42;} int main(void){return a0();}').encode()}
    invalid = [
        'int f(void) __attribute__((alias("missing")));',
        'extern int a __attribute__((alias("b"))); extern int b __attribute__((alias("a")));',
        'int f(void) __attribute__((alias("f")));',
        'int a=1; int f(void) __attribute__((alias("a")));',
        'int f(int n){return n;} int a(void) __attribute__((alias("f")));',
        'long x; extern int y __attribute__((alias("x")));',
        'long x[2]; extern long y[3] __attribute__((alias("x")));',
        'extern int x; extern int y __attribute__((alias("x")));',
        'int a; int b __attribute__((alias("a")));',
        'int a; extern int b __attribute__((alias("a")))=1;',
        'int f(void) __attribute__((alias("")));',
        'int a; extern int b __attribute__((alias("a"),alias("a")));',
        'int a; extern int b __attribute__((alias("a"))); int b=3;',
    ]
    for i, src in enumerate(invalid):
        inputs[f'bad{i}.c'] = src.encode()
    for name, data in inputs.items():
        path = work/name
        path.write_bytes(data)
        extra['/'+name] = path
    cases = [
        ('-c up.c -o /up.o', 0), ('up.o -o /up.bin', 0), ('!/up.bin', 42),
        ('-c lib.c -o /lib.o', 0), ('-c strong.c -o /strong.o', 0),
        ('-r lib.o -o /part.o', 0), ('-r part.o -o /again.o', 0),
        ('again.o -run main.c', 42),
        ('strong.o lib.o -run main.c', 43), ('lib.o strong.o -run main.c', 43),
        ('strong.c lib.c -run main.c', 43), ('lib.c strong.c -run main.c', 43),
        ('!/programs/ar.bin rcs /libx.a /again.o', 0),
        ('main.c libx.a -o /ar.bin', 0), ('!/ar.bin', 42),
        ('-shared lib.o -o /aliases.k64', 0),
        ('main.c aliases.def -o /client.bin', 0), ('!/client.bin', 42),
        ('-fleading-underscore -c simple.c -o /names.o', 0),
        ('-Wl,--whole-archive -ltcc -run embed.c', 42), ('-run long.c', 42),
        *[(f'-c bad{i}.c -o /again.o', 1) for i in range(len(invalid))],
        ('again.o -run main.c', 42),
    ]
    results = suite['run_batch'](work, binary, extra, [cmd for cmd, _ in cases], memory=256)
    for (cmd, expected), (rc, log) in zip(cases, results):
        assert rc == expected, (cmd, rc, log[:500])
        if rc == 1:
            assert b'error:' in log and b'alias' in log, (cmd, log[:500])
    disk = suite['fat']['Fat32']((work/'disk.img').read_bytes(), long_names=True)
    inspect(disk.read('/up.o'), [(f'weak_dummy{i}', 'dummy', 2) for i in range(1, 4)] +
            [('some_lib_func', 'dummy_impl_of_slf', 2)])
    inspect(disk.read('/names.o'), [('_other', '_real', 1)])
    for name in ('lib', 'part', 'again'):
        inspect(disk.read('/'+name+'.o'), [
            ('forward', 'actual', 1), ('step', 'actual', 1), ('local', 'actual', 0),
            ('data', 'cell', 1), ('weakdata', 'cell', 2), ('storage', 'zero', 1),
            ('minus', 'small', 1), ('fallback', 'original', 2)])
    assert disk.read('/part.o') == disk.read('/again.o')
    print('PASS original tcctest.c aliases, ELF64 values, object sizes, binding and decoration')
    print('PASS weak overrides, forward aliases, chains, static inline, archives, K64LIB03 and libtcc')
    print('PASS', len(invalid), 'invalid aliases rejected without replacing output')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir', type=Path, default=ROOT/'build/fasm2')
    parser.add_argument('--tools', type=Path)
    args = parser.parse_args()
    with tempfile.TemporaryDirectory(prefix='k64-alias.', dir='/tmp') as work:
        check(Path(work), args.bin_dir.resolve(), args.tools)
