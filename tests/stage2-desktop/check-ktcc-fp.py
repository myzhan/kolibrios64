#!/usr/bin/env python3
"""Check native IEEE-754 predicates and quiet C99 comparisons in the guest."""
import argparse
import os
from pathlib import Path
import runpy
import subprocess
import tempfile

HERE = Path(__file__).resolve().parent
suite = runpy.run_path(str(HERE/'check-ktcc-upstream.py'))
ROOT = suite['ROOT']

SOURCE = br'''
#include <math.h>
#include <float.h>
static volatile float f_inf=-HUGE_VALF;
static volatile double d_inf=-HUGE_VAL;
static volatile long double l_inf=-HUGE_VALL;
static volatile float f_nan=__builtin_nanf("");
static volatile double d_nan=__builtin_nan("");
static volatile long double l_nan=__builtin_nanl("");
_Static_assert(__builtin_isinf(__builtin_inf()), "infinity");
_Static_assert(__builtin_isinf(__builtin_infl()), "long double infinity");
_Static_assert(__builtin_isnan(NAN), "NaN");
#ifndef __clang__
/* Clang 18 lacks constant folding for these three runtime predicates. */
_Static_assert(__builtin_signbitf(-0.0f) && __builtin_signbitl(-0.0L), "negative zero");
_Static_assert(__builtin_isgreater(2.0,1.0f), "constant comparison");
_Static_assert(__builtin_isunordered(NAN,1.0), "constant NaN");
#endif
_Static_assert(__builtin_fpclassify(3,4,5,6,7,0.0L)==7, "custom codes");
#define KIND(x) __builtin_fpclassify(-42,29,-17,3,9,(x))
#define CHECK(T, tiny, neginf, nan) do { \
    volatile T z=-0.0, x=2.0, y=3.0, t=(tiny); \
    if (fpclassify(z)!=FP_ZERO || !signbit(z) || signbit(-z) || KIND(z)!=9) return 1; \
    if (fpclassify(x)!=FP_NORMAL || !isnormal(x) || !isfinite(x) || KIND(x)!=-17) return 2; \
    if (fpclassify(t)!=FP_SUBNORMAL || isnormal(t) || !isfinite(t) || KIND(t)!=3) return 3; \
    if (fpclassify(neginf)!=FP_INFINITE || isfinite(neginf) || KIND(neginf)!=29) return 4; \
    if (isinf(neginf)!=-1 || isinf(-(neginf))!=1 || isinf(z) || !signbit(neginf)) return 5; \
    if (fpclassify(nan)!=FP_NAN || !isnan(nan) || isfinite(nan) || KIND(nan)!=-42) return 6; \
    if (!signbit(-(nan)) || signbit(nan) || isinf(nan) || isnan(neginf)) return 7; \
    if (!isless(x,y) || !islessequal(x,y) || !islessequal(x,x) || isgreater(x,x)) return 8; \
    if (!isgreater(y,x) || !isgreaterequal(y,y) || !islessgreater(y,x) || islessgreater(x,x)) return 9; \
    if (isgreater(nan,x) || isgreaterequal(x,nan) || isless(x,nan) || islessequal(nan,x)) return 10; \
    if (islessgreater(nan,x) || !isunordered(nan,x) || !isunordered(x,nan) || isunordered(x,y)) return 11; \
    if (islessgreater(-z,z) || !isgreater(t,z) || !isless(-t,z)) return 12; \
} while(0)
static int seen;
static double side(double x) { ++seen; return x; }
static long double wide(long double x) { ++seen; return x; }
int check(void) {
    union { unsigned n; float x; } f;
    union { unsigned long n; double x; } d;
    union { unsigned long n[2]; long double x; } l;
    f.n=1;
    d.n=1;
    l.n[0]=1;
    l.n[1]=0;
    CHECK(float, f.x, f_inf, f_nan);
    CHECK(double, d.x, d_inf, d_nan);
    CHECK(long double, l.x, l_inf, l_nan);
    if (!isgreater(side(2),1) || !isless(0.5f,side(1)) || seen!=2) return 13;
    if (fpclassify(side(1))!=FP_NORMAL || seen!=3) return 14;
    if (!isunordered(side(NAN),wide(1)) || seen!=5) return 15;
    if (!isless(wide(2),wide(3)) || seen!=7) return 16;
    if (!isgreater(side(3)+2,wide(4)) || seen!=9) return 17;
    if (sizeof(signbit(wide(8)))!=sizeof(int) || seen!=9) return 18;
    if (!__builtin_signbitf(f_inf) || !__builtin_signbitl(l_inf)) return 19;
    if (!(isfinite(f_inf)+isfinite(d_inf)+isfinite(l_inf)==0)) return 20;
    if (!isinf(INFINITY) || !isfinite(FLT_MAX) || !isnormal(DBL_MIN)) return 21;
    for (int i=0;i<32;i++) {
        if (!isunordered(l_nan,l_inf) || !isnan(l_nan) || !isinf(l_inf)) return 22;
    }
    volatile float narrow=3.0f;
    volatile double middle=4.0;
    if (narrow+wide(7)!=10 || middle+wide(9)!=13) return 23;
    if (!isless(wide(2),narrow) || !isgreaterequal(middle,wide(2))) return 24;
    return 42;
}
'''
MAIN = b'int check(void); int main(void){return check();}\n'
START = b'int check(void); int _start(char *p){return check();}\n'
LIBRARIES = br'''
#include <stdlib.h>
#include <math.h>
int main(void) {
    char *end;
    double x=strtod("-0x1.5p5",&end);
    if (*end || !isnormal(x) || !signbit(x)) return 1;
    if (!isnan(sqrt(-1.0)) || !isinf(strtod("-inf",&end))) return 2;
    return (int)fabs(x);
}
'''
EMBED = br'''
#include <libtcc.h>
int main(void) {
    TCCState *s=tcc_new();
    if (!s || tcc_set_output_type(s,TCC_OUTPUT_MEMORY) ||
        tcc_compile_string(s,"int f(double x){return __builtin_isless(x,1) && "
            "__builtin_signbit(x) && __builtin_isfinite(x) ? 42 : 1; }") ||
        tcc_relocate(s,TCC_RELOCATE_AUTO)) return 1;
    int (*f)(double)=tcc_get_symbol(s,"f");
    int n=f?f(-0.0):2;
    tcc_delete(s);
    return n;
}
'''


