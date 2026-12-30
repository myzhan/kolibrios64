#!/usr/bin/env python3
"""Verify GNU variadic builtins across KTCC, Clang, libtcc and guest self-hosting."""
import argparse
import os
from pathlib import Path
import runpy
import subprocess
import tempfile

HERE = Path(__file__).resolve().parent
suite = runpy.run_path(str(HERE/'check-ktcc-upstream.py'))
ROOT = suite['ROOT']

COMMON = br'''
typedef __builtin_va_list args;
struct wide { long x,y,z; };
struct pair { double x,y; };
_Static_assert(sizeof(args)==24 && _Alignof(args)==8, "SysV list");
int take(args ap);
int consume(int tag, ...);
long spill(int a,int b,int c,int d,int e,int f,int g,int h,...);
int sse(double a,double b,double c,double d,double e,double f,double g,double h,double i,...);
struct wide hidden(int key,...);
'''

CONSUMER = COMMON + br'''
int consume(int tag, ...) {
    args ap, copy;
    __builtin_va_start(ap,tag);
    __builtin_va_copy(copy,ap);
    if (take(copy)!=42) return 1;
    __builtin_va_end(copy);
    if (take(ap)!=42) return 2;
    __builtin_va_end(ap);
    return tag;
}
long spill(int a,int b,int c,int d,int e,int f,int g,int h,...) {
    args ap;
    __builtin_va_start(ap,h);
    long x = __builtin_va_arg(ap,long);
    long double y = __builtin_va_arg(ap,long double);
    int z = __builtin_va_arg(ap,int);
    __builtin_va_end(ap);
    return h==8 && x==0x100000011L && y==12.5L && z==13;
}
int sse(double a,double b,double c,double d,double e,double f,double g,double h,double i,...) {
    args ap;
    __builtin_va_start(ap,i);
    double j = __builtin_va_arg(ap,double);
    int k = __builtin_va_arg(ap,int);
    __builtin_va_end(ap);
    return i==9 && j==10.5 && k==11;
}
struct wide hidden(int key,...) {
    args ap;
    struct wide w;
    __builtin_va_start(ap,key);
    w.x = __builtin_va_arg(ap,long);
    w.y = __builtin_va_arg(ap,long);
    w.z = __builtin_va_arg(ap,long);
    __builtin_va_end(ap);
    return w;
}
'''
CALLER = COMMON + br'''
int take(args ap){
    if (__builtin_va_arg(ap,int)!=-7) return 11;
    if (__builtin_va_arg(ap,double)!=1.5) return 12;
    const char *p=__builtin_va_arg(ap,const char *);
    if (p[0]!='K' || p[1]!='6') return 13;
    for (int n=0; n<12; ++n) {
        if (__builtin_va_arg(ap,long)!=0x100000000L+n) return 14;
        if (__builtin_va_arg(ap,double)!=2.5+n) return 15;
    }
    return 42;
}
int main(void) {
    struct wide w=hidden(100,91L,92L,93L);
    if (w.x!=91 || w.y!=92 || w.z!=93) return 20;
    if (!spill(1,2,3,4,5,6,7,8,0x100000011L,12.5L,13)) return 21;
    if (!sse(1,2,3,4,5,6,7,8,9,10.5,11)) return 22;
    return consume(42,(short)-7,1.5f,"K64",
''' + b', '.join(f'{0x100000000+i}L, {i+2}.5'.encode() for i in range(12)) + b');}\n'

HEADER = br'''
#include <stdio.h>
#include <string.h>
#if !__has_builtin(__builtin_va_start) || !__has_builtin(__builtin_va_copy) || \
    !__has_builtin(__builtin_va_arg) || !__has_builtin(__builtin_va_end)
#error missing va builtin
#endif
_Static_assert(__builtin_types_compatible_p(__builtin_va_list,va_list), "same type");
static int fmt(char *out,const char *format,...) {
    va_list ap;
    __builtin_va_list saved;
    va_start(ap,format);
    __builtin_va_copy(saved,ap);
    if (__builtin_va_arg(ap,int)!=7) return -1;
    int rc=vsnprintf(out,32,format,saved);
    __builtin_va_end(ap);
    va_end(saved);
    return rc;
}
static int next(int n,...) {
    __builtin_va_list lists[3];
    int i=0;
    __builtin_va_start(lists[i++],n);
    if(i!=1) return 3;
    va_copy(lists[1],lists[0]);
    if (__builtin_choose_expr(1,n,__builtin_va_arg(lists[0],int))!=4) return 4;
    if (sizeof(__builtin_va_arg(lists[0],int))!=4 || va_arg(lists[0],int)!=20) return 5;
    if (__builtin_va_arg(lists[i++],int)!=20 || i!=2) return 6;
    __builtin_va_copy(lists[2],lists[1]);
    __builtin_va_end(lists[i++]);
    if(i!=3 || __builtin_va_arg(lists[0],int)!=22) return 7;
    i=va_arg(lists[1],int);
    va_end(lists[1]);
    va_end(lists[0]);
    return i+20;
}
int main(void) {
    char buf[32];
    if (fmt(buf,"%d:%s",7,"list")!=6 || strcmp(buf,"7:list")) return 2;
    return next(4,20,22);
}
'''
PAIRS = br'''
struct pair { double x,y; };
static int read_pair(int n,...) {
    __builtin_va_list ap;
    __builtin_va_start(ap,n);
    for(int i=0;i<5;i++){
        struct pair p=__builtin_va_arg(ap,struct pair);
        if (p.x!=2*i || p.y!=2*i+1) return i+1;
    }
    __builtin_va_end(ap);
    return 42;
}
int main(void) {
    struct pair a={0,1},b={2,3},c={4,5},d={6,7},e={8,9};
    return read_pair(5,a,b,c,d,e);
}
'''
EMBED = br'''
#include <libtcc.h>
int main(void){
    TCCState *s=tcc_new();
    if(!s || tcc_set_output_type(s,TCC_OUTPUT_MEMORY) ||
       tcc_compile_string(s,"long read(int n,...){__builtin_va_list a,b;"
          "__builtin_va_start(a,n);__builtin_va_copy(b,a);"
          "long r=__builtin_va_arg(b,long)+__builtin_va_arg(a,long);"
          "__builtin_va_end(b);__builtin_va_end(a);return r;}") ||
       tcc_relocate(s,TCC_RELOCATE_AUTO)) return 1;
    long (*f)(int,...)=tcc_get_symbol(s,"read");
    int n=f?f(1,21L):2;
    tcc_delete(s);
    return n;
}
'''
DJ = br'''
#define __GNUC__ 5
#include "djtypes.h"
__DJ_va_list
static int sum(int n,...) {
    va_list ap;
    __builtin_va_start(ap,n);
    int x=__builtin_va_arg(ap,int);
    int y=__builtin_va_arg(ap,int);
    __builtin_va_end(ap);
    return x+y;
}
int main(void){return sum(2,19,23);}
'''


