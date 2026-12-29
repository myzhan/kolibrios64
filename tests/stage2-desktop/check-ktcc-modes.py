#!/usr/bin/env python3
"""Check GNU scalar machine modes and the AMD64 ABI in real KTCC guest binaries."""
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
typedef int small __attribute__((mode(QI)));
typedef unsigned int octet __attribute__((__mode__(__byte__)));
typedef int half __attribute__((mode(__HI__)));
typedef unsigned long whole __attribute__((__mode__(SI)));
typedef unsigned int addr __attribute__((mode(pointer)));
typedef signed int offset __attribute__((mode(__word__)));
typedef unsigned int wide __attribute__((mode(DI)));
typedef int signed64 __attribute__((__mode__(__DI__)));
typedef double single __attribute__((mode(SF)));
typedef float binary __attribute__((__mode__(DF)));
typedef float extended __attribute__((mode(__XF__)));
_Static_assert(__builtin_types_compatible_p(small,signed char), "signed byte");
_Static_assert(__builtin_types_compatible_p(octet,unsigned char), "unsigned byte");
_Static_assert(__builtin_types_compatible_p(half,short), "halfword");
_Static_assert(__builtin_types_compatible_p(whole,unsigned), "word");
_Static_assert(__builtin_types_compatible_p(wide,unsigned long), "LP64");
_Static_assert(__builtin_types_compatible_p(signed64,long), "DI rank");
_Static_assert(sizeof(addr)==sizeof(void*) && sizeof(offset)==8, "address");
_Static_assert(sizeof(single)==4 && sizeof(binary)==8 && sizeof(extended)==16, "float");
struct fields {
    unsigned first __attribute__((mode(QI))), second;
    signed short_part __attribute__((mode(HI)));
    unsigned large __attribute__((mode(DI)));
};
struct __attribute__((packed)) pair { octet tag; addr value; };
union unaligned {
    unsigned u2 __attribute__((mode(HI)));
    unsigned u4 __attribute__((mode(SI)));
    unsigned u8 __attribute__((mode(DI)));
    signed s2 __attribute__((mode(HI)));
    signed s4 __attribute__((mode(SI)));
    signed s8 __attribute__((mode(DI)));
} __attribute__((__packed__));
_Static_assert(sizeof(struct fields)==24, "mode does not leak to the next declarator");
_Static_assert(sizeof(struct pair)==9 && _Alignof(struct pair)==1, "packed prefix");
_Static_assert(sizeof(union unaligned)==8 && _Alignof(union unaligned)==1, "packed union");
__attribute__((mode(HI))) static unsigned a,b;
static int (small_var) __attribute__((mode(byte))), plain;
_Static_assert(sizeof(a)==2 && sizeof(b)==2, "common attributes");
_Static_assert(sizeof(small_var)==1 && sizeof(plain)==4, "suffix");
static int mode(int word,int byte) { return word+byte; }
wide combine(int x __attribute__((mode(HI))), unsigned y __attribute__((mode(QI))), addr p) {
    return p+(x+y);
}
extended promote(single x,binary y,extended z) { return x+y+z; }
int check(void) {
    unsigned char bytes[9]={0,254,255,255,255,120,86,52,146};
    const union unaligned *u=(const union unaligned *)(bytes+1);
    volatile int narrow __attribute__((mode(QI)))=-3;
    unsigned v __attribute__((mode(pointer)))=(addr)bytes;
    struct fields f={4,65541,-1,0x1020304050607080UL};
    half items[2]={-1,2};
    if (u->u2!=65534 || u->s2!=-2 || u->u4!=4294967294U || u->s4!=-2) return 1;
    if (u->u8!=0x92345678fffffffeUL || u->s8>=0 || (wide)u->s8!=u->u8) return 2;
    if ((void*)v!=bytes || sizeof(v)!=8 || narrow!=-3 || items[1]!=2) return 3;
    if (f.first!=4 || f.second!=65541 || f.short_part!=-1 || f.large!=0x1020304050607080UL) return 4;
    if (combine(-5,250,0x1234000000000000UL)!=0x12340000000000f5UL) return 5;
    if (promote(1.25f,2.75,3.0L)!=7.0L) return 6;
    return mode(17,25);
}
'''
MAIN = br'''
int check(void);
unsigned long combine(short,unsigned char,unsigned long);
long double promote(float,double,long double);
int main(void) {
    if (combine(-19,220,0x1234567800000000UL)!=0x12345678000000c9UL) return 7;
    if (promote(0.25f,1.75,40.0L)!=42.0L) return 8;
    return check();
}
'''
EMBED = br'''
#include <libtcc.h>
int main(void) {
    TCCState *s=tcc_new();
    if (!s || tcc_set_output_type(s,TCC_OUTPUT_MEMORY) ||
        tcc_compile_string(s,"typedef int s64 __attribute__((mode(DI)));"
            "s64 f(s64 x) {return x-0x100000000L;}") ||
        tcc_relocate(s,TCC_RELOCATE_AUTO)) return 1;
    long (*f)(long)=tcc_get_symbol(s,"f");
    int n=f?f(0x10000002aL):2;
    tcc_delete(s);
    return n;
}
'''
UNWIND = br'''
#include <stdlib.h>
#include "types.h"
typedef uaddr _Unwind_Ptr;
typedef uaddr _Unwind_Internal_Ptr;
typedef uaddr _uleb128_t;
typedef saddr _sleb128_t;
#define NO_BASE_OF_ENCODED_VALUE
#include "unwind-pe.h"
int main(void) {
    unsigned char data[9]={0,254,255,255,255,120,86,52,146};
    unsigned char leb[]={0xe5,0x8e,0x26};
    unsigned char *p=data+1;
    uaddr val;
    if (sizeof(uword)!=4 || sizeof(sword)!=4 || sizeof(uaddr)!=8 || sizeof(saddr)!=8) return 1;
    if (read_encoded_value_with_base(DW_EH_PE_udata2,0,p,&val)!=p+2 || val!=65534) return 2;
    if (read_encoded_value_with_base(DW_EH_PE_sdata2,0,p,&val)!=p+2 || val!=(uaddr)-2) return 3;
    if (read_encoded_value_with_base(DW_EH_PE_udata4,1,p,&val)!=p+4 || val!=4294967295UL) return 4;
    if (read_encoded_value_with_base(DW_EH_PE_sdata4,4,p,&val)!=p+4 || val!=2) return 5;
    if (read_encoded_value_with_base(DW_EH_PE_udata8,0,p,&val)!=p+8 || val!=0x92345678fffffffeUL) return 6;
    if (read_encoded_value_with_base(DW_EH_PE_sdata8,2,p,&val)!=p+8 || val!=0x9234567900000000UL) return 7;
    if (read_encoded_value_with_base(DW_EH_PE_uleb128,0,leb,&val)!=leb+3 || val!=624485) return 8;
    return 42;
}
'''


def check(work, binary, host):
    sdk = suite['SDK']
    files = suite['fixture_manifest'](suite['builder'], ROOT/'user/desktop-manifest.json')
    extra = {p: f for p, f in files.items() if p.startswith(sdk+'SOURCE')
             or p in (sdk+'BOOT.TXT', sdk+'LIB/LIBTCC.A')}
    clang = [os.environ.get('CLANG', 'clang'), '-target', 'x86_64-unknown-linux-gnu',
             '-std=gnu11', '-ffreestanding', '-O0', '-fPIC', '-x', 'c', '-c', '-', '-o', '-']
    inputs = {'modes.c': SOURCE, 'main.c': MAIN, 'embed.c': EMBED,
              'ref.o': subprocess.check_output(clang, input=SOURCE),
              'client.o': subprocess.check_output(clang, input=MAIN)}
    invalid = [
        'int x __attribute__((mode(TI)));', 'float x __attribute__((mode(V4SF)));',
        'int x __attribute__((mode(XF)));', 'double x __attribute__((mode(DI)));',
        'int *x __attribute__((mode(pointer)));', 'int x[3] __attribute__((mode(HI)));',
        'int f(void) __attribute__((mode(HI)));', 'int x __attribute__((mode(123)));',
        'int x __attribute__((mode(HI),__mode__(SI)));',
        'struct s { unsigned n __attribute__((mode(QI))):9; };',
    ]
    for i, decl in enumerate(invalid):
        inputs[f'bad{i}.c'] = decl.encode()
    cases = [
        ('ref.o -run main.c', 42), ('modes.c -run main.c', 42),
        ('-c modes.c -o /modes.o', 0), ('modes.o -run main.c', 42),
        ('-r modes.o client.o -o /combo.o', 0), ('combo.o -o /abi.bin', 0), ('!/abi.bin', 42),
        ('-Wl,--whole-archive -ltcc -run embed.c', 42),
        ('@'+sdk+'BOOT.TXT -o /self.bin', 0), ('!/self.bin -c modes.c -o /self.o', 0),
        ('self.o -run main.c', 42),
        *[(f'-c bad{i}.c -o /modes.o', 1) for i in range(len(invalid))],
        ('modes.o -run main.c', 42),
    ]
    # The full SDK can be absent from the sparse CI source checkout.
    time_h = suite['REFERENCE']/'source/win32/include/time.h'
    if time_h.is_file():
        decl = next(line for line in time_h.read_bytes().splitlines()
                    if b'typedef int _time64_t __attribute__' in line)
        inputs['clock.c'] = decl+br'''