def upstream(inputs, cases):
    # The full SDK is optional in a sparse CI checkout. Run the GNU
    # branch of its original C99 macro definitions when available.
    sdk = suite['REFERENCE'].resolve().parent.parent.parent/'contrib/sdk/sources'
    header = sdk/'newlib/libc/include/math.h'
    if header.is_file():
        data = header.read_text()
        block = data[data.index('#define FP_NAN'):data.index('#ifndef FP_ILOGB0')]
        for marker, end in (('  #define fpclassify(__x) (__builtin_', '\n#else'),
                            ('    #define signbit(__x)', '\n  #else'),
                            ('#define isgreater(__x,__y)', '\n#else')):
            start = data.index(marker)
            block += data[start:data.index(end, start)]+'\n'
        inputs['newlib.c'] = block.encode()+br'''
int main(void) {
    volatile float f=-0.0f;
    volatile double d=__builtin_huge_val();
    volatile long double l=__builtin_nanl("");
    return fpclassify(f)==FP_ZERO && signbit(f) && isinf(d) && !isfinite(d) &&
           isnan(l) && !isnormal(l) && isless(f,d) && isunordered(l,d) ? 42 : 1;
}
'''
        cases.append(('-run newlib.c', 42))


def check(work, binary, host):
    sdk = suite['SDK']
    files = suite['fixture_manifest'](suite['builder'], ROOT/'user/desktop-manifest.json')
    extra = {p: f for p, f in files.items() if p.startswith(sdk+'SOURCE')
             or p in (sdk+'BOOT.TXT', sdk+'LIB/LIBTCC.A', sdk+'LIB/LIBC.A')}
    reference = subprocess.check_output([
        os.environ.get('CLANG', 'clang'), '-target', 'x86_64-unknown-linux-gnu',
        '-std=gnu11', '-ffreestanding', '-O0', '-fPIC', '-Wno-unevaluated-expression',
        '-I', ROOT/'user/ktcc/include', '-x', 'c', '-c', '-', '-o', '-'], input=SOURCE)
    inputs = {'ops.c': SOURCE, 'main.c': MAIN, 'ref.o': reference, 'embed.c': EMBED,
              'start.c': START, 'libs.c': LIBRARIES}
    invalid = [
        '__builtin_isnan(&x)', '__builtin_isnormal(1)', '__builtin_signbit(x)',
        '__builtin_isunordered(1,2)', '__builtin_isless(1.0,&x)', '__builtin_isinf(1.0,2)',
        '__builtin_fpclassify(x,2,3,4,5,1.0)', '__builtin_fpclassify(1,2,3,4,5,1)',
        '__builtin_fpclassify((x++,1),2,3,4,5,1.0)', '__builtin_inf(0)', '__builtin_nanf(0)',
    ]
    for i, expr in enumerate(invalid):
        inputs[f'bad{i}.c'] = ('void f(int x){'+expr+';}').encode()
    cases = [
        ('ref.o -run main.c', 42), ('ops.c -run main.c', 42),
        ('-c ops.c -o /ops.o', 0), ('ops.o -run main.c', 42),
        ('-r ops.o start.c -o /fp.o', 0), ('-nostdlib fp.o -o /bare.bin', 0),
        ('!/bare.bin', 42), ('-Wl,--whole-archive -ltcc -run embed.c', 42),
        ('@'+sdk+'BOOT.TXT -o /self.bin', 0), ('!/self.bin -c ops.c -o /self.o', 0),
        ('self.o -run main.c', 42), ('-run libs.c', 42), ('-lm -lc -run libs.c', 42),
        *[(f'-c bad{i}.c -o /ops.o', 1) for i in range(len(invalid))],
        ('ops.o -run main.c', 42),
    ]
    upstream(inputs, cases)
    for name, data in inputs.items():
        (work/name).write_bytes(data)
        extra['/'+name] = work/name
    if host:
        subprocess.run([host, '-I'+str(ROOT/'user/ktcc/include')+' -c ops.c -o host.o'],
                       cwd=work, check=True)
        extra['/host.o'] = work/'host.o'
        cases.append(('host.o -run main.c', 42))
    results = suite['run_batch'](work, binary, extra, [cmd for cmd, _ in cases], memory=256)
    for (cmd, expected), (rc, log) in zip(cases, results):
        assert rc == expected, (cmd, rc, log[:500])
        if expected == 1:
            assert b'error:' in log, (cmd, log[:500])
    disk = suite['fat']['Fat32']((work/'disk.img').read_bytes(), long_names=True)
    assert disk.read('/ops.o') == disk.read('/self.o')
    if host:
        assert disk.read('/ops.o') == (work/'host.o').read_bytes()
    print('PASS', len(cases), 'IEEE classification and comparison cases with Clang, libtcc and self-hosting')
    print('PASS', len(invalid), 'invalid calls rejected without replacing the output object')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir', type=Path, default=ROOT/'build/fasm2')
    parser.add_argument('--host', type=Path)
    args = parser.parse_args()
    with tempfile.TemporaryDirectory(prefix='k64-fp.', dir='/tmp') as temp:
        check(Path(temp), args.bin_dir.resolve(), args.host and args.host.resolve())
