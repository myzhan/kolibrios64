#!/usr/bin/env python3
"""Compare overflow predicates in KTCC and the guest seed with exact Python integers."""
import argparse
from itertools import product
import operator
from pathlib import Path
import runpy
import tempfile

HERE = Path(__file__).resolve().parent
suite = runpy.run_path(str(HERE/'check-ktcc-upstream.py'))
ROOT = suite['ROOT']
OPS = [('add', operator.add), ('sub', operator.sub), ('mul', operator.mul)]
SIGNS = list(product((False, True), repeat=2))
VALUES = [0, 1, 2, 7, 15, 16, 31, 32, 127, 128, 255, 256, 32767, 32768, 65535,
          65536, 2**31-1, 2**31, 2**32-1, 2**32, 2**62-1, 2**62, 2**63-1, 2**63,
          2**63+1, 2**64-32769, 2**64-129, 2**64-2, 2**64-1]


def targets():
    for signed in (False, True):
        sign = 'signed' if signed else 'unsigned'
        for bits, name in ((8, 'char'), (16, 'short'), (32, 'int'), (64, 'long')):
            yield bits, signed, f'({sign} {name})0'
        for bits in (1, 5, 17, 63):
            yield bits, signed, f'fields.{sign[0]}{bits}'


def expected(x, y, sx, sy):
    if sx and x >= 1 << 63:
        x -= 1 << 64
    if sy and y >= 1 << 63:
        y -= 1 << 64
    mask = 0
    for i, ((_, op), (bits, signed, _)) in enumerate(product(OPS, targets())):
        limit = 1 << (bits - signed)
        if not -(limit if signed else 0) <= op(x, y) < limit:
            mask |= 1 << i
    return mask


def matrix():
    body = ['typedef unsigned long long U;', 'static struct {']
    for signed in ('signed', 'unsigned'):
        for width in (1, 5, 17, 63):
            body.append(f'{signed} long {signed[0]}{width}:{width};')
    body.append('} fields;')
    for index, (sx, sy) in enumerate(SIGNS):
        a, b = ('(long)x' if sx else 'x'), ('(long)y' if sy else 'y')
        body.append(f'U calc{index}(U x, U y) {{ U m=0;')
        for i, ((op, _), (_, _, target)) in enumerate(product(OPS, targets())):
            body.append(f'm |= (U)__builtin_{op}_overflow_p({a},{b},{target}) << {i};')
        body.append('return m; }')
    # The same edge inputs must also fold in a static initializer.
    body.append('static const unsigned char folded[] = {')
    for i, ((op, _), (_, _, target)) in enumerate(product(OPS, targets())):
        x, y = VALUES[(i*7) % len(VALUES)], VALUES[(i*13+4) % len(VALUES)]
        sx, sy = SIGNS[i % 4]
        a = ('(long)' if sx else '') + hex(x)+'ULL'
        b = ('(long)' if sy else '') + hex(y)+'ULL'
        bit = (expected(x, y, sx, sy) >> i) & 1
        body.append(f'__builtin_{op}_overflow_p({a},{b},{target}) == {bit},')
    body.append('}; int constants(void) {for(int i=0;i<sizeof(folded);++i) '
                'if(!folded[i]) return i+1; return 0;}')
    driver = ['typedef unsigned long long U;', 'int constants(void);',
              'int printf(const char *,...);']
    driver.extend(f'U calc{i}(U,U);' for i in range(4))
    driver.append('static const U cases[][6] = {')
    for x, y in product(VALUES, repeat=2):
        row = [x, y] + [expected(x, y, *s) for s in SIGNS]
        driver.append('{'+','.join(hex(k)+'ULL' for k in row)+'},')
    driver.extend(['};', 'int main(void) { int c=constants(); if(c) return 70+c;',
                   'for(int i=0; i<sizeof(cases)/sizeof(cases[0]); ++i) {',
                   'const U *p=cases[i]; U got;'])
    for i in range(4):
        driver.append(f'got=calc{i}(p[0],p[1]); if (got!=p[{i+2}]) {{'
                      f'printf("row %d pair {i} delta %llx",i,got^p[{i+2}]); return 4; }}')
    driver.append('} return 42; }')
    return ('\n'.join(body)+'\n').encode(), ('\n'.join(driver)+'\n').encode()


