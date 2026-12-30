#!/usr/bin/env python3
"""Exercise SysV AMD64 records split across GPR and XMM registers."""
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
typedef struct { long key; double value; } IS;
typedef struct { double value; long key; } SI;
typedef struct { float pair[2]; union { double as_fp; long as_int; } u; } Nest;
typedef struct { struct { int a,b; } ints; double d; } Sub;
typedef struct __attribute__((packed)) { double x; unsigned char tail; } Nine;
typedef struct { double x,y; } FF;
typedef struct { long x,y; } II;
typedef struct { long x,y,z; } Wide;
#define BIG 0x100000007L
IS forward(SI a,IS b);
SI reverse(IS a);
Nest nested(Nest n);
Sub sub(Sub n);
Nine small(Nine x);
long banks(IS a, SI b, IS c, SI d, IS e, SI f, SI g, double x);
long stack_gp(long a,long b,long c,long d,long e,long f,SI s,double x,IS t,long z);
long stack_fp(double a,double b,double c,double d,double e,double f,double g,double h,
              IS s,long x,SI t,long z);
long split_gp(int a,int b,int c,int d,int e,II pair,IS m);
long split_fp(double a,double b,double c,double d,double e,double f,double g,FF pair,SI m);
long pair_fp(double a,FF pair,IS x);
Wide big(IS first,SI second);
long vargp(int a,int b,int c,int d,int e,int f,...);
long varfp(double a,double b,double c,double d,double e,double f,double g,double h,...);
long varied(IS first,SI second,...);
long collect(__builtin_va_list ap);
'''
CALLEE = COMMON + br'''
IS forward(SI a,IS b){
    IS x = {a.key+b.key,a.value+b.value};
    return x;
}
SI reverse(IS a){
    SI x = {a.value+1.0,a.key+3};
    return x;
}
Nest nested(Nest n){
    n.pair[0] += 1; n.pair[1] += 2; n.u.as_int += 3;
    return n;
}
Sub sub(Sub n){
    n.ints.b+=n.ints.a; n.d+=n.ints.a;
    return n;
}
Nine small(Nine x){x.tail+=2;x.x+=2;return x;}
long banks(IS a, SI b, IS c, SI d, IS e, SI f, SI g, double x) {
    return a.key==1 && b.key==2 && c.key==3 && d.key==4 && e.key==5 && f.key==6 &&
           g.key==7 && a.value==1.5 && b.value==2.5 && c.value==3.5 && d.value==4.5 &&
           e.value==5.5 && f.value==6.5 && g.value==7.5 && x==8.5;
}
long stack_gp(long a,long b,long c,long d,long e,long f,SI s,double x,IS t,long z) {
    return f==6 && s.key==BIG && s.value==3.5 && x==12.5 && t.key==19 &&
           t.value==4.25 && z==BIG+1;
}
long stack_fp(double a,double b,double c,double d,double e,double f,double g,double h,
              IS s,long x,SI t,long z) {
    return h==8 && s.key==19 && s.value==4.25 && x==BIG+1 &&
           t.key==BIG && t.value==3.5 && z==22;
}
long split_gp(int a,int b,int c,int d,int e,II pair,IS m) {
    return e==5 && pair.x==7 && pair.y==8 && m.key==19 && m.value==4.25;
}
long split_fp(double a,double b,double c,double d,double e,double f,double g,FF pair,SI m) {
    return g==7 && pair.x==8.25 && pair.y==9.5 && m.key==BIG && m.value==3.5;
}
long pair_fp(double a,FF pair,IS x) {
    return a==1 && pair.x==8.25 && pair.y==9.5 && x.key==19 && x.value==4.25;
}
Wide big(IS first, SI second) {
    Wide w={first.key,second.key,(long)(first.value+second.value)};
    return w;
}
long vargp(int a,int b,int c,int d,int e,int f,...) {
    __builtin_va_list ap;
    __builtin_va_start(ap,f);
    SI s=__builtin_va_arg(ap,SI);
    double x=__builtin_va_arg(ap,double);
    IS t=__builtin_va_arg(ap,IS);
    long z=__builtin_va_arg(ap,long);
    __builtin_va_end(ap);
    return s.key==BIG && s.value==3.5 && x==12.5 && t.key==19 && t.value==4.25 && z==BIG+1;
}
long varfp(double a,double b,double c,double d,double e,double f,double g,double h,...) {
    __builtin_va_list ap;
    __builtin_va_start(ap,h);
    IS s=__builtin_va_arg(ap,IS);
    long x=__builtin_va_arg(ap,long);
    SI t=__builtin_va_arg(ap,SI);
    double z=__builtin_va_arg(ap,double);
    __builtin_va_end(ap);
    return s.key==19 && s.value==4.25 && x==BIG+1 && t.key==BIG && t.value==3.5 && z==22;
}
long varied(IS first,SI second,...) {
    __builtin_va_list ap, copy;
    __builtin_va_start(ap,second);
    __builtin_va_copy(copy,ap);
    long x=collect(copy);
    __builtin_va_end(copy);
    IS a=__builtin_va_arg(ap,IS);
    SI b=__builtin_va_arg(ap,SI);
    int z=__builtin_va_arg(ap,int);
    __builtin_va_end(ap);
    return first.key==19 && second.key==BIG && x==42 &&
           a.key==BIG+2 && a.value==6.5 && b.key==9 && b.value==9.75 && z==55;
}
'''
CALLER = COMMON + br'''
long collect(__builtin_va_list ap){
    IS a=__builtin_va_arg(ap,IS);
    SI b=__builtin_va_arg(ap,SI);
    int z=__builtin_va_arg(ap,int);
    return a.key==BIG+2 && a.value==6.5 && b.key==9 && b.value==9.75 && z==55 ? 42 : 0;
}
static SI a={3.5,BIG};
static IS b={19,4.25};
static SI indirect(IS *p, SI (*fn)(IS)) {return fn(*p);}
int main(void) {
    IS c=forward(a,b);
    if(c.key!=BIG+19 || c.value!=7.75) return 1;
    SI d=indirect(&c,reverse);
    if(d.key!=BIG+22 || d.value!=8.75) return 2;
    if(reverse(forward(a,b)).value!=8.75) return 3;
    Nest x={{2,4},{0}};
    x.u.as_int=BIG;
    Nest y=nested(x);
    if(y.pair[0]!=3 || y.pair[1]!=6 || y.u.as_int!=BIG+3) return 4;
    Sub s={{12,13},1.5};
    s=sub(s);
    if(s.ints.a!=12 || s.ints.b!=25 || s.d!=13.5) return 5;
    Nine n={3.5,97};
    n=small(n);
    if(n.x!=5.5 || n.tail!=99) return 6;
    if(!stack_gp(1,2,3,4,5,6,a,12.5,b,BIG+1)) return 7;
    if(!stack_fp(1,2,3,4,5,6,7,8,b,BIG+1,a,22)) return 8;
    II ii={7,8};
    FF ff={8.25,9.5};
    if(!split_gp(1,2,3,4,5,ii,b)) return 9;
    if(!split_fp(1,2,3,4,5,6,7,ff,a)) return 10;
    if(!pair_fp(1,ff,b)) return 11;
    Wide w=big(b,a);
    if(w.x!=19 || w.y!=BIG || w.z!=7) return 12;
    if(!vargp(1,2,3,4,5,6,a,12.5,b,BIG+1)) return 13;
    if(!varfp(1,2,3,4,5,6,7,8,b,BIG+1,a,22.0)) return 14;
    IS z={BIG+2,6.5};
    SI q={9.75,9};
    if(!varied(b,a,z,q,55)) return 15;
    if(!banks((IS){1,1.5},(SI){2.5,2},(IS){3,3.5},(SI){4.5,4},(IS){5,5.5},
              (SI){6.5,6},(SI){7.5,7},8.5)) return 16;
    return 42;
}
'''
HEADER = COMMON + br'''
#include <stdarg.h>
static int sum(int n,...) {
    va_list lists[2];
    va_start(lists[0],n);
    va_copy(lists[1],lists[0]);
    if(sizeof(va_arg(lists[0],SI))!=16) return 1;
    for(int i=0; i<2; ++i) {
        IS a=va_arg(lists[i],IS);
        SI b=va_arg(lists[i],SI);
        if(a.key!=BIG || a.value!=3.5 || b.key!=8 || b.value!=4.25) return 2;
        va_end(lists[i]);
    }
    return 42;
}
int main(void) {
    IS s={BIG,3.5};
    SI t={4.25,8};
    return sum(2,s,t);
}
'''
EMBED = br'''
#include <libtcc.h>
typedef struct { long key; double value; } IS;
typedef struct { double value; long key; } SI;
int main(void) {
    TCCState *s=tcc_new();
    if(!s || tcc_set_output_type(s,TCC_OUTPUT_MEMORY) ||
       tcc_compile_string(s,"typedef struct {long k;double v;} IS;"
          "typedef struct {double v;long k;} SI;"
          "IS pick(SI a,...){__builtin_va_list ap;__builtin_va_start(ap,a);"
          "IS b=__builtin_va_arg(ap,IS); b.v+=a.v; b.k+=a.k;return b;}") ||
       tcc_relocate(s,TCC_RELOCATE_AUTO)) return 1;
    IS (*fn)(SI,...)=tcc_get_symbol(s,"pick");
    SI a={2.5,19};
    IS b={23,4.25};
    if(!fn) return 2;
    IS x=fn(a,b);
    tcc_delete(s);
    return x.key==42 && x.value==6.75 ? 42 : 3;
}
'''


def check(work, binary, host):
    sdk = suite['SDK']
    files = suite['fixture_manifest'](suite['builder'], ROOT/'user/desktop-manifest.json')
    extra = {p: f for p, f in files.items() if p.startswith(sdk+'SOURCE')
             or p in (sdk+'BOOT.TXT', sdk+'LIB/LIBTCC.A', sdk+'LIB/LIBC.A')}
    clang = [os.environ.get('CLANG','clang'), '-target','x86_64-unknown-linux-gnu',
             '-O0','-std=gnu11','-ffreestanding','-fPIC','-x','c','-c','-','-o','-']
    inputs = {'call.c': CALLER, 'impl.c': CALLEE, 'fmt.c': HEADER, 'embed.c': EMBED,
              'ccall.o':subprocess.check_output(clang,input=CALLER),
              'cimpl.o':subprocess.check_output(clang,input=CALLEE)}
    cases = [
        ('-Werror -c impl.c -o /impl.o',0), ('-Werror -c call.c -o /call.o',0),
        ('ccall.o -run impl.c',42), ('cimpl.o -run call.c',42), ('impl.o -run call.c',42),
        ('-Werror -run fmt.c',42), ('-static call.o impl.o -lc -o /app.bin',0),
        ('!/app.bin',42), ('-Wl,--whole-archive -ltcc -run embed.c',42),
        ('@'+sdk+'BOOT.TXT -o /self.bin',0), ('!/self.bin -c impl.c -o /self.o',0),
        ('!/self.bin -c call.c -o /other.o',0), ('self.o -run call.c',42),
        ('!/self.bin cimpl.o -run call.c',42), ('!/self.bin -run fmt.c',42),
    ]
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
    read = suite['fat']['Fat32']((work/'disk.img').read_bytes(),long_names=True).read
    assert read('/impl.o') == read('/self.o') and read('/call.o') == read('/other.o')
    if host:
        assert read('/impl.o') == (work/'host.o').read_bytes()
    print('PASS',len(cases),'mixed INTEGER/SSE cases, Clang ABI both ways, libtcc and self-host')
    print('PASS packed tail, nested records and union, register exhaustion and va_copy')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir', type=Path, default=ROOT/'build/fasm2')
    parser.add_argument('--host', type=Path)
    args = parser.parse_args()
    with tempfile.TemporaryDirectory(prefix='k64-mixed.',dir='/tmp') as temp:
        check(Path(temp),args.bin_dir.resolve(),args.host and args.host.resolve())
