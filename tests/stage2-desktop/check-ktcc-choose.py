#!/usr/bin/env python3
"""Test GNU expression selection and newlib's real-valued dispatch in the K64 guest."""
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
#define CH(c,x,y) __builtin_choose_expr(c,x,y)
#define SAME(x,t) __builtin_types_compatible_p(__typeof__(x),t)
struct point { int x, y; };
enum size { SMALL=1, LARGE=3 };
enum kind { RED, BLUE };
extern int no_definition(void);
static inline int not_used(void){return no_definition();}
static int state;
static int add(int a){state+=a;return state;}
static int table[CH(0, no_definition(), LARGE)] = {3,4,5};
static int *where = &CH(1,table[1],state);
static int (*call)(int) = CH(0,no_definition,add);
enum { computed = CH(1ULL<<60,CH(0, no_definition(),17),0) };
/* Expand the saved arm past TinyCC's 128-byte token allocator limit. */
#define SUM6 1+2+3+4+5+6
_Static_assert(CH(1,SUM6+SUM6+SUM6+SUM6,0)==84, "long arm");
_Static_assert(computed==17 && CH(-1,1,0), "integer selection");
_Static_assert(SAME(CH(1,1L,1LL),long), "long");
_Static_assert(SAME(CH(0,1L,1LL),long long), "long long");
_Static_assert(SAME(CH(1,(short)1,2.0),short), "no promotion");
_Static_assert(SAME(CH(0,1,(void)0),void), "void");
_Static_assert(SAME(CH(1,table,&table[0]),int[3]), "array type");
_Static_assert(sizeof(CH(1,table,0))==3*sizeof(int), "array extent");
_Static_assert(SAME(CH(1,"abc",0),char[4]), "string extent");
_Static_assert(!__builtin_types_compatible_p(enum kind,enum size), "enum tags");
_Static_assert(!__builtin_types_compatible_p(const int *,int *), "pointer qualifiers");
_Static_assert(__builtin_types_compatible_p(const int,int), "scalar qualifiers");
#ifndef __clang__
_Static_assert(CH(0 && no_definition(),0,1), "short circuit");
#endif
_Static_assert(CH(1,1,no_definition()), "unselected call");
static long wide(long n) { return 5+n; }
int check(void){
    int x=1, y=0;
    struct point p={20,1};
    struct { unsigned b:3; } bits;
    if (where!=&table[1] || *where!=4 || state) return 1;
    CH(1,x,y)=4;
    CH(0,x,y)++;
    CH(1,p.x,y)+=2;
    CH(0,table[0],bits.b)=7;
    if(x!=4 || y!=1 || p.x!=22 || bits.b!=7 || table[0]!=3) return 2;
    if(CH(1,CH(0,y,x),add(99))!=4 || state) return 3;
    if(CH(0,no_definition(),call)(3)!=3 || state!=3) return 4;
    if(CH(SAME(x++,int),x++,y++)!=4 || x!=5 || y!=1) return 5;
    if(CH(0,not_used(),(x<6 && y==1))!=1) return 6;
    if(CH(1,(x==5 && y==1),x?add(20):add(30))!=1 || state!=3) return 7;
    if(CH(0, (x && ++state), x && y)!=1 || state!=3) return 8;
    if(__builtin_choose_expr(1,1 ? (void)x, 9 : 0,(void)add(1))!=9) return 9;
    CH(1,(void)++x,(void)add(2));
    if(x!=6 || state!=3) return 10;
    if(CH(0, (x++, y++), ((struct point){17,23})).y!=23 || x!=6 || y!=1) return 11;
    if(CH(1,1,({ ++state; add(10); }))!=1 || state!=3) return 12;
    if(wide(7)+CH(0,add(19),wide(1))!=18 || state!=3) return 13;
    if(CH(1,__builtin_choose_expr(0,add(99),add(4)),no_definition())!=7) return 14;
    if(CH(1,table,no_definition())[2]!=5 || state!=7) return 15;
    if(sizeof(CH(0,add(11),++x))!=4 || state!=7 || x!=6) return 16;
    if(CH(1,p,3).x!=22 || CH(0,x,p).y!=1) return 17;
    if(CH(1,x,({ if(y) return 18; 0; }))!=6) return 19;
    if(CH(0,({ goto bad; 0; }),x)!=6) return 20;
    if(CH(1,x,({ __asm__ volatile("nop"); do { state++; } while(1); 0; }))!=6) return 21;
    return 42;
bad:
    return 22;
}
'''
MAIN = b'int check(void);int main(void){return check();}\n'
EMBED = br'''
#include <libtcc.h>
int main(void){
    TCCState *s=tcc_new();
    if(!s || tcc_set_output_type(s,TCC_OUTPUT_MEMORY) ||
       tcc_compile_string(s,"extern int missing(void);"
          "int answer(void){int a=39,b=1;"
          "__builtin_choose_expr(1,a,b)+=3;"
          "return __builtin_choose_expr(sizeof(long)==8,a,missing());}") ||
       tcc_relocate(s,TCC_RELOCATE_AUTO)) return 1;
    int (*f)(void)=tcc_get_symbol(s,"answer");
    int n=f?f():2;
    tcc_delete(s);
    return n;
}
'''


def newlib():
    base = suite['REFERENCE'].resolve().parents[2]/'contrib/sdk/sources/newlib/libc/include'
    cdefs, math = base/'sys/cdefs.h', base/'tgmath.h'
    if not cdefs.is_file() or not math.is_file():
        return None
    defs = cdefs.read_bytes().replace(b'\r\n', b'\n')
    tg = math.read_bytes().replace(b'\r\n', b'\n')
    start = defs.rindex(b'#define\t__generic(')
    generic = defs[start:defs.index(b'#endif', start)]
    # Select the upstream implementation that uses the GNU builtin for
    # float, double, long double and mixed integer dispatch. The complete
    # complex library is not needed to instantiate the real math macros.
    start = tg.index(b'#define\t__tg_type(')
    helpers = tg[start:tg.index(b'/* 7.22#4', start)]
    assert b'__builtin_choose_expr' in generic and helpers.count(b'__builtin_choose_expr') == 3
    return generic + b'#define _LDBL_EQ_DBL 1\n' + helpers + br'''
