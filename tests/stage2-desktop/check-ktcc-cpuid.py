#!/usr/bin/env python3
"""Compile Intel SNA's original SIMD detector with the installed KTCC SDK."""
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

# Have an independent assembler sample both the ordinary and extended leaves.
REF = br'''
void sample(unsigned n, unsigned i, unsigned out[4]) {
    __asm__ volatile("cpuid" : "=a"(out[0]),"=b"(out[1]),"=c"(out[2]),"=d"(out[3])
                     : "a"(n),"c"(i));
}
'''

CLIENT = br'''
#include <cpuid.h>
#include <cpuid.h>
void sample(unsigned, unsigned, unsigned *);
static int check(unsigned leaf, unsigned i) {
    unsigned ref[4], got[4], x=0, a=0, b=0, c=0, d=0;
    unsigned max=__get_cpuid_max(leaf & 0x80000000U, &x);
    sample(leaf & 0x80000000U, 0, ref);
    if (x!=ref[1] || max!=ref[0]) return 1;
    int present=__get_cpuid_count(leaf, i, &a, &b, &c, &d);
    if (leaf>max) return present || a || b || c || d;
    if (!present) return 2;
    sample(leaf, i, ref);
    if (a!=ref[0] || b!=ref[1] || c!=ref[2] || d!=ref[3]) return 3;
    __cpuidex((int *)got,leaf,i);
    for (int k=0;k<4;k++) if(got[k]!=ref[k]) return 4;
    if (!i) {
        if(!__get_cpuid(leaf, got, got+1, got+2, got+3)) return 5;
        for (int k=0;k<4;k++) if(got[k]!=ref[k]) return 6;
    }
    unsigned n=leaf, j=i;
    __cpuid_count(n++, j++, a,b,c,d);
    return n!=leaf+1 || j!=i+1 || a!=ref[0] || b!=ref[1] || c!=ref[2] || d!=ref[3];
}
int main(void) {
    if (check(0,0) || check(4,1) || check(7,0) || check(7,1)) return 11;
    if (check(0x80000000U,0) || check(0x80000001U,0)) return 12;
    if (check(0x7fffffffU,1) || check(0xffffffffU,0)) return 13;
    __asm__ volatile ("lfence; mfence; sfence; pause" ::: "memory");
    return 42;
}
'''

DISPATCH = br'''
int main(void) {
    unsigned f = sna_cpu_detect();
    unsigned g = 0;
#define TEST(flag,str) if (__builtin_cpu_supports(str)) g |= flag
    TEST(MMX,"mmx"); TEST(SSE,"sse"); TEST(SSE2,"sse2"); TEST(SSE3,"sse3");
    TEST(SSSE3,"ssse3"); TEST(SSE4_1,"sse4.1"); TEST(SSE4_2,"sse4.2");
    TEST(AVX,"avx"); TEST(AVX2,"avx2");
    if (f!=g) return 11;
    return 40+!!(f&AVX)+!!(f&AVX2);
}
'''


def original(required):
    base = suite['REFERENCE'].resolve().parents[2]/'contrib/sdk/sources/Intel-2D/sna'
    if not required and not (base/'sna_cpu.c').exists():
        return None
    source = (base/'sna_cpu.c').read_text(encoding='latin1')
    constants = re.findall(r'^#define (?:MMX|SSE\w*|SSSE3|AVX2?) 0x\w+$',
                           (base/'sna.h').read_text(encoding='latin1'), re.M)
    assert len(constants) == 9
    cpuid = (base/'sna_cpuid.h').read_text(encoding='latin1').replace('#include "compiler.h"', '#define HAS_GCC(a,b) 1')
    body = source[source.index('#define xgetbv'):source.index('char *sna_cpu_features_to_string')]
    return ('#define NULL 0\n'+'\n'.join(constants)+'\n'+cpuid+'\n'+body).encode()+DISPATCH


def check(work, bin_dir, require_upstream):
    sna = original(require_upstream)
    clang = [os.environ.get('CLANG', 'clang'), '-target', 'x86_64-unknown-linux-gnu',
             '-O1', '-ffreestanding', '-fPIC', '-x', 'c', '-c', '-', '-o', '-']
    inputs = {'ref.o': subprocess.check_output(clang, input=REF), 'check.c': CLIENT,
              'bad.c': b'void bad(void) {__asm__("xgetbv %eax");}',
              'clock.c': b'void ticks(void) {__asm__("rdtscp");}'}
    if sna:
        inputs['sna.c'] = sna
    for name, body in inputs.items():
        (work/name).write_bytes(body)
    for cpu, value in [('qemu64,+popcnt,level=5', 40), ('max,-avx2', 41), ('max', 42)]:
        first = value == 40
        part = work/str(value)
        part.mkdir()
        if first:
            extra = {'/'+name:work/name for name in inputs}
            cases = [('-Werror ref.o check.c -o /check.bin',0), ('-c clock.c -o /clock.o',0),
                     ('-c bad.c -o /bad.o',1)]
            if sna:
                cases.append(('-Werror sna.c -o /sna.bin',0))
        else:
            cases = []
        cases.append(('!/check.bin',42))
        if sna:
            cases.append(('!/sna.bin',value))
        results = suite['run_batch'](part, bin_dir, extra, [cmd for cmd, _ in cases], cpu=cpu, memory=256)
        for (cmd, expected), (rc, log) in zip(cases, results, strict=True):
            assert rc == expected, (cpu, cmd, rc, log[:500])
            if expected == 1:
                assert b'unexpected assembly operands' in log
        if first:
            disk = suite['fat']['Fat32']((part/'disk.img').read_bytes(), long_names=True)
            assert b'\x0f\x01\xf9' in disk.read('/clock.o')
            assert bytes.fromhex('0faee80faef00faef8f390') in disk.read('/check.bin')
            extra = {}
            for name in (['check.bin', 'sna.bin'] if sna else ['check.bin']):
                (work/name).write_bytes(disk.read('/'+name))
                extra['/'+name] = work/name
        print('PASS', cpu, 'CPUID ranges, subleaves, signatures, macro evaluation and fences')
        if sna:
            print('PASS original Intel SNA feature selection', ('SSE2','AVX','AVX2')[value-40])


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir', type=Path, default=ROOT/'build/fasm2')
    parser.add_argument('--require-upstream', action='store_true')
    args = parser.parse_args()
    with tempfile.TemporaryDirectory(prefix='k64-cpuid.', dir='/tmp') as tmp:
        check(Path(tmp), args.bin_dir.resolve(), args.require_upstream)
