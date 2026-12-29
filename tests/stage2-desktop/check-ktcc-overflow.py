#!/usr/bin/env python3
"""Check GNU checked integer arithmetic against Clang in the 64-bit guest."""
import argparse
import os
from pathlib import Path
import runpy
import subprocess
import tempfile

HERE = Path(__file__).resolve().parent
suite = runpy.run_path(str(HERE/'check-ktcc-upstream.py'))
ROOT = suite['ROOT']


def matrix():
    # Compile identical C with both compilers. Each result occupies two
    # slots so a correct flag alone cannot hide an incorrect stored value.
    cases = []
    for op in ('add', 'sub', 'mul'):
        for sign, keyword in (('s', 'signed'), ('u', 'unsigned')):
            for suffix, kind in (('', 'int'), ('l', 'long'), ('ll', 'long long')):
                cases.append((sign+op+suffix, 'x', 'y', keyword+' '+kind))
        for a, b in (('x', 'y'), ('(long)x', 'y'), ('x', '(long)y'), ('(long)x', '(long)y')):
            for kind in ('signed char', 'unsigned char', 'short', 'unsigned short',
                         'int', 'unsigned', 'long', 'unsigned long'):
                cases.append((op, a, b, kind))
        cases.extend([(op, '(signed char)x', '(unsigned int)y', 'short'),
                      (op, '(unsigned short)x', '(int)y', 'long long'),
                      (op, '(int)x', '(int)y', 'int'),
                      (op, '(unsigned)x', '(unsigned)y', 'unsigned'),
                      ('s'+op+'l', '(unsigned)(x+y)', '(signed char)y', 'long'),
                      ('u'+op+'ll', '(signed short)x', '(unsigned)(x-y)', 'unsigned long long')])
    source = ['typedef unsigned long long U;', 'void calc(U x,U y,U *r) {']
    for i, (op, a, b, kind) in enumerate(cases):
        source.append(f'{{ {kind} result; r[{2*i}]=__builtin_{op}_overflow({a},{b},&result);'
                      f' r[{2*i+1}]=result; }}')
    source.append('}')
    return ('\n'.join(source)+'\n').encode(), cases


COMPARE = b'''
typedef unsigned long long U;
void calc(U a,U b,U *r);
void reference(U a,U b,U *r);
static U values[]={0,1,2,3,7,15,127,128,255,256,32767,32768,65535,65536,
    0x7fffffff,0x80000000,0xffffffff,1ULL<<32,(1ULL<<32)+1,1ULL<<48,
    0x7fffffffffffffffULL,1ULL<<63,0x8000000000000001ULL,-32769,-129,-2,-1};
int main(void) {
    U result[COUNT],expected[COUNT];
    for(int i=0;i<sizeof(values)/sizeof(U);++i) {
        for(int j=0;j<sizeof(values)/sizeof(U);++j) {
            calc(values[i],values[j],result);
            reference(values[i],values[j],expected);
            for(int n=0;n<COUNT;++n)
                if (result[n]!=expected[n]) {
                    int printf(const char *,...);
                    printf("%d %d %d %llx %llx",i,j,n,result[n],expected[n]);
                    return 3;
                }
        }
    }
    return 42;
}
'''
DIRECT = b'''
static int a,b,c;
static unsigned short out[]={123,456,789};
static unsigned short *dest(void) { ++c; return out+1; }
static long left(void) { ++a; return -2; }
static unsigned long right(void) { ++b; return 32769; }
int main(void) {
    int v=9, *p=&v;
    if(sizeof(__builtin_mul_overflow(left(),right(),dest()))!=sizeof(_Bool) ||
       __builtin_constant_p(__builtin_add_overflow(1,2,p)) || a || b || c || v!=9) return 2;
    if(!__builtin_mul_overflow(left(),right(),dest()) ||
       a!=1 || b!=1 || c!=1 || out[0]!=123 || out[1]!=65534 || out[2]!=789) return 3;
    if(__builtin_add_overflow(v,v,p) || v!=18) return 4;
    if(__builtin_sub_overflow(90000,30000,out) || out[0]!=60000) return 5;
    volatile unsigned char small=255;
    if(!__builtin_add_overflow(small,1,&small) || small) return 6;
    struct { signed int x:5; unsigned int y:4; } bits;
    bits.x=-15; bits.y=13;
    if (__builtin_add_overflow(bits.x,bits.y,p) || v!=-2) return 7;
    if (__builtin_add_overflow(__builtin_sub_overflow(0,1,&small),3,p) ||
        v!=4 || small!=255) return 8;
    long x=0;
    if (1+__builtin_saddl_overflow(0x7fffffffffffffffL,1,&x)!=2 ||
        (unsigned long)x!=1UL<<63) return 9;
    int index=0;
    if (__builtin_mul_overflow(12,3,&out[index++]) || index!=1 || out[0]!=36) return 10;
    unsigned long bytes;
    if (!__builtin_mul_overflow(1UL<<63,2U,&bytes) || bytes) return 11;
    return 42;
}
'''
EMBED = b'''
#include <libtcc.h>
int main(void) {
    TCCState *s=tcc_new();
    if (!s || tcc_set_output_type(s,TCC_OUTPUT_MEMORY) ||
        tcc_compile_string(s,"int test(long a,unsigned long b) { short x;"
            "int flag=__builtin_mul_overflow(a,b,&x); return flag+x; }") ||
        tcc_relocate(s,TCC_RELOCATE_AUTO)) return 1;
    int (*f)(long,unsigned long)=tcc_get_symbol(s,"test");
    int rc=f?f(-1,65536-41):2;
    tcc_delete(s);
    return rc;
}
'''


