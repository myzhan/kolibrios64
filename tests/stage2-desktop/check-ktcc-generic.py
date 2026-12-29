#!/usr/bin/env python3
"""Exercise LP64 C type selection and compile-time layout checks in the guest."""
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
typedef unsigned long size_type;
struct record {
    char kind;
    _Static_assert(sizeof(long)==8, "LP64");
    long payload;
};
union box {
    _Static_assert(_Alignof(long long)==8, "long long");
    int n;
    double d;
};
_Static_assert(_Alignof(struct record)==8 && sizeof(struct record)==16, "record " "layout");
_Static_assert(_Alignof(union box)==8 && _Alignof(int[7])==4, "array alignment");
_Static_assert(!__builtin_types_compatible_p(long,long long), "different rank");
_Static_assert(!__builtin_types_compatible_p(long *,long long *), "pointer rank");
_Static_assert(1ULL<<60, "full-width condition");
#define KIND(v) _Generic((v), default: 99, char: 1, signed char: 2, unsigned char: 3, \
    short: 4, int: 5, unsigned: 6, long: 7, size_type: 8, long long: 9, \
    unsigned long long: 10, float: 11, double: 12, long double: 13, \
    int *: 14, const int *: 15, char *: 16, long *: 17, long long *: 18, \
    struct record: 19, int (*)(int): 20)
