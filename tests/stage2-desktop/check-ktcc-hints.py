#!/usr/bin/env python3
"""Compile original newlib and FFmpeg cache hints in K64, including a self-host."""
import argparse
import os
from pathlib import Path
import re
import runpy
import struct
import subprocess
import tempfile

HERE = Path(__file__).resolve().parent
suite = runpy.run_path(str(HERE/'check-ktcc-upstream.py'))
ROOT = suite['ROOT']

LEVELS = br'''
void hints(const void *p) {
    __builtin_prefetch(p,0,0);
    __builtin_prefetch(p,0,1);
    __builtin_prefetch(p,0,2);
    __builtin_prefetch(p,0,3);
    __builtin_prefetch(p);
    __builtin_prefetch(p,1);
}
'''

PROBE = br'''
void hints(const void *);
_Static_assert(sizeof(__builtin_expect(1,1)) == sizeof(long), "LP64");
_Static_assert(_Generic(__builtin_expect(1U,0), long:1, default:0), "signed long");
_Static_assert(__builtin_expect(-15,0)==-15, "negative");
_Static_assert(__builtin_expect(0xffffffffU,1)==4294967295L, "unsigned");
_Static_assert(__builtin_expect_with_probability(1,1,0.75)==1, "probability");
_Static_assert(_Generic(__builtin_assume_aligned((int*)0,4),void*:1,default:0), "pointer");
static unsigned char buffer[32] __attribute__((aligned(16)));
static unsigned calls;
static unsigned char *address(void) { ++calls; return buffer; }
static int displacement(void) { ++calls; return 1; }
static long value(long n) { return n; }
static int run(void) {
    volatile long x=0x1ffffffffL;
    unsigned char byte;
    int i=-4;
    struct { unsigned n:5; signed s:4; } b;
    b.n=23; b.s=-5;
    hints(buffer);
    __builtin_prefetch(address()+2, 1, 1+1);
    if(calls!=1) return 1;
    __builtin_prefetch((void*)0);
    __builtin_prefetch((void*)0x200000000000L, 1, 0);
    if(sizeof((__builtin_prefetch(address()),0))!=4 || calls!=1) return 2;
    if(__builtin_assume_aligned(address()+1,16,displacement())!=buffer+1 || calls!=3) return 3;
    if(__builtin_assume_aligned((void*)x,1)!=(void*)x) return 4;
    if(__builtin_expect(i++,1)!=-4 || i!=-3) return 5;
    if(__builtin_expect((unsigned)x,1)!=4294967295L) return 6;
    if(__builtin_expect((int)x,0)!=-1) return 7;
    if(__builtin_expect(b.n,1)!=23 || __builtin_expect(b.s,0)!=-5) return 8;
    if(__builtin_expect_with_probability(value(x),1,0.25)!=x) return 9;
    if(!__builtin_expect(i<0 && x>0,1)) return 10;
    if(__builtin_expect(value(x),0) + (__builtin_prefetch(address()),3)!=x+3 || calls!=4) return 11;
    if(__builtin_expect((byte=(int)x),1)!=255 || byte!=255) return 12;
    if(__builtin_expect(value(x),displacement())!=x || calls!=5) return 13;
    return 42;
}
#ifdef RAW
int _start(char *args){return run();}
#else
int main(void){return run();}
#endif
'''

EMBED = br'''
#include <libtcc.h>
int main(void) {
    TCCState *s=tcc_new();
    if (!s || tcc_set_output_type(s,TCC_OUTPUT_MEMORY) ||
        tcc_compile_string(s,"int choose(void){int a=42;"
                             "int *p=__builtin_assume_aligned(&a,4);"
                             "__builtin_prefetch(p,1,3);"
                             "return __builtin_expect(*p,42);}") ||
        tcc_relocate(s,TCC_RELOCATE_AUTO)) return 1;
    int (*choose)(void)=tcc_get_symbol(s,"choose");
    int result=choose?choose():2;
    tcc_delete(s);
    return result;
}
'''

LIST = br'''
#include <stddef.h>
#include "list.h"
int main(void) {
    struct list_head a, b, head, *p;
    struct hlist_node x, y, *q;
    HLIST_HEAD(ht);
    int value=0;
    INIT_LIST_HEAD(&head);
    list_add(&a,&head);
    list_add_tail(&b,&head);
    list_for_each(p,&head) value=10*value+(p==&a?1:2);
    list_for_each_prev(p,&head) value=10*value+(p==&a?1:2);
    if(value!=1221) return 1;
    list_del(&a);
    list_for_each(p,&head) if(p!=&b) return 2;
    hlist_add_head(&x,&ht);
    hlist_add_head(&y,&ht);
    value=0;
    hlist_for_each(q,&ht) value+=q==&y?40:2;
    return value;
}
'''


def instructions(obj):
    assert obj[:6] == b'\x7fELF\x02\x01'
    table, = struct.unpack_from('<Q', obj, 40)
    size, count, names = struct.unpack_from('<HHH', obj, 58)
    base, = struct.unpack_from('<Q', obj, table+size*names+24)
    for i in range(count):
        header = table + size*i
        offset, = struct.unpack_from('<I', obj, header)
        if obj.startswith(b'.text\0', base+offset):
            pos, length = struct.unpack_from('<QQ', obj, header+24)
            return [b[0] >> 3 for b in re.findall(rb'\x0f\x18([\x00-\x1f])', obj[pos:pos+length])]
    raise AssertionError('missing .text')