DIRECT = b'''
enum { sum=__builtin_add_overflow_p(0x7fffffffffffffffL,1,0L),
       sub=__builtin_sub_overflow_p(0UL,1,0U),
       mul=__builtin_mul_overflow_p(1UL<<63,-1,0L) };
typedef char verify[sum && sub && !mul ? 1 : -1];
static int a,b,c;
static long left(void) { ++a; return -1; }
static unsigned long right(void) { ++b; return 129; }
static signed char probe(void) { ++c; return 3; }
static struct { signed int x:5; unsigned int y:5; } fields={4,12};
static unsigned short results[]={7,11};
int main(void) {
    int j=0;
    if (sizeof(__builtin_add_overflow_p(left(),right(),probe()))!=sizeof(_Bool) ||
        __builtin_constant_p(__builtin_add_overflow_p(left(),right(),probe())) ||
        !__builtin_constant_p(__builtin_add_overflow_p(2,3,fields.x)) ||
        __builtin_constant_p(__builtin_sub_overflow_p(2,3,(j++,0))) || j || a || b || c)
        return 1;
    if (!__builtin_add_overflow_p(left(),right(),probe()) || a!=1 || b!=1 || c!=1) return 2;
    if (__builtin_add_overflow_p(1,2,probe()) || c!=2) return 3;
    if (!__builtin_mul_overflow_p(65536,1,results[j++]) ||
        j!=1 || results[0]!=7 || results[1]!=11) return 4;
    if (!__builtin_add_overflow_p(15,1,fields.x) ||
        __builtin_add_overflow_p(15,1,fields.y) ||
        __builtin_sub_overflow_p(-15,1,fields.x) ||
        !__builtin_sub_overflow_p(-16,1,fields.x)) return 5;
    if (fields.x!=4 || fields.y!=12) return 6;
    unsigned long value=1UL<<63;
    if (__builtin_mul_overflow_p(value,-1,0L) ||
        !__builtin_mul_overflow_p(-1,value,0UL) ||
        !__builtin_add_overflow_p(value,value,0UL)) return 7;
    if (!__builtin_mul_overflow_p(left(),right(),(c++,(signed char)0)) ||
        a!=2 || b!=2 || c!=3) return 8;
    if (__builtin_add_overflow_p(1,2,(int)sizeof(j++)) || j!=1) return 9;
    return 42;
}
'''
EMBED = b'''
#include <libtcc.h>
int main(void) {
    TCCState *s=tcc_new();
    if(!s || tcc_set_output_type(s,TCC_OUTPUT_MEMORY) ||
       tcc_compile_string(s,"int pred(long x){struct {signed int f:4;} t;"
          "return 40+__builtin_add_overflow_p(7,x,t.f)+__builtin_sub_overflow_p(0,1,0U);}") ||
       tcc_relocate(s,TCC_RELOCATE_AUTO)) return 1;
    int (*f)(long)=tcc_get_symbol(s,"pred");
    int result=f?f(1):2;
    tcc_delete(s);
    return result;
}
'''


def check(work, binary):
    calc, main = matrix()
    sdk = suite['SDK']
    files = suite['fixture_manifest'](suite['builder'], ROOT/'user/desktop-manifest.json')
    extra = {p: f for p, f in files.items() if p.startswith(sdk+'SOURCE')
             or p in (sdk+'BOOT.TXT', sdk+'LIB/LIBTCC.A')}
    inputs = {'calc.c': calc, 'main.c': main, 'direct.c': DIRECT, 'embed.c': EMBED}
    invalid = [
        'int x; int a=__builtin_add_overflow_p(x,1,0);',
        'int x; int a=__builtin_add_overflow_p(1,2,x++);',
        'int f(void); int a=__builtin_mul_overflow_p(1,2,(f(),0));',
        'int f(void){return __builtin_mul_overflow_p(1,2,(int*)0);}',
        'int f(void){return __builtin_sub_overflow_p(1,2,(_Bool)0);}',
        'enum E{A}; int f(enum E e){return __builtin_sub_overflow_p(1,2,e);}',
        'int f(void){return __builtin_add_overflow_p(1,2,3.0);}',
        'int f(void){return __builtin_mul_overflow_p(1.0,2,3);}',
        'int f(void){return __builtin_sub_overflow_p(1,2);}',
    ]
    inputs.update((f'bad{i}.c', data.encode()) for i, data in enumerate(invalid))
    for name, data in inputs.items():
        (work/name).write_bytes(data)
        extra['/'+name] = work/name
    cases = [
        ('-run direct.c', 42), ('-Wl,--whole-archive -ltcc -run embed.c', 42),
        ('-c calc.c -o /calc.o', 0), ('-c main.c -o /main.o', 0),
        ('main.o calc.o -o /test.bin', 0), ('!/test.bin', 42),
        ('@'+sdk+'BOOT.TXT -o /self.bin', 0), ('!/self.bin -run direct.c', 42),
        ('!/self.bin -c calc.c -o /self.o', 0), ('main.o self.o -o /test.bin', 0),
        ('!/test.bin', 42),
        *[(f'-c bad{i}.c -o /calc.o', 1) for i in range(len(invalid))],
    ]
    results = suite['run_batch'](work, binary, extra, [cmd for cmd, _ in cases], memory=256)
    for (cmd, expected), (rc, log) in zip(cases, results):
        assert rc == expected, (cmd, rc, log[:500])
        if expected == 1:
            assert b'error:' in log, (cmd, log[:500])
    disk = suite['fat']['Fat32']((work/'disk.img').read_bytes(), long_names=True)
    assert disk.read('/calc.o') == disk.read('/self.o')
    print('PASS', len(VALUES)**2*len(SIGNS)*len(OPS)*len(list(targets())),
          'exact integer predicates per compiler, bitfields and folded initializers')
    print('PASS third argument side effects, libtcc, self-hosting and invalid input protection')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir', type=Path, default=ROOT/'build/fasm2')
    args = parser.parse_args()
    with tempfile.TemporaryDirectory(prefix='k64-pred.', dir='/tmp') as temp:
        check(Path(temp), args.bin_dir.resolve())
