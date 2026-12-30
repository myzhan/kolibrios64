#!/usr/bin/env python3
"""Compile and exercise C11 alignment in the guest and across the Clang ABI."""
import argparse
import os
from pathlib import Path
import runpy
import struct
import subprocess
import tempfile

HERE = Path(__file__).resolve().parent
suite = runpy.run_path(str(HERE/'check-ktcc-upstream.py'))
ROOT = suite['ROOT']

COMMON = br'''
typedef struct { char h; _Alignas(64) int x; char y; } Block;
typedef union { char c; _Alignas(32) int n; } Cell;
_Static_assert(sizeof(Block)==128 && _Alignof(Block)==64,"record");
_Static_assert(sizeof(Cell)==32 && _Alignof(Cell)==32,"union");
#define OK(p,n) (!((unsigned long)(p) & ((n)-1)))
extern _Alignas(64) char bytes[9];
extern int counter;
Block swap(Block b);
int many(int a,int b,int c,int d,int e,int f,int g,Block x,Cell y,int h);
'''
IMPL = COMMON + br'''
char skew=1;
_Alignas(64) char bytes[]="abcdefgh";
_Alignas(4096) int counter;
Block swap(Block b) {
    if(!OK(&b,64)) b.y=9;
    b.x+=b.h;
    return b;
}
int many(int a,int b,int c,int d,int e,int f,int g,Block x,Cell y,int h) {
    return OK(&x,64) && OK(&y,32) && g==7 && h==8 && x.x==42 && y.n==5;
}
'''
CALL = COMMON + br'''
int main(void) {
    if(!OK(bytes,64) || !OK(&counter,4096) || bytes[7]!='h') return 1;
    Block b={3,39,6};
    if(!OK(&b,64) || !OK(&b.x,64)) return 2;
    b=swap(b);
    if(b.x!=42 || b.y!=6) return 3;
    Cell c={0};
    c.n=5;
    if(!many(1,2,3,4,5,6,7,b,c,8)) return 4;
    return 42;
}
'''
LOCAL = br'''
#include <stdalign.h>
#include <stdalign.h>
#include <stddef.h>
#if __alignas_is_defined != 1 || __alignof_is_defined != 1
#error expected C11 stdalign macros
#endif
typedef struct { char a; alignas(long) char b,c; } Tag;
typedef struct { char a; alignas(32) int n; char c; } __attribute__((packed)) Pack;
_Static_assert(alignof(Tag)==8 && sizeof(Tag)==24 && offsetof(Tag,c)==16,"member");
_Static_assert(alignof(Pack)==32 && offsetof(Pack,n)==32 && sizeof(Pack)==64,"packed");
alignas(16) struct Plain { char c; } single;
_Static_assert(alignof(struct Plain)==1 && __alignof__(single)==16,"tag");
alignas(0) char natural;
alignas(2) alignas(64) alignas(4) int first=42, second;
extern alignas(64) int first;
extern int first;
_Static_assert(__alignof__(first)==64 && __alignof__(second)==64,"decl");
_Static_assert(__alignof__(first+1)==4 && __alignof__(&first)==8,"expression");
_Static_assert(alignof(int)==4 && __alignof__(natural)==1,"same types");
extern alignas(32) int data[];
alignas(32) int data[]={8,9};
int pad, tentative;
int *before=&tentative;
alignas(256) int tentative;
alignas(16) extern int init;
extern alignas(16) int init=17;
#define OK(p,n) (!((unsigned long)(p)&((n)-1)))
static int recursion(int n) {
    char skip=n;
    static alignas(128) char scratch[7];
    alignas(1<<6) int a=n+1, b=n*2;
    alignas(32) int arr[4]={n,2};
    alignas(Pack) char y=7;
    alignas(256) char text[]="testing";
    alignas(64) int dynamic[n+1];
    dynamic[n]=n;
    if(!OK(scratch,128) || !OK(text,256) || !OK(&y,32) || !OK(dynamic,64)) return 1;
    if(!OK(&a,64) || !OK(&b,64) || !OK(arr,32) || arr[0]!=n || arr[3]) return 2;
    if(n && recursion(n-1)) return 3;
    if(skip!=n || dynamic[n]!=n || a!=n+1 || b!=n*2 || text[6]!='g' || y!=7) return 4;
    return 0;
}
int main(void) {
    if(!OK(&single,16) || !OK(&first,64) || !OK(&second,64) || first!=42) return 11;
    if(!OK(data,32) || data[1]!=9) return 12;
    if(recursion(8)) return 13;
    Pack p={1,2};
    if(!OK(&p.n,32) || p.c || p.n!=2 || __alignof__(p.n)!=32) return 14;
    if(!OK(before,256) || before!=&tentative || !OK(&init,16) || init!=17) return 15;
    return 42;
}
'''
EMBED = br'''
#include <libtcc.h>
int main(void) {
    TCCState *s=tcc_new();
    if(!s || tcc_set_output_type(s,TCC_OUTPUT_MEMORY) ||
       tcc_compile_string(s,"_Alignas(512) int shared=42;"
          "int check(void) { _Alignas(128) int local=shared;"
          "return ((unsigned long)&local&127)?0:local; }") ||
       tcc_relocate(s,TCC_RELOCATE_AUTO)) return 1;
    int (*fn)(void)=tcc_get_symbol(s,"check");
    int *p=tcc_get_symbol(s,"shared");
    int ok=p && !((unsigned long)p&511) && fn && fn()==42;
    tcc_delete(s);
    return ok ? 42 : 2;
}
'''
INVALID = [
    '_Alignas(3) int x;', '_Alignas(-1) int x;', '_Alignas(1ULL<<33) int x;',
    '_Alignas(2) int x;', '_Alignas(16.0) int x;', '_Alignas(void) int x;',
    '_Alignas(struct Missing) int x;', '_Alignas(int(void)) int x;',
    '_Alignas(8) typedef int x;', '_Alignas(8) int f(void);',
    'int f(_Alignas(8) int n);', 'void f(){register _Alignas(8) int n;}',
    'struct A {_Alignas(4) unsigned x:3;};', 'struct A {_Alignas(2) long n;};',
    'void f(int n){ _Alignas(n) int a; }',
    'void f(int n){ _Alignas((n++,8)) int a; }',
    'int a[sizeof(_Alignas(8) int)];',
    '_Alignas(8) extern int x; _Alignas(16) int x;',
    'extern _Alignas(32) int x; int x=1;',
    '_Alignas(32) int x; int x;',
    'int x=2; extern _Alignas(4) int x;',
    '_Alignas(16) int x=1; extern _Alignas(32) int x;',
]