int main(void) {
    volatile _time64_t start=-0x100000000L;
    return sizeof(start)==8 && start<0 && start+0x10000002aL==42 ? 42 : 1;
}
'''
        cases.append(('-run clock.c', 42))
    gcc = suite['REFERENCE'].resolve().parent.parent.parent/'contrib/sdk/sources/gcc_eh'
    if (gcc/'unwind-pe.h').is_file():
        types = (gcc/'unwind-dw2-fde.h').read_bytes()
        inputs['types.h'] = types[types.index(b'typedef          int  sword'):types.index(b'/* Terminology:')]
        inputs['unwind-pe.h'] = (gcc/'unwind-pe.h').read_bytes()
        inputs['dwarf.c'] = UNWIND
        cases.append(('-run dwarf.c', 42))
    for name, data in inputs.items():
        (work/name).write_bytes(data)
        extra['/'+name] = work/name
    if host:
        subprocess.run([host, '-c modes.c -o host.o'], cwd=work, check=True)
        extra['/host.o'] = work/'host.o'
        cases.append(('host.o -run main.c', 42))
    results = suite['run_batch'](work, binary, extra, [cmd for cmd, _ in cases], memory=256)
    for (cmd, expected), (rc, log) in zip(cases, results):
        assert rc == expected, (cmd, rc, log[:500])
        if expected == 1:
            assert b'error:' in log, (cmd, log[:500])
    disk = suite['fat']['Fat32']((work/'disk.img').read_bytes(), long_names=True)
    assert disk.read('/modes.o') == disk.read('/self.o')
    if host:
        assert disk.read('/modes.o') == (work/'host.o').read_bytes()
    print('PASS', len(cases), 'scalar mode cases including Clang ABI, libtcc and self-hosting')
    print('PASS', len(invalid), 'invalid modes rejected without replacing the output object')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir', type=Path, default=ROOT/'build/fasm2')
    parser.add_argument('--host', type=Path)
    args = parser.parse_args()
    with tempfile.TemporaryDirectory(prefix='k64-modes.', dir='/tmp') as temp:
        check(Path(temp), args.bin_dir.resolve(), args.host and args.host.resolve())