def check(work, binary, host):
    sdk = suite['SDK']
    files = suite['fixture_manifest'](suite['builder'], ROOT/'user/desktop-manifest.json')
    extra = {p: f for p, f in files.items() if p.startswith(sdk+'SOURCE')
             or p in (sdk+'BOOT.TXT', sdk+'LIB/LIBTCC.A', sdk+'LIB/LIBC.A')}
    clang = [os.environ.get('CLANG','clang'), '-target','x86_64-unknown-linux-gnu',
             '-O0','-std=gnu11','-ffreestanding','-fPIC','-x','c','-c','-','-o','-']
    inputs = {'call.c':CALLER, 'impl.c':CONSUMER, 'fmt.c':HEADER, 'embed.c':EMBED,
              'pairs.c':PAIRS, 'ccall.o':subprocess.check_output(clang,input=CALLER),
              'cimpl.o':subprocess.check_output(clang,input=CONSUMER)}
    cases = [
        ('-Werror -c impl.c -o /impl.o',0), ('-Werror -c call.c -o /call.o',0),
        ('impl.o -run call.c',42), ('ccall.o -run impl.c',42), ('cimpl.o -run call.c',42),
        ('-Werror -run fmt.c',42), ('-Werror -run pairs.c',42),
        ('-o /pr.bin pairs.c -static -lc',0), ('!/pr.bin',42),
        ('-Wl,--whole-archive -ltcc -run embed.c',42), ('@'+sdk+'BOOT.TXT -o /self.bin',0),
        ('!/self.bin -c impl.c -o /self.o',0), ('self.o -run call.c',42),
        ('!/self.bin -run fmt.c',42), ('!/self.bin -run pairs.c',42),
    ]
    original = suite['REFERENCE'].resolve().parent/'libraries/menuetlibc/include/sys/djtypes.h'
    if original.is_file():
        extra['/djtypes.h'] = original
        inputs['dj.c'] = DJ
        cases += [('-Werror -run dj.c',42), ('!/self.bin -run dj.c',42)]
    invalid = [
        'int f(int i){__builtin_va_list ap;__builtin_va_start(ap,i);return 0;}',
        *['int f(int i,...){__builtin_va_list ap;'+stmt+';return 0;}' for stmt in
          ('__builtin_va_start(ap)', '__builtin_va_start(i,i)', '__builtin_va_arg(0,int)',
           '__builtin_va_arg(ap,void)', '__builtin_va_arg(ap,float)', '__builtin_va_arg(ap,char)',
           '__builtin_va_arg(ap,struct incomplete)', '__builtin_va_arg(ap,int[2])',
           '__builtin_va_copy(ap,i)', '__builtin_va_end(&ap)', '__builtin_va_end(ap,i)',
           '__builtin_va_arg(ap,int)=3')],
    ]
    for i, src in enumerate(invalid):
        inputs[f'bad{i}.c'] = src.encode()
        cases.append((f'-c bad{i}.c -o /impl.o',1))
    cases.append(('impl.o -run call.c',42))
    for name, data in inputs.items():
        (work/name).write_bytes(data)
        extra['/'+name] = work/name
    if host:
        subprocess.run([host, '-c impl.c -o host.o'], cwd=work, check=True)
        extra['/host.o'] = work/'host.o'
        cases.append(('host.o -run call.c',42))
    results = suite['run_batch'](work,binary,extra,[cmd for cmd,_ in cases],memory=256)
    for (cmd, expected), (rc, out) in zip(cases, results, strict=True):
        assert rc == expected, (cmd,rc,out[:500])
        if expected == 1:
            assert b'error:' in out, (cmd,out[:500])
    read = suite['fat']['Fat32']((work/'disk.img').read_bytes(),long_names=True).read
    obj = read('/impl.o')
    assert obj == read('/self.o') and b'__builtin_' not in obj
    if host:
        assert obj == (work/'host.o').read_bytes()
    print('PASS', len(cases), 'GNU varargs cases, Clang ABI in both directions, libtcc and self-host')
    if original.is_file():
        print('PASS upstream MenuetLibC __DJ_va_list with KTCC and guest bootstrap')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir', type=Path, default=ROOT/'build/fasm2')
    parser.add_argument('--host', type=Path)
    args = parser.parse_args()
    with tempfile.TemporaryDirectory(prefix='k64-vargs.',dir='/tmp') as temp:
        check(Path(temp),args.bin_dir.resolve(),args.host and args.host.resolve())