def check(work, binary, host):
    sdk = suite['SDK']
    files = suite['fixture_manifest'](suite['builder'], ROOT/'user/desktop-manifest.json')
    assert sdk+'INCLUDE/STDALIGN.H' in files
    extra = {p: f for p, f in files.items() if p.startswith(sdk+'SOURCE')
             or p in (sdk+'BOOT.TXT', sdk+'LIB/LIBTCC.A', sdk+'LIB/LIBC.A')}
    clang = [os.environ.get('CLANG','clang'), '-target','x86_64-unknown-linux-gnu',
             '-O0','-std=gnu11','-ffreestanding','-fPIC','-x','c','-c','-','-o','-']
    inputs = {'call.c': CALL, 'impl.c': IMPL, 'local.c': LOCAL, 'embed.c': EMBED,
              'ccall.o':subprocess.check_output(clang,input=CALL),
              'cimpl.o':subprocess.check_output(clang,input=IMPL)}
    cases = [
        ('-Werror -c impl.c -o /impl.o',0), ('-Werror -c call.c -o /call.o',0),
        ('-Werror -run local.c',42), ('ccall.o -run impl.c',42), ('cimpl.o -run call.c',42),
        ('impl.o -run call.c',42), ('-r impl.o call.o -o /both.o',0),
        ('-static both.o -lc -o /app.bin',0), ('!/app.bin',42),
        ('-Wl,--whole-archive -ltcc -run embed.c',42),
        ('@'+sdk+'BOOT.TXT -o /self.bin',0), ('!/self.bin -c impl.c -o /self.o',0),
        ('!/self.bin cimpl.o -run call.c',42), ('!/self.bin -run local.c',42),
    ]
    for i, src in enumerate(INVALID):
        inputs[f'bad{i}.c'] = src.encode()
        cases.append((f'-c bad{i}.c -o /impl.o',1))
    cases.append(('impl.o -run call.c',42))
    for name,data in inputs.items():
        (work/name).write_bytes(data)
        extra['/'+name] = work/name
    if host:
        subprocess.run([host,'-c impl.c -o host.o'],cwd=work,check=True)
        extra['/host.o'] = work/'host.o'
        cases.append(('host.o -run call.c',42))
    results = suite['run_batch'](work,binary,extra,[cmd for cmd,_ in cases],memory=256)
    for (cmd, expected), (rc, out) in zip(cases, results, strict=True):
        assert rc == expected, (cmd,rc,out[:500])
        if expected==1:
            assert b'error:' in out, (cmd,out[:500])
    read = suite['fat']['Fat32']((work/'disk.img').read_bytes(),long_names=True).read
    obj = read('/impl.o')
    assert obj == read('/self.o')
    if host:
        assert obj == (work/'host.o').read_bytes()
    for obj in (obj,read('/both.o')):
        base = struct.unpack_from('<Q',obj,40)[0]
        count = struct.unpack_from('<H',obj,60)[0]
        sections = [struct.unpack_from('<IIQQQQIIQQ',obj,base+i*64) for i in range(count)]
        assert any(s[1]==1 and s[8]>=64 for s in sections)
        assert any(s[1]==8 and s[8]>=4096 for s in sections)
    print('PASS',len(cases),'alignment cases, ELF64, Clang ABI, libtcc and self-host')
    print('PASS static and automatic objects, VLA, records, declarations and error protection')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir', type=Path, default=ROOT/'build/fasm2')
    parser.add_argument('--host', type=Path)
    args = parser.parse_args()
    with tempfile.TemporaryDirectory(prefix='k64-align.',dir='/tmp') as temp:
        check(Path(temp),args.bin_dir.resolve(),args.host and args.host.resolve())
