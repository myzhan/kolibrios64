#!/usr/bin/env python3
"""Exercise native GNU atomics, legacy locks and real KTCC guest threads."""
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
#define REL __ATOMIC_RELEASE
#define ACQ __ATOMIC_ACQUIRE
#define AR __ATOMIC_ACQ_REL
#define SC __ATOMIC_SEQ_CST
#define RLX __ATOMIC_RELAXED
#if !__GCC_HAVE_SYNC_COMPARE_AND_SWAP_8 || __ATOMIC_CONSUME != 1
#error missing atomic predefines
#endif
#define ORDER(op, value) do { \
    unsigned long n=13; \
    if (__sync_fetch_and_##op(&n,6)!=13 || n!=(value)) return 27; \
    n=13; \
    if (__sync_##op##_and_fetch(&n,6)!=(value) || n!=(value)) return 28; \
    n=13; \
    if (__atomic_fetch_##op(&n,6,AR)!=13 || n!=(value)) return 29; \
    n=13; \
    if (__atomic_##op##_fetch(&n,6,AR)!=(value) || n!=(value)) return 30; \
} while(0)
#define WIDTH(T) do { \
    T v[3] = {17, (T)-2, 29}, e = 36; \
    if (__atomic_fetch_add(v+1, 3, RLX) != (T)-2 || v[1] != 1) return 1; \
    if (__sync_sub_and_fetch(v+1, 2) != (T)-1 || v[1] != (T)-1) return 2; \
    if (__atomic_exchange_n(v+1, 7, AR) != (T)-1 || v[1] != 7) return 3; \
    if (__atomic_compare_exchange_n(v+1,&e,19,0,AR,ACQ) || e != 7 || v[1]!=7) return 4; \
    if (!__atomic_compare_exchange_n(v+1,&e,21,0,SC,SC) || e!=7 || v[1]!=21) return 5; \
    if (__sync_val_compare_and_swap(v+1, 21, -3) != 21 || v[1]!=(T)-3) return 6; \
    if (!__sync_bool_compare_and_swap(v+1, -3, 13) || v[1] != 13) return 7; \
    if (__atomic_fetch_and(v+1, 6, ACQ)!=13 || __sync_xor_and_fetch(v+1,7)!=3) return 8; \
    if (__sync_fetch_and_or(v+1, 4)!=3 || __atomic_nand_fetch(v+1,5,SC)!=(T)~5) return 9; \
    if (__sync_lock_test_and_set(v+1,1)!=(T)~5) return 10; \
    __sync_lock_release(v+1); \
    if (v[1] || v[0]!=17 || v[2]!=29) return 11; \
} while(0)
static int seen;
static int side(int x) { ++seen; return x; }
#define BUFFER(T) do { \
    T data[3]={19,47,83}, from=51, to[3]={9,0,7}, want=50; \
    __atomic_load(data+1,to+1,ACQ); \
    if (to[1]!=47) return 30; \
    __atomic_store(data+1,&from,REL); \
    if (data[1]!=51 || from!=51) return 31; \
    from=27; \
    __atomic_exchange(data+1,&from,to+1,AR); \
    if (data[1]!=27 || to[1]!=51 || from!=27) return 32; \
    if (__atomic_compare_exchange(data+1,&want,to+1,0,SC,ACQ) || want!=27 || data[1]!=27) return 33; \
    if (!__atomic_compare_exchange(data+1,&want,to+1,0,SC,ACQ) || want!=27 || data[1]!=51) return 34; \
    if (data[0]!=19 || data[2]!=83 || to[0]!=9 || to[2]!=7) return 35; \
} while(0)
int check(void) {
    int i=0, a[3]={14,8,0}, expected=5;
    int *volatile p=a, *e=a+1;
    volatile long big = 0x123456789abcdef0L;
    unsigned char flags[3]={1,0,2};
    _Bool b=1;
    ORDER(add,19);
    ORDER(sub,7);
    ORDER(and,4);
    ORDER(or,15);
    ORDER(xor,11);
    ORDER(nand,~4UL);
    WIDTH(signed char);
    WIDTH(unsigned char);
    WIDTH(short);
    WIDTH(unsigned short);
    WIDTH(int);
    WIDTH(unsigned int);
    WIDTH(long);
    WIDTH(unsigned long long);
    if (__atomic_load_n(&big,ACQ) != 0x123456789abcdef0L) return 12;
    if (__sync_add_and_fetch(&big, 0x100000000L) != 0x123456799abcdef0L) return 13;
    if (__atomic_sub_fetch(&big,0x323456799abcdef0L,SC) != -0x2000000000000000L) return 14;
    if (__atomic_compare_exchange_n(&p,&e,a+2,1,SC,ACQ) || p!=a || e!=a) return 15;
    if (!__atomic_compare_exchange_n(&p,&e,a+1,0,SC,ACQ) || p!=a+1 || e!=a) return 16;
    if (__atomic_fetch_add(&p,4,SC)!=a+1 || p!=a+2) return 17;
    if (__sync_val_compare_and_swap(&p,a+2,a)!=a+2 || p!=a) return 18;
    if (__atomic_test_and_set(flags+1,ACQ) || !__atomic_test_and_set(flags+1,SC)) return 19;
    __atomic_clear(flags+1,REL);
    if (flags[1] || flags[0]!=1 || flags[2]!=2) return 20;
    if (!__atomic_exchange_n(&b,0,AR) || __atomic_load_n(&b,ACQ)) return 21;
    if (sizeof(__atomic_load_n(a+i++,SC))!=sizeof(int) || i) return 22;
    __atomic_store_n(a+i++,side(5),side(REL));
    if (a[0]!=5 || i!=1 || seen!=2) return 23;
    if (!__atomic_compare_exchange_n(a,&expected,side(9),side(0),side(AR),side(ACQ)) ||
        seen!=6 || a[0]!=9 || expected!=5) return 24;
    if (side(1)+__sync_fetch_and_add(a,__atomic_add_fetch(a+1,1,SC))!=10 ||
        a[0]!=18 || a[1]!=9 || seen!=7) return 25;
    __sync_synchronize();
    __atomic_thread_fence(side(SC));
    __atomic_signal_fence(side(ACQ));
    if (seen!=9) return 26;
    BUFFER(unsigned char);
    BUFFER(short);
    BUFFER(float);
    BUFFER(double);
    BUFFER(unsigned long);
    struct __attribute__((aligned(8))) pair { unsigned key, value; };
    struct pair old={7,31}, newval={9,42}, out, other={7,30};
    seen=0;
    __atomic_exchange(&old+side(0),&newval+side(0),&out+side(0),side(AR));
    if (seen!=4 || out.key!=7 || out.value!=31 || old.key!=9 || old.value!=42) return 36;
    if (__atomic_compare_exchange(&old,&other,&out,side(0),side(SC),side(ACQ)) ||
        seen!=7 || other.key!=9 || other.value!=42) return 37;
    if (!__atomic_compare_exchange(&old,&other,&out,0,SC,ACQ) || old.key!=7 || old.value!=31) return 38;
    union raw { unsigned long bits; double fp; } word={0x7ff8000001234567UL}, copy;
    __atomic_load(&word,&copy,SC);
    if (copy.bits!=word.bits) return 39;
    int *next=a+2, *oldptr;
    __atomic_store(&p,&next,SC);
    __atomic_load(&p,&oldptr,SC);
    if (oldptr!=next || p!=a+2) return 40;
    return 42;
}
'''
MAIN = b'int check(void);int main(void){return check();}\n'
EMBED = br'''
#include <libtcc.h>
int main(void) {
    TCCState *s=tcc_new();
    if(!s || tcc_set_output_type(s,TCC_OUTPUT_MEMORY) ||
       tcc_compile_string(s,"int f(void){ long x=39,y=7,z;"
          "__atomic_exchange(&x,&y,&z,5);return __atomic_add_fetch(&z,3,5); }") ||
       tcc_relocate(s,TCC_RELOCATE_AUTO)) return 1;
    int (*f)(void)=tcc_get_symbol(s,"f");
    int n=f?f():2;
    tcc_delete(s);
    return n;
}
'''
THREAD = br'''
#include <sys/ksys.h>
#include <stdlib.h>
static int malloc_mutex;
static void __menuet__delay100(int t) { _ksys_thread_yield(); }
#include "lock.h"
static int start, protected, count;
static volatile long total;
static void worker(void) {
    int i;
    while (!__atomic_load_n(&start,__ATOMIC_ACQUIRE)) _ksys_thread_yield();
    for (i=0;i<10000;i++) {
        __atomic_add_fetch(&total,0x100000001L,__ATOMIC_RELAXED);
        __sync_fetch_and_add(&count,1);
        malloc_lock();
        protected++;
        malloc_unlock();
    }
}
int main(void) {
    char *stack=malloc(16384);
    if (!stack) return 1;
    long tid=_ksys_create_thread(worker,stack+16384);
    if (tid<=0) return 2;
    __atomic_store_n(&start,1,__ATOMIC_RELEASE);
    worker();
    while (_ksys_get_thread_slot(tid)) _ksys_thread_yield();
    free(stack);
    return !malloc_mutex && protected==20000 && count==20000 &&
           total==20000*0x100000001L ? 42 : 3;
}
'''


def upstream(inputs, cases):
    source = suite['REFERENCE'].resolve().parent.parent.parent
    allocator = source/'programs/develop/libraries/menuetlibc/src/libc/ansi/stdlib/malloc.c'
    # CI can use a sparse checkout with only the KTCC subdirectory.
    if allocator.is_file():
        code = allocator.read_bytes()
        inputs['lock.h'] = code[code.index(b'static inline void malloc_lock'):
                                code.index(b'#define MIN_SAVE_EXTRA')]
    else:
        inputs['lock.h'] = br'''
static void malloc_lock(void) { while (__sync_lock_test_and_set(&malloc_mutex,1)) _ksys_thread_yield(); }
static void malloc_unlock(void) { __sync_lock_release(&malloc_mutex); }
'''
    sdk = source/'contrib/sdk/sources'
    av = sdk/'ffmpeg/ffmpeg-2.8/libavutil'
    if (av/'atomic_gcc.h').is_file():
        for name in ('atomic.h', 'atomic_gcc.h'):
            inputs[name] = (av/name).read_bytes()
        inputs['config.h'] = b'#define HAVE_ATOMICS_NATIVE 1\n#define HAVE_ATOMICS_GCC 1\n'
        inputs['av.c'] = br'''
#include "atomic.h"
int main(void) {
    int a=0,b=1;
    void *volatile p=&a;
    avpriv_atomic_int_set(&a,40);
    if (avpriv_atomic_int_get(&a)!=40 || avpriv_atomic_int_add_and_fetch(&a,2)!=42) return 1;
    if (avpriv_atomic_ptr_cas(&p,&b,&b)!=&a || p!=&a) return 2;
    if (avpriv_atomic_ptr_cas(&p,&a,&b)!=&a || p!=&b) return 3;
    return a;
}
'''
        cases.extend([('-DHAVE_ATOMIC_COMPARE_EXCHANGE=1 -run av.c', 42),
                      ('-DHAVE_SYNC_VAL_COMPARE_AND_SWAP=1 -run av.c', 42)])
    drm = sdk/'libdrm/xf86atomic.h'
    if drm.is_file():
        inputs['xf86atomic.h'] = drm.read_bytes()
        inputs['drm.c'] = br'''
#include "xf86atomic.h"
int main(void) {
    atomic_t x={0};
    atomic_inc(&x);
    if (atomic_inc_return(&x)!=2 || atomic_cmpxchg(&x,2,1)!=2 || !atomic_dec_and_test(&x)) return 1;
    atomic_add(&x,44);
    atomic_dec(&x,2);
    return atomic_read(&x);
}
'''
        cases.append(('-run drm.c', 42))


def check(work, binary, host):
    sdk = suite['SDK']
    files = suite['fixture_manifest'](suite['builder'], ROOT/'user/desktop-manifest.json')
    extra = {p: f for p, f in files.items() if p.startswith(sdk+'SOURCE')
             or p in (sdk+'BOOT.TXT', sdk+'LIB/LIBTCC.A')}
    reference = subprocess.check_output([
        os.environ.get('CLANG', 'clang'), '-target', 'x86_64-unknown-linux-gnu',
        '-std=gnu99', '-O0', '-ffreestanding', '-fPIC', '-Wno-unevaluated-expression',
        '-Wno-sync-fetch-and-nand-semantics-changed', '-x', 'c', '-c', '-', '-o', '-'], input=SOURCE)
    inputs = {'ops.c': SOURCE, 'main.c': MAIN, 'ref.o': reference, 'embed.c': EMBED,
              'thread.c': THREAD, 'start.c': b'int check(void);int _start(char *p){return check();}\n'}
    invalid = [
        '__atomic_load_n(3, 5)', '__atomic_store_n(&ro,1,5)', '__atomic_load_n(&x, 3)',
        '__atomic_store_n(&x,2,2)', '__atomic_thread_fence(7)', '__atomic_exchange_n(&d,0,5)',
        '__atomic_compare_exchange_n(&x,&s,1,0,5,1)', '__atomic_compare_exchange_n(&x,&ro,1,0,5,0)',
        '__atomic_compare_exchange_n(&x,&x,1,0,2,5)', '__atomic_compare_exchange_n(&x,&x,1,0,5,3)',
        '__sync_fetch_and_add(&d,1)', '__sync_lock_release(&ro)', '__sync_synchronize(0)',
        '__atomic_load(&x,&ro,5)', '__atomic_store(&ro,&x,5)', '__atomic_store(&x,3,5)',
        '__atomic_exchange(&x,&x,&s,5)', '__atomic_compare_exchange(&x,&x,&s,0,5,2)',
        '__atomic_load(&x,&x,3)', '__atomic_store(&x,&x,2)',
        'struct rec {char b[3];} a,b; __atomic_load(&a,&b,0)',
        'struct pair {long a,b;} a,b; __atomic_store(&a,&b,5)',
    ]
    for i, expr in enumerate(invalid):
        inputs[f'bad{i}.c'] = ('void f(void){int x;const int ro=1;short s;double d;'+expr+';}').encode()
    cases = [
        ('ref.o -run main.c', 42), ('ops.c -run main.c', 42),
        ('-c ops.c -o /ops.o', 0), ('ops.o -run main.c', 42),
        ('-r ops.o start.c -o /combo.o', 0), ('-nostdlib combo.o -o /bare.bin', 0),
        ('!/bare.bin', 42), ('-Wl,--whole-archive -ltcc -run embed.c', 42),
        ('@'+sdk+'BOOT.TXT -o /self.bin', 0), ('!/self.bin -c ops.c -o /self.o', 0),
        ('self.o -run main.c', 42), ('thread.c -o /thread.bin', 0), ('!/thread.bin', 42),
        *[(f'-c bad{i}.c -o /ops.o', 1) for i in range(len(invalid))],
        ('ops.o -run main.c', 42),
    ]
    upstream(inputs, cases)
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
    print('PASS', len(cases), 'atomic cases including Clang, native threads, libtcc and self-hosting')
    print('PASS', len(invalid), 'invalid atomic calls rejected without replacing the output object')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir', type=Path, default=ROOT/'build/fasm2')
    parser.add_argument('--host', type=Path)
    args = parser.parse_args()
    with tempfile.TemporaryDirectory(prefix='k64-atomic.', dir='/tmp') as temp:
        check(Path(temp), args.bin_dir.resolve(), args.host and args.host.resolve())
