#!/usr/bin/env python3
"""Check GNU dynamic stack allocation, VLA lifetime and caller-frame strings."""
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
static int seen;
static unsigned long size(void) { ++seen; return 8193; }
static int sum(int a,int b,int c,int d,int e,int f,char *p,char *q) {
    p[0]=a+b+c;
    q[3]=d+e+f;
    return p[0]+q[3];
}
static int lifetime(int n) {
    char *held[4];
    int i;
#ifdef __clang__
    /* Clang's stackrestore at VLA scope exit also drops dynamic
       allocations. Check persistence inside a VLA specifically on KTCC. */
    for (i=0;i<4;i++) held[i]=__builtin_alloca(n+2);
#endif
    {
        volatile char outer[n];
        outer[0]=62;
        outer[n-1]=19;
        i=0;
        while (i<4) {
            volatile char inner[n+1];
            inner[0]=i;
            inner[n]=i+1;
#ifndef __clang__
            held[i]=__builtin_alloca(n+2);
#endif
            held[i][0]=31+i;
            held[i][n+1]=15-i;
            if (inner[0]!=i || inner[n]!=i+1) return 1;
            i++;
        }
        if (outer[0]!=62 || outer[n-1]!=19) return 2;
    }
    {
        volatile char after[n*12];
        for (i=0;i<n*12;i++) after[i]=0;
    }
    for(i=0;i<4;i++) {
        if (held[i][0]!=31+i || held[i][n+1]!=15-i) return 3;
    }
    return 0;
}
int check(void) {
    if (sizeof(__builtin_alloca(size()))!=sizeof(void*) || seen) return 4;
    char *a=__builtin_alloca(size());
    if (!a || ((unsigned long)a&15) || seen!=1) return 5;
    a[0]=13;
    a[8192]=29;
    char *b=__builtin_alloca_with_align(11,1<<12);
    if (!b || ((unsigned long)b&511)) return 6;
    b[10]=12;
#ifndef __clang__
    unsigned long huge=~0UL;
    if (__builtin_alloca(0) || __builtin_alloca(huge) || __builtin_alloca(-1)) return 7;
    char *c=__builtin_alloca_with_align_and_max(35,512,64);
    if (!c || ((unsigned long)c&63)) return 8;
    c[34]=1;
    if (c[34]+b[10]!=13) return 9;
#endif
    if (sum(1,2,3,4,5,6,__builtin_alloca(3),__builtin_alloca(4))!=21) return 10;
    int t=lifetime(83);
    if(t) return t;
    if (b[10]!=12 || seen!=1) return 11;
    return a[0]+a[8192];
}
'''
MAIN = b'int check(void); int main(void){return check();}\n'
START = b'int check(void); int _start(char *p){return check();}\n'
EMBED = br'''
#include <libtcc.h>
int main(void) {
    TCCState *s=tcc_new();
    if (!s || tcc_set_output_type(s,TCC_OUTPUT_MEMORY) ||
        tcc_compile_string(s,"int f(int n){ char *p=__builtin_alloca_with_align(n,1024);"
            "p[n-1]=42; return ((unsigned long)p&127)?3:p[n-1]; }") ||
        tcc_relocate(s,TCC_RELOCATE_AUTO)) return 1;
    int (*f)(int)=tcc_get_symbol(s,"f");
    int n=f?f(4097):2;
    tcc_delete(s);
    return n;
}
'''
STRING = br'''
#include <string.h>
#ifdef REFERENCE
#include "newlib.h"
#endif
#include <alloca.h>
static int seen;
static const char *text(void) { ++seen; return "Kolibri"; }
int main(void) {
    int n=3;
    char *a=strdupa(text());
    char *b=strndupa(text(),n++);
    char *c=strndupa("",99);
    char *d=strndupa("unchanged",0);
    char *e=strndupa("tiny",100);
    char *f=alloca(160);
    memset(f,'X',160);
    if(seen!=2 || n!=4 || strcmp(a,"Kolibri") || strcmp(b,"Kol")) return 1;
    if(*c || *d || strcmp(e,"tiny")) return 2;
    b[0]='x';
    if(a[0]!='K' || f[159]!='X') return 3;
    return 42;
}
'''


def check(work, binary, host):
    sdk = suite['SDK']
    files = suite['fixture_manifest'](suite['builder'], ROOT/'user/desktop-manifest.json')
    extra = {p: f for p, f in files.items() if p.startswith(sdk+'SOURCE')
             or p in (sdk+'BOOT.TXT', sdk+'LIB/LIBTCC.A')}
    assert sdk+'INCLUDE/ALLOCA.H' in files, 'missing KTCC alloca.h'
    reference = subprocess.check_output([
        os.environ.get('CLANG', 'clang'), '-target', 'x86_64-unknown-linux-gnu',
        '-std=gnu99', '-ffreestanding', '-O0', '-fPIC', '-Wno-unevaluated-expression',
        '-x', 'c', '-c', '-', '-o', '-'], input=SOURCE)
    bound = (suite['UPSTREAM']/'boundtest.c').read_bytes()
    # Use the original successful stack-allocation function with each ABI.
    native = (b'#include <stdlib.h>\n#include <string.h>\n#ifdef BUILTIN\n#include <alloca.h>\n#endif\n'
              b'#define TAB_SIZE 100\n'+bound[bound.index(b'int test14(void)'):bound.index(b'int test15(void)')]+
              b'int main(void){return test14()==TAB_SIZE-1 ? 42 : 1;}\n')
    inputs = {'ops.c': SOURCE, 'main.c': MAIN, 'ref.o': reference, 'embed.c': EMBED,
              'start.c': START, 'bound.c': native, 'duplicate.c': STRING}
    invalid = [
        '__builtin_alloca()', '__builtin_alloca(1.0)', '__builtin_alloca(&x)',
        '__builtin_alloca(1,2)', '__builtin_alloca_with_align(4,0)',
        '__builtin_alloca_with_align(4,4)', '__builtin_alloca_with_align(4,72)',
        '__builtin_alloca_with_align(4,1ULL<<32)', '__builtin_alloca_with_align(4,x)',
        '__builtin_alloca_with_align(4,(x++,128))',
        '__builtin_alloca_with_align(4,(int)0x80000000)',
        '__builtin_alloca_with_align_and_max(4,64,-1)',
        '__builtin_alloca_with_align_and_max(4,64,x)',
    ]
    for i, expr in enumerate(invalid):
        inputs[f'bad{i}.c'] = ('void f(int x){'+expr+';}').encode()
    cases = [
        ('ref.o -run main.c', 42), ('ops.c -run main.c', 42),
        ('-c ops.c -o /ops.o', 0), ('ops.o -run main.c', 42),
        ('-r ops.o start.c -o /stack.o', 0), ('-nostdlib stack.o -o /bare.bin', 0),
        ('!/bare.bin', 42), ('-Wl,--whole-archive -ltcc -run embed.c', 42),
        ('@'+sdk+'BOOT.TXT -o /self.bin', 0), ('!/self.bin -c ops.c -o /self.o', 0),
        ('self.o -run main.c', 42), ('-run bound.c', 42), ('-DBUILTIN -run bound.c', 42),
        ('-D_GNU_SOURCE -run duplicate.c', 42),
        *[(f'-c bad{i}.c -o /ops.o', 1) for i in range(len(invalid))],
        ('ops.o -run main.c', 42),
    ]
    newlib = (suite['REFERENCE'].resolve().parent.parent.parent/
              'contrib/sdk/sources/newlib/libc/include/string.h')
    if newlib.is_file():
        data = newlib.read_bytes()
        start = data.index(b'#define strdupa(')
        inputs['newlib.h'] = data[start:data.index(b'#endif', start)]
        cases.append(('-DREFERENCE -run duplicate.c', 42))
    for name, data in inputs.items():
        (work/name).write_bytes(data)
        extra['/'+name] = work/name
    if host:
        subprocess.run([host, '-c ops.c -o host.o'], cwd=work, check=True)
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
    print('PASS', len(cases), 'stack cases including Clang, VLA lifetime, libtcc and self-hosting')
    print('PASS', len(invalid), 'invalid stack allocations rejected without replacing the output object')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir', type=Path, default=ROOT/'build/fasm2')
    parser.add_argument('--host', type=Path)
    args = parser.parse_args()
    with tempfile.TemporaryDirectory(prefix='k64-alloca.', dir='/tmp') as temp:
        check(Path(temp), args.bin_dir.resolve(), args.host and args.host.resolve())
