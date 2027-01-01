#!/usr/bin/env python3
"""Exercise C11 scalar atomics and native x86-64 code in KTCC guest threads."""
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
#include <stdatomic.h>
#include <stddef.h>
#if ATOMIC_BOOL_LOCK_FREE != 2 || ATOMIC_CHAR_LOCK_FREE != 2 || ATOMIC_SHORT_LOCK_FREE != 2 || ATOMIC_INT_LOCK_FREE != 2 || ATOMIC_LONG_LOCK_FREE != 2 || ATOMIC_LLONG_LOCK_FREE != 2 || ATOMIC_POINTER_LOCK_FREE != 2
#error scalar operations must be lock free
#endif
static volatile atomic_flag guard = ATOMIC_FLAG_INIT;
static atomic_uint_least64_t large = ATOMIC_VAR_INIT(0x1234567887654321ULL);
static int side;
static int bump(int i) { ++side; return i; }
struct item { long key; int value; };
struct slot { char c; atomic_long n; };
static struct item array[9];
static struct slot slots[3];
int check(void)
{
    volatile _Atomic int n;
    _Atomic(struct item *) ptr = array;
    int * _Atomic q;
    int i, data[4], *expected;
    atomic_schar b = -2;
    atomic_ushort h = 65535;
    atomic_bool ready = 0;
    atomic_size_t sz = 0;
    atomic_ptrdiff_t delta = 2;
    atomic_int_fast32_t mask = 5;
    memory_order order = memory_order_acq_rel;
    atomic_init(&n, 21);
    if (!atomic_is_lock_free(&n) || !atomic_is_lock_free(&large) ||
        !atomic_is_lock_free(&ptr) || sizeof(atomic_wchar_t)!=sizeof(wchar_t) ||
        sizeof(atomic_char16_t)!=2 || sizeof(atomic_char32_t)!=4 ||
        offsetof(struct slot,n)!=8 || sizeof(atomic_uintptr_t)!=8) return 1;
    if (atomic_flag_test_and_set_explicit(&guard, memory_order_acquire) ||
        !atomic_flag_test_and_set(&guard)) return 2;
    atomic_flag_clear_explicit(&guard, memory_order_release);
    if (atomic_flag_test_and_set(&guard)) return 3;
    atomic_flag_clear(&guard);
    if (atomic_exchange(&ready, 1) || !atomic_load_explicit(&ready, memory_order_consume)) return 4;
    if (atomic_fetch_add(&b,1)!=-2 || b!=-1 || atomic_fetch_sub(&b,2)!=-1 || b!=-3) return 5;
    if (atomic_fetch_add_explicit(&h, 2, order)!=65535 || h!=1) return 6;
    i = 4;
    if (atomic_compare_exchange_strong_explicit(&n,&i,99,order,memory_order_acquire) ||
        i!=21 || n!=21) return 7;
    if (!atomic_compare_exchange_weak(&n,&i,42) || i!=21 || n!=42) return 8;
    if (atomic_fetch_or(&mask,2)!=5 || atomic_fetch_xor(&mask,6)!=7 ||
        atomic_fetch_and_explicit(&mask,6,memory_order_relaxed)!=1 || mask!=0) return 9;
    if (atomic_exchange_explicit(&large, 9, memory_order_seq_cst)!=0x1234567887654321ULL) return 10;
    atomic_store_explicit(&large,0x200000001ULL,memory_order_release);
    if (atomic_load(&large)!=0x200000001ULL) return 11;
    if (atomic_fetch_add(&ptr,delta)!=array || ptr!=array+2 ||
        atomic_fetch_sub_explicit(&ptr,-2,memory_order_acquire)!=array+2 || ptr!=array+4) return 12;
    if (ptr++!=array+4 || --ptr!=array+4) return 13;
#ifdef __clang__
    /* Clang 18 does not accept compound assignment on atomic pointers. */
    if (atomic_fetch_add(&ptr,2)!=array+4 || atomic_fetch_sub(&ptr,3)!=array+6 ||
        ptr!=array+3) return 13;
#else
    if ((ptr+=2)!=array+6 ||
        (ptr-=3)!=array+3 || ptr!=array+3) return 13;
#endif
    atomic_init(&q,data+1);
    expected=data;
    if (atomic_compare_exchange_weak_explicit(&q,&expected,data+2,order,memory_order_relaxed) ||
        expected!=data+1 || !atomic_compare_exchange_strong(&q,&expected,data+3) ||
        q!=data+3) return 14;
    if ((n=6)!=6 || n++!=6 || --n!=6 || (n+=3)!=9 || (n-=1)!=8) return 15;
    if ((n|=2)!=10 || (n^=3)!=9 || (n&=8)!=8 || n!=8) return 16;
    if ((n*=6)!=48 || (n/=3)!=16 || (n>>=2)!=4 || (n<<=3)!=32 ||
        (n%=7)!=4 || n!=4) return 17;
    slots[1].n=7;
    side=0;
    if ((slots[bump(1)].n *= bump(6))!=42 || side!=2 || slots[1].n!=42) return 18;
    atomic_store(&sz,kill_dependency(bump(38)));
    if (sz+n!=42 || side!=3 || sizeof(++n)!=4 || n!=4) return 19;
    if (!_Generic(n,int:1,default:0) || !_Generic(&n,volatile _Atomic int *:1,default:0)) return 20;
    if ((h*=65535)!=65535 || (h*=2)!=65534 || h!=65534 || (b*=4)!=-12 || b!=-12) return 21;
    if (atomic_exchange(&q,data)!=data+3 || q!=data) return 22;
    if ((ready-=1)!=0 || ready || (ready+=1)!=1 || !ready) return 23;
    volatile _Atomic(float) f;
    _Atomic double values[2];
    union bits { unsigned long u; double d; } before, after;
    atomic_init(&f,1.25);
    if (atomic_exchange(&f,2.5f)!=1.25f || atomic_load(&f)!=2.5f) return 24;
    float want=1;
    if (atomic_compare_exchange_strong(&f,&want,7) || want!=2.5f ||
        !atomic_compare_exchange_strong(&f,&want,3.5) || f!=3.5f) return 25;
    if ((f=1.5f)!=1.5f || f++!=1.5f || --f!=1.5f || (f*=2)!=3 ||
        (f/=0.5)!=6 || (f-=1.25f)!=4.75f || f!=4.75f) return 26;
    atomic_store_explicit(&values[0],-0.0,memory_order_release);
    before.u=0;
    if (atomic_compare_exchange_strong(values,&before.d,2.0) ||
        before.u!=0x8000000000000000UL) return 27;
    before.u=0x7ff8000000012345UL;
    after.d=atomic_exchange_explicit(values,before.d,memory_order_acq_rel);
    if (after.u!=0x8000000000000000UL) return 28;
    after.d=atomic_load_explicit(values,memory_order_acquire);
    if (after.u!=before.u || !atomic_compare_exchange_strong(values,&before.d,3.0)) return 29;
    values[1]=7.25;
    side=0;
    if ((values[bump(1)] += bump(2))!=9.25 || side!=2 || values[1]!=9.25) return 30;
    if (atomic_load(values)+atomic_exchange(values+1,0.0)!=12.25) return 31;
    n=10;
    if ((n*=1.75)!=17 || (n/=1.125)!=15 || n!=15) return 32;
    if (sizeof(atomic_load(&f))!=4 || sizeof(atomic_exchange(values,8))!=8 || values[0]!=3.0)
        return 33;
    if (atomic_fetch_add(&f,0.25f)!=4.75f || atomic_fetch_sub(&f,2.5f)!=5.0f || f!=2.5f)
        return 34;
    side=0;
    if (atomic_fetch_add_explicit(values+bump(0),bump(4),bump(0))!=3.0 ||
        side!=3 || atomic_fetch_sub(values,0.75)!=7.0 || values[0]!=6.25) return 35;
    atomic_signal_fence(memory_order_seq_cst);
    atomic_thread_fence(memory_order_acq_rel);
    return 42;
}
'''
MAIN = b'int check(void);int main(void){return check();}\n'
EMBED = br'''
#include <libtcc.h>
int main(void) {
    TCCState *s=tcc_new();
    if(!s || tcc_set_output_type(s,TCC_OUTPUT_MEMORY) ||
       tcc_compile_string(s,"int f(void){ _Atomic long x=36; _Atomic double y=1.5;"
          "return (x+=3)+(int)(y*=2); }") ||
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

#include <stdatomic.h>
static atomic_flag lock = ATOMIC_FLAG_INIT;
static atomic_bool start;
static int protected;
static volatile _Atomic long total;
static atomic_int count;
static atomic_uint product = 1;
static _Atomic double sum;
static _Atomic float units;
static void worker(void) {
    int i;
    while (!atomic_load_explicit(&start,memory_order_acquire)) _ksys_thread_yield();
    for (i=0;i<10000;i++) {
        atomic_fetch_add_explicit(&total,0x100000001L,memory_order_relaxed);
        ++count;
        product *= 3u;
        atomic_fetch_add_explicit(&sum,0.25,memory_order_relaxed);
        units++;
        while (atomic_flag_test_and_set_explicit(&lock,memory_order_acquire))
            _ksys_thread_yield();
        protected++;
        atomic_flag_clear_explicit(&lock,memory_order_release);
    }
}
int main(void) {
    unsigned i, expected=1;
    char *stack=malloc(16384);
    if (!stack) return 1;
    long tid=_ksys_create_thread(worker,stack+16384);
    if (tid<=0) return 2;
    atomic_store_explicit(&start,1,memory_order_release);
    worker();
    while (_ksys_get_thread_slot(tid)) _ksys_thread_yield();
    free(stack);
    for (i=0;i<20000;i++) expected *= 3u;
    return sum==5000 && units==20000 && product==expected && protected==20000 && count==20000 &&
           total==20000*0x100000001L ? 42 : 3;
}
'''


def check(work, binary, host):
    sdk = suite['SDK']
    files = suite['fixture_manifest'](suite['builder'], ROOT/'user/desktop-manifest.json')
    extra = {p: f for p, f in files.items() if p.startswith(sdk+'SOURCE')
             or p in (sdk+'BOOT.TXT', sdk+'LIB/LIBTCC.A')}
    reference = subprocess.check_output([
        os.environ.get('CLANG', 'clang'), '-target', 'x86_64-unknown-linux-gnu',
        '-std=gnu11', '-O0', '-ffreestanding', '-fPIC', '-Wno-unevaluated-expression',
        '-x', 'c', '-c', '-', '-o', '-'], input=SOURCE)
    inputs = {'ops.c': SOURCE, 'main.c': MAIN, 'ref.o': reference, 'embed.c': EMBED,
              'thread.c': THREAD, 'start.c': b'int check(void);int _start(char *p){return check();}\n'}
    invalid = [
        '_Atomic(int[4]) x', '_Atomic(int ()) f', '_Atomic(_Atomic(int)) a',
        '_Atomic(const int) a', '_Atomic(long double) x', 'struct S { atomic_int a:1; }',
        '_Atomic(float) x; x|=1', '_Atomic double d; d%=2',
        '_Atomic(float) f; double want; atomic_compare_exchange_strong(&f,&want,1.0)',
        '_Atomic(double) d; atomic_fetch_xor(&d,1)',
        'atomic_int x; short i; atomic_compare_exchange_strong(&x,&i,0)',
        'atomic_int x; atomic_load_explicit(&x,memory_order_release)',
        'atomic_int x; atomic_store_explicit(&x,2,memory_order_acquire)',
        'const atomic_int x=1; x++', 'const atomic_int x=1; atomic_store(&x,0)',
        'int x; atomic_load(&x)', '_Atomic(int *) p; atomic_fetch_or(&p,2)',
        '_Atomic(void *) p; atomic_fetch_add(&p,2)', '_Atomic(int *) p; p*=2',
    ]
    for i, expr in enumerate(invalid):
        inputs[f'bad{i}.c'] = ('#include <stdatomic.h>\nvoid f(void){'+expr+';}').encode()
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
    inputs['lock.c'] = br'''
#include <stdatomic.h>
int main(void) {
    atomic_long a[2];
    volatile unsigned size=8;
    int n=0;
    if (!atomic_is_lock_free(&a[n++]) || n!=1) return 1;
    if (!__atomic_is_lock_free(size,&a[0]) || __atomic_is_lock_free(size,(char *)a+1)) return 2;
    if (__atomic_is_lock_free(0,a) || __atomic_is_lock_free(3,a) || __atomic_is_lock_free(16,a)) return 3;
    return 42;
}
'''
    cases.append(('-run lock.c', 42))
    # Clang 18 lowers integer -= double to an integer atomicrmw after
    # truncating the RHS. Check KTCC against the full C expression.
    inputs['promote.c'] = br'''
int main(void) {
    _Atomic int n=17;
    volatile double a=1.25;
    int expected=(int)(17-a);
    if ((n-=a)!=expected || n!=15) return 1;
    n=-17;
    return (n+=a)==(int)(-17+a) && n==-15 ? 42 : 2;
}
'''
    cases.append(('-run promote.c', 42))
    # Exercise the unchanged newlib header with KTCC's LP64 integer types.
    source = suite['REFERENCE'].resolve().parents[2]
    upstream = source/'contrib/sdk/sources/newlib/libc/include/stdatomic.h'
    if upstream.is_file():
        extra['/compat/stdatomic.h'] = upstream
        inputs['cdefs.h'] = b'#define __has_extension(x) 1\n#define __unused\n'
        inputs['types.h'] = b'#include <stdint.h>\n'
        extra['/compat/sys/cdefs.h'] = work/'cdefs.h'
        extra['/compat/sys/_types.h'] = work/'types.h'
        inputs['newlib.c'] = br'''
#include <stdatomic.h>
#ifndef __CLANG_ATOMICS
#error expected the original newlib header
#endif
int main(void) {
    atomic_flag f=ATOMIC_FLAG_INIT;
    atomic_uint_fast64_t v;
    int a[8];
    _Atomic(int *) p=a;
    int *expected=a;
    atomic_init(&v,40);
    if (atomic_flag_test_and_set(&f) || !atomic_is_lock_free(&v)) return 1;
    if (atomic_fetch_add(&p,2)!=a || p!=a+2) return 2;
    if (atomic_compare_exchange_weak(&p,&expected,a) || expected!=a+2) return 3;
    atomic_thread_fence(memory_order_release);
    atomic_flag_clear(&f);
    return atomic_fetch_add_explicit(&v,2,memory_order_relaxed)==40 ? atomic_load(&v) : 4;
}
'''
        cases.append(('-I/compat -run newlib.c', 42))
    for name, data in inputs.items():
        (work/name).write_bytes(data)
        extra['/'+name] = work/name
    if host:
        subprocess.run([host, f"-I{ROOT/'user/ktcc/include'} -c ops.c -o host.o"], cwd=work, check=True)
        extra['/host.o'] = work/'host.o'
        cases.append(('host.o -run main.c', 42))
    results = suite['run_batch'](work, binary, extra, [cmd for cmd, _ in cases], memory=256)
    failures = [(cmd, rc, log[:500]) for (cmd, expected), (rc, log) in zip(cases, results)
                if rc != expected or (expected == 1 and b'error:' not in log)]
    assert not failures, failures
    disk = suite['fat']['Fat32']((work/'disk.img').read_bytes(), long_names=True)
    obj = disk.read('/ops.o')
    assert obj == disk.read('/self.o')
    for opcode in (b'\xf0\x49\x0f\xc1\x12', b'\xf0\x49\x0f\xb1\x0a',
                   b'\xf0\x41\x0f\xb1\x0a', b'\x41\x86\x0a', b'\x0f\xae\xf0'):
        assert opcode in obj, opcode.hex()
    if host:
        assert disk.read('/ops.o') == (work/'host.o').read_bytes()
    print('PASS', len(cases), 'C11 atomic cases including Clang, native threads, libtcc and self-hosting')
    print('PASS', len(invalid), 'invalid atomic calls rejected without replacing the output object')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir', type=Path, default=ROOT/'build/fasm2')
    parser.add_argument('--host', type=Path)
    args = parser.parse_args()
    with tempfile.TemporaryDirectory(prefix='k64-stdatomic.', dir='/tmp') as temp:
        check(Path(temp), args.bin_dir.resolve(), args.host and args.host.resolve())