def check(work, binary, host):
    files = suite['fixture_manifest'](suite['builder'], ROOT/'user/desktop-manifest.json')
    sdk = suite['SDK']
    extra = {p: f for p, f in files.items() if p.startswith(sdk+'SOURCE')
             or p in (sdk+'BOOT.TXT', sdk+'LIB/LIBTCC.A')}
    sources = suite['REFERENCE'].resolve().parents[2]/'contrib/sdk/sources'
    newlib = sources/'newlib/libc/pe/list.h'
    ffmpeg = sources/'ffmpeg/ffmpeg-2.8/libpostproc/postprocess_template.c'
    inputs = {'levels.c': LEVELS, 'probe.c': PROBE, 'embed.c': EMBED}
    cases = [
        ('-Werror -c levels.c -o /levels.o', 0), ('levels.o -run probe.c', 42),
        ('-nostdlib -DRAW levels.o probe.c -o /raw.bin', 0), ('!/raw.bin', 42),
        ('levels.o probe.c -static -o /probe.bin', 0), ('!/probe.bin', 42),
        ('-Wl,--whole-archive -ltcc -run embed.c', 42),
        ('@'+sdk+'BOOT.TXT -o /self.bin', 0), ('!/self.bin -c levels.c -o /self.o', 0),
        ('!/self.bin self.o -run probe.c', 42),
    ]
    if newlib.is_file():
        inputs.update({'list.h':newlib.read_bytes(), 'list.c':LIST})
        cases.append(('-Werror -run list.c', 42))
    if ffmpeg.is_file():
        data = ffmpeg.read_bytes()
        begin = data.index(b'static inline void RENAME(prefetchnta)', data.index(
            b'#elif !ARCH_X86 && AV_GCC_VERSION_AT_LEAST(3,2)'))
        wrappers = data[begin:data.index(b'#else', begin)]
        assert wrappers.count(b'__builtin_prefetch(')==4
        inputs['ff.c'] = b'#define RENAME(f) f\n'+wrappers+br'''
int main(void) {
    int x=42;
    prefetchnta(&x); prefetcht0(&x); prefetcht1(&x); prefetcht2(&x);
    return x;
}
'''
        cases.append(('-Werror -run ff.c', 42))
    invalid = [
        '__builtin_prefetch()', '__builtin_prefetch(1)', '__builtin_prefetch(p,-1)',
        '__builtin_prefetch(p,0,4)', '__builtin_prefetch(p,0,4294967296UL)',
        '__builtin_prefetch(p,0,i)', '__builtin_prefetch(p,(i++,1))',
        '__builtin_prefetch(p,1,1,2)', '__builtin_assume_aligned(p,3)',
        '__builtin_assume_aligned(p,0)', '__builtin_assume_aligned(p,i)',
        '__builtin_assume_aligned(p,(-9223372036854775807L-1))',
        '__builtin_assume_aligned(p,4,p)', '__builtin_expect(i)',
        '__builtin_expect_with_probability(i,1,-0.1)', '__builtin_expect_with_probability(i,1,2)',
        '__builtin_expect_with_probability(i,1,i)', '__builtin_expect_with_probability(i,1,(i++,0.5))',
    ]
    for i, expr in enumerate(invalid):
        inputs[f'bad{i}.c'] = f'void test(int *p,int i){{{expr};}}'.encode()
        cases.append((f'-c bad{i}.c -o /levels.o', 1))
    cases.append(('levels.o -run probe.c', 42))
    for name, data in inputs.items():
        (work/name).write_bytes(data)
        extra['/'+name] = work/name
    clang = [os.environ.get('CLANG','clang'), '-target','x86_64-unknown-linux-gnu',
             '-O0','-std=gnu11','-ffreestanding','-fPIC','-c']
    subprocess.run([*clang,'levels.c','-o','ref.o'], cwd=work, check=True)
    extra['/ref.o'] = work/'ref.o'
    cases.append(('ref.o -run probe.c', 42))
    if host:
        subprocess.run([host, '-c levels.c -o host.o'], cwd=work, check=True)
    results = suite['run_batch'](work, binary, extra, [cmd for cmd, _ in cases], memory=256)
    for (cmd, expected), (rc, log) in zip(cases, results):
        assert rc == expected, (cmd, rc, log[:500])
        if expected == 1:
            assert b'error:' in log, (cmd, log[:500])
    disk = suite['fat']['Fat32']((work/'disk.img').read_bytes(), long_names=True)
    obj = disk.read('/levels.o')
    assert obj == disk.read('/self.o') and b'__builtin_' not in obj
    assert instructions(obj) == instructions((work/'ref.o').read_bytes()) == [0,3,2,1,1,1]
    if host:
        assert obj == (work/'host.o').read_bytes()
    print('PASS', len(cases), 'cache and branch hint cases, Clang opcodes, libtcc and self-hosting')
    if newlib.is_file():
        print('PASS newlib doubly linked and hash list iterators')
    if ffmpeg.is_file():
        print('PASS original FFmpeg prefetch helpers')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir', type=Path, default=ROOT/'build/fasm2')
    parser.add_argument('--host', type=Path)
    args = parser.parse_args()
    with tempfile.TemporaryDirectory(prefix='k64-hints.', dir='/tmp') as temp:
        check(Path(temp), args.bin_dir.resolve(), args.host and args.host.resolve())