def check(work, binary, host):
    calc, operations = matrix()
    sdk = suite['SDK']
    files = suite['fixture_manifest'](suite['builder'], ROOT/'user/desktop-manifest.json')
    extra = {p: f for p, f in files.items() if p.startswith(sdk+'SOURCE')
             or p in (sdk+'BOOT.TXT', sdk+'LIB/LIBTCC.A')}
    reference = subprocess.check_output([
        os.environ.get('CLANG', 'clang'), '-target', 'x86_64-unknown-linux-gnu',
        '-O1', '-ffreestanding', '-fPIC', '-Dcalc=reference', '-x', 'c', '-c', '-', '-o', '-'],
        input=calc)
    inputs = {'calc.c': calc, 'ref.o': reference, 'embed.c': EMBED, 'direct.c': DIRECT,
              'main.c': COMPARE.replace(b'COUNT', str(len(operations)*2).encode()),
              'raw.c': DIRECT.replace(b'main(void)', b'_start(char *p)')}
    invalid = [
        'int r; __builtin_add_overflow(1,2,r);',
        'const int r=0; __builtin_sub_overflow(1,2,&r);',
        '_Bool r; __builtin_mul_overflow(1,2,&r);',
        'enum E { A } r; __builtin_add_overflow(1,2,&r);',
        'unsigned r; __builtin_sadd_overflow(1,2,&r);',
        'unsigned r; __builtin_umulll_overflow(1,2,&r);',
        'int r; __builtin_sub_overflow(&r,2,&r);',
        'int r; __builtin_add_overflow(1,1.5,&r);',
        'int r; __builtin_add_overflow(1,2,&r,3);',
        'int r; __builtin_sub_overflow(1,2);',
    ]
    inputs.update((f'bad{i}.c', ('void f(void){'+stmt+'}').encode())
                  for i, stmt in enumerate(invalid))
    for name, data in inputs.items():
        (work/name).write_bytes(data)
        extra['/'+name] = work/name
    cases = [
        ('-run direct.c', 42), ('-nostdlib raw.c -o /raw.bin', 0), ('!/raw.bin', 42),
        ('-Wl,--whole-archive -ltcc -run embed.c', 42),
        ('-c calc.c -o /calc.o', 0), ('-r calc.o ref.o -o /both.o', 0),
        ('both.o -run main.c', 42), ('@'+sdk+'BOOT.TXT -o /self.bin', 0),
        ('!/self.bin -run direct.c', 42), ('!/self.bin -c calc.c -o /self.o', 0),
        *[(f'-c bad{i}.c -o /calc.o', 1) for i in range(len(invalid))],
        ('calc.o ref.o -run main.c', 42),
    ]
    if host:
        subprocess.run([host, '-c calc.c -o host.o'], cwd=work, check=True)
        extra['/host.o'] = work/'host.o'
        cases.append(('host.o ref.o -run main.c', 42))
    results = suite['run_batch'](work, binary, extra, [cmd for cmd, _ in cases], memory=256)
    for (cmd, expected), (rc, log) in zip(cases, results):
        if rc == 3 and cmd.endswith('-run main.c'):
            slot = int(log.split()[2])
            raise AssertionError((cmd, operations[slot//2], ('overflow', 'value')[slot%2], log))
        assert rc == expected, (cmd, rc, log[:500])
        if expected == 1:
            assert b'error:' in log, (cmd, log[:500])
    disk = suite['fat']['Fat32']((work/'disk.img').read_bytes(), long_names=True)
    assert disk.read('/calc.o') == disk.read('/self.o')
    if host:
        assert disk.read('/calc.o') == (work/'host.o').read_bytes()
    print('PASS 21 checked arithmetic builtins,', len(operations), 'type combinations x 729 Clang comparisons')
    print('PASS single evaluation, pointer aliasing, narrow stores, -nostdlib, -r, libtcc and self-hosting')
    print('PASS', len(invalid), 'invalid calls rejected without replacing the output object')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir', type=Path, default=ROOT/'build/fasm2')
    parser.add_argument('--host', type=Path)
    args = parser.parse_args()
    with tempfile.TemporaryDirectory(prefix='k64-overflow.', dir='/tmp') as temp:
        check(Path(temp), args.bin_dir.resolve(), args.host and args.host.resolve())