_Static_assert(KIND(1L)==7 && KIND(1LL)==9 && KIND(7UL)==8 && KIND(7ULL)==10, "suffixes");
_Static_assert(KIND(sizeof(void *))==8 && KIND(_Alignof(int))==8, "size type");
_Static_assert(KIND(2147483648)==7 && KIND(0xffffffff)==6, "literal rank");
static int seen;
static int mark(int x) { ++seen; return x; }
static int never(int x) { seen+=100; return x; }
static int dispatch(int x) {
    return _Generic(x, long: never, default: never, int: mark)(x);
}
static inline int suffix(void) { return KIND(0x100000001L) + KIND(1LL); }
static int initial = _Generic(1, default: 1, int: _Generic(2L, long: 42, default: 0));
int check(void) {
    const int ci=1;
    int i=0, j=0, values[2]={0};
    long l=1;
    long long ll=1;
    struct record r={0,123};
    _Static_assert(KIND(ci)==5 && KIND(&ci)==15, "qualified scalar and pointer");
    _Static_assert(KIND(values)==14 && KIND("text")==16, "decay");
    _Static_assert(KIND(mark)==20, "function designator");
    if (initial!=42 || suffix()!=16 || KIND(r)!=19 || KIND(r.payload)!=7) return 1;
    if (KIND((char)1)!=1 || KIND((signed char)1)!=2 || KIND((unsigned char)1)!=3) return 2;
    if (KIND(1.0f)!=11 || KIND(1.0)!=12 || KIND(1.0L)!=13 || KIND((short)0)!=4) return 3;
    if (KIND(&l)!=17 || KIND(&ll)!=18 || KIND((void*)0)!=99) return 4;
    if (KIND(l+1)!=7 || KIND(l+ll)!=9 || KIND(l<<1)!=7 || KIND(1UL>>1)!=8 ||
        KIND(&values[1]-values)!=7 || KIND(i ? l : 2L)!=7) return 5;
    _Generic(i++, default: j, int: i)=7;
    if (i!=7 || j || KIND(mark(11))!=5 || seen) return 6;
    if (_Generic(1.0, int: ++j, default: dispatch(i))!=7 || seen!=1 || j) return 7;
    if (_Generic(i, int: (i++, (struct record){1,43}).payload, default: never(0))!=43 ||
        i!=8 || seen!=1) return 8;
    if (_Generic(ll, long: never(2), long long: mark(42))!=42 || seen!=2) return 9;
    return 42;
}
'''
MAIN = b'int check(void);int main(void){return check();}\n'
EMBED = br'''
#include <libtcc.h>
int main(void) {
    TCCState *s=tcc_new();
    if(!s || tcc_set_output_type(s,TCC_OUTPUT_MEMORY) ||
        tcc_compile_string(s,"_Static_assert(_Alignof(void*)==8,\"ABI\");"
            "int value(void){return _Generic(1L,long:42,long long:17);}") ||
        tcc_relocate(s,TCC_RELOCATE_AUTO)) return 1;
    int (*f)(void)=tcc_get_symbol(s,"value");
    int result=f?f():2;
    tcc_delete(s);
    return result;
}
'''


def check(work, binary, host):
    sdk = suite['SDK']
    files = suite['fixture_manifest'](suite['builder'], ROOT/'user/desktop-manifest.json')
    extra = {p: f for p, f in files.items() if p.startswith(sdk+'SOURCE')
             or p in (sdk+'BOOT.TXT', sdk+'LIB/LIBTCC.A')}
    reference = subprocess.check_output([
        os.environ.get('CLANG', 'clang'), '-target', 'x86_64-unknown-linux-gnu',
        '-std=c11', '-O0', '-ffreestanding', '-fPIC', '-x', 'c', '-c', '-', '-o', '-'],
        input=SOURCE)
    inputs = {'types.c': SOURCE, 'main.c': MAIN, 'ref.o': reference, 'embed.c': EMBED}
    invalid = [
        '_Static_assert(0,"broken " "layout");',
        'struct A{_Static_assert(0,"broken layout");int x;};',
        'int f(void){_Static_assert(0,"broken layout");return 0;}',
        'int n; _Static_assert(n,"not constant");',
        '_Static_assert(1,45);',
        'int f(void){return _Generic(0,int:1,signed int:2);}',
        'int f(void){return _Generic(0,long:1,default:2,default:3);}',
        'int f(void){return _Generic(0L,long long:1);}',
        'int f(void){return _Generic(0, int:3, default:unknown_identifier);}',
        'int f(void){return _Generic(0, void:3, default:1);}',
        'int f(void){return _Generic(0, struct missing:3, default:1);}',
        'int f(void){return _Generic(0, int:1 +, default:2);}',
        'int f(void){return _Alignof(void);}',
        'int f(void){return _Alignof(struct missing);}',
    ]
    inputs.update((f'bad{i}.c', data.encode()) for i, data in enumerate(invalid))
    for name, data in inputs.items():
        (work/name).write_bytes(data)
        extra['/'+name] = work/name
    cases = [
        ('ref.o -run main.c', 42), ('types.c -run main.c', 42),
        ('-c types.c -o /types.o', 0), ('types.o -run main.c', 42),
        ('-Wl,--whole-archive -ltcc -run embed.c', 42),
        ('@'+sdk+'BOOT.TXT -o /self.bin', 0), ('!/self.bin -c types.c -o /self.o', 0),
        ('self.o -run main.c', 42),
        *[(f'-c bad{i}.c -o /types.o', 1) for i in range(len(invalid))],
        ('types.o -run main.c', 42),
    ]
    if host:
        subprocess.run([host, '-c types.c -o host.o'], cwd=work, check=True)
        extra['/host.o'] = work/'host.o'
        cases.append(('host.o -run main.c', 42))
    results = suite['run_batch'](work, binary, extra, [cmd for cmd, _ in cases], memory=256)
    for (cmd, expected), (rc, log) in zip(cases, results):
        assert rc == expected, (cmd, rc, log[:500])
        if expected == 1:
            assert b'error:' in log, (cmd, log[:500])
    for rc, log in results[8:11]:
        assert b'broken layout' in log, log
    disk = suite['fat']['Fat32']((work/'disk.img').read_bytes(), long_names=True)
    assert disk.read('/types.o') == disk.read('/self.o')
    if host:
        assert disk.read('/types.o') == (work/'host.o').read_bytes()
    print('PASS LP64 _Generic, _Alignof and _Static_assert with Clang, libtcc and self-hosting')
    print('PASS', len(invalid), 'invalid C programs rejected without replacing the output object')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir', type=Path, default=ROOT/'build/fasm2')
    parser.add_argument('--host', type=Path)
    args = parser.parse_args()
    with tempfile.TemporaryDirectory(prefix='k64-generic.', dir='/tmp') as temp:
        check(Path(temp), args.bin_dir.resolve(), args.host and args.host.resolve())