static int calls;
static float single(void){++calls;return 2.0f;}
static int codef(float x){return 1;}
static int code(double x){return 2;}
static int codel(long double x){return 3;}
static int pairf(float x,float y){return 10;}
static int pair(double x,double y){return 20;}
static int pairl(long double x,long double y){return 30;}
_Static_assert(!__tg_type(1.0, double _Complex), "real and complex");
_Static_assert(__builtin_types_compatible_p(float _Complex,_Complex float), "complex spellings");
int main(void){
    int x=0;
    __generic(x++,int,x,calls)=42;
    if(x!=42 || calls) return 1;
    if(__generic(1LL,long,0,__generic(1LL,long long,7,0))!=7) return 2;
    if(__tg_simple(single(),code)!=1 || calls!=1) return 3;
    if(__tg_simple(1.25,code)!=2 || __tg_simple(3,code)!=2) return 4;
    if(__tg_simple(1.25L,code)!=3) return 5;
    if(__tg_simple2(1.0f,2.0f,pair)!=10 || __tg_simple2(1.0f,2,pair)!=20) return 6;
    if(__tg_simple2(1,2.0L,pair)!=30) return 7;
    return x;
}
'''


def check(work, binary, host):
    sdk = suite['SDK']
    files = suite['fixture_manifest'](suite['builder'], ROOT/'user/desktop-manifest.json')
    extra = {p: f for p, f in files.items() if p.startswith(sdk+'SOURCE')
             or p in (sdk+'BOOT.TXT', sdk+'LIB/LIBTCC.A')}
    clang = [os.environ.get('CLANG','clang'), '-target','x86_64-unknown-linux-gnu',
             '-O0','-std=gnu11','-ffreestanding','-fPIC','-x','c','-c','-','-o','-']
    inputs = {'choose.c':SOURCE, 'main.c':MAIN, 'embed.c':EMBED,
              'ref.o':subprocess.check_output(clang, input=SOURCE)}
    original = newlib()
    cases = [
        ('ref.o -run main.c', 42), ('-Werror -c choose.c -o /choose.o', 0),
        ('choose.o -run main.c', 42), ('choose.o main.c -static -o /app.bin', 0),
        ('!/app.bin', 42), ('-Wl,--whole-archive -ltcc -run embed.c', 42),
        ('@'+sdk+'BOOT.TXT -o /self.bin', 0), ('!/self.bin -c choose.c -o /self.o', 0),
        ('self.o -run main.c', 42),
    ]
    if original:
        inputs['newlib.c'] = original
        # Clang rejects newlib's floating comparisons as integer constant
        # expressions. Run the unmodified macro bodies on both KTCC builds.
        cases += [('-Werror -run newlib.c', 42), ('!/self.bin -run newlib.c', 42)]
    invalid = [
        'CH(i,1,2)', 'CH(1-i,1,2)', 'CH(i++,1,2)', 'CH((i++,1),1,2)',
        'CH((0,1),1,2)', 'CH(1.0,1,2)', 'CH((void*)0,1,2)', 'CH(1,1,missing)',
        'CH(0,missing,1)', 'CH(1,1,2+)', 'CH(0,1+,2)', 'CH(1,1)',
        'CH(1,1,2,3)', 'CH(1,1,i)=2', 'CH(0,i,1)++', 'CH(0,CH(i,1,0),1)',
        '__builtin_types_compatible_p(int _Complex,int)',
    ]
    for i, expr in enumerate(invalid):
        inputs[f'bad{i}.c'] = ('#define CH __builtin_choose_expr\n'
                               f'int test(int i){{return {expr};}}').encode()
        cases.append((f'-c bad{i}.c -o /choose.o', 1))
    cases.append(('choose.o -run main.c',42))
    for name, data in inputs.items():
        (work/name).write_bytes(data)
        extra['/'+name] = work/name
    if host:
        subprocess.run([host, '-c choose.c -o host.o'], cwd=work, check=True)
        extra['/host.o'] = work/'host.o'
        cases.append(('host.o -run main.c',42))
    results = suite['run_batch'](work, binary, extra, [cmd for cmd, _ in cases], memory=256)
    for (cmd, expected), (rc, log) in zip(cases, results):
        assert rc == expected, (cmd, rc, log[:500])
        if expected == 1:
            assert b'error:' in log, (cmd, log[:500])
    disk = suite['fat']['Fat32']((work/'disk.img').read_bytes(), long_names=True)
    obj = disk.read('/choose.o')
    assert obj == disk.read('/self.o') and b'no_definition' not in obj
    if host:
        assert obj == (work/'host.o').read_bytes()
    print('PASS', len(cases), 'GNU choose_expr cases, Clang, libtcc, self-host and input errors')
    if original:
        print('PASS original newlib __generic and tgmath real-valued dispatch')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir', type=Path, default=ROOT/'build/fasm2')
    parser.add_argument('--host', type=Path)
    args = parser.parse_args()
    with tempfile.TemporaryDirectory(prefix='k64-choose.', dir='/tmp') as temp:
        check(Path(temp), args.bin_dir.resolve(), args.host and args.host.resolve())
