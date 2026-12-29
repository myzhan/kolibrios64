#!/usr/bin/env python3
"""Check GNU x86 CPU dispatch in KTCC with two guests and an independent Clang probe."""
import argparse
import os
from pathlib import Path
import runpy
import subprocess
import tempfile

HERE = Path(__file__).resolve().parent
suite = runpy.run_path(str(HERE/'check-ktcc-upstream.py'))
ROOT = suite['ROOT']

# Each reference word is obtained at runtime by Clang inline asm.
FEATURES = {
    'd1': {15:'cmov', 23:'mmx', 24:'fxsr', 25:'sse', 26:'sse2'},
    'c1': {0:'sse3', 1:'pclmul', 9:'ssse3', 13:'cmpxchg16b', 19:'sse4.1',
           20:'sse4.2', 22:'movbe', 23:'popcnt', 25:'aes', 30:'rdrnd'},
    'b7': {3:'bmi', 8:'bmi2', 11:'rtm', 18:'rdseed', 19:'adx',
           23:'clflushopt', 24:'clwb', 29:'sha'},
    'c7': {22:'rdpid'},
    'ce': {0:'lahf_lm', 5:'lzcnt', 6:'sse4a', 8:'prfchw', 21:'tbm'},
    'de': {30:'3dnowp', 31:'3dnow'},
}

CPU = br'''
#define HAS(name) __builtin_cpu_supports(name)
#define IS(name) __builtin_cpu_is(name)
_Static_assert(sizeof(HAS("mmx"))==sizeof(int), "integer result");
_Static_assert(__builtin_types_compatible_p(__typeof__(__builtin_cpu_init()),void), "void init");
_Static_assert(!__builtin_constant_p(HAS("sse2")), "runtime query");
int probe(unsigned *out, int x) {
    int before=HAS(("sse" "2"));
    __builtin_cpu_init();
    __builtin_cpu_init();
    if (!before || !HAS("sse2") || !HAS("x86-64") || !HAS("mmx")) return 1;
    if (HAS("avx") || HAS("avx2") || HAS("avx512f") || HAS("fma") ||
        HAS("xsave") || HAS("x86-64-v3") || HAS("x86-64-v4")) return 2;
    if ((x==7)+HAS("mmx")+HAS("sse2")!=3) return 3;
    if ((x==8)+HAS("sse2")!=1) return 4;
    if ((0x1234567800000000UL+x)*2+HAS("mmx")!=0x2468acf00000000fUL) return 5;
    out[0]=IS("amd");
    out[1]=IS("intel");
    out[2]=HAS("x86-64-v2");
''' + b''.join(f'    out[{i}]=HAS("{name}");\n'.encode()
               for i, name in enumerate((n for reg in FEATURES.values() for n in reg.values()), 3)) + br'''
    return 0;
}
'''

REFERENCE = br'''
typedef struct { unsigned a,b,c,d; } Cpu;
static Cpu query(unsigned leaf) {
    Cpu r;
    __asm__ volatile("cpuid" : "=a"(r.a),"=b"(r.b),"=c"(r.c),"=d"(r.d) : "a"(leaf),"c"(0));
    return r;
}
int probe(unsigned *,int);
int reference(int intel) {
    unsigned out[64];
    Cpu one=query(1);
    unsigned d1=one.d,c1=one.c,ce=0,de=0,b7=0,c7=0;
    if (query(0).a>=7) {
        Cpu seven=query(7);
        b7=seven.b; c7=seven.c;
    }
    if (query(0x80000000U).a>=0x80000001U) {
        Cpu ext=query(0x80000001U);
        ce=ext.c; de=ext.d;
    }
    /* Check the callee saved all 64 bits of RBX across CPUID. */
    register unsigned long sentinel __asm__("rbx")=0x76543210abcdef00UL;
    __asm__ volatile("" : "+r"(sentinel));
    int rc=probe(out,7);
    __asm__ volatile("" : "+r"(sentinel));
    if (sentinel!=0x76543210abcdef00UL) return 6;
    if (rc) return rc;
    if (out[0]!=!intel || out[1]!=intel) return 7;
    if (intel && (!(c1 & (1U<<28)) || !(b7 & (1U<<5)))) return 8;
    if (!intel && query(0).a>=7) return 9;
    if (out[2]!=!!((ce & 1) && (c1 & 0x982201)==0x982201)) return 10;
''' + b''.join(f'    if (out[{i}]!=(({reg} >> {bit}) & 1)) return {i+8};\n'.encode()
               for i, (reg, bit) in enumerate(((reg, bit) for reg in FEATURES for bit in FEATURES[reg]), 3)) + br'''
    return 42;
}
'''

MAIN = br'''
int reference(int);
static int ready;
__attribute__((constructor)) static void prepare(void) {
    __builtin_cpu_init();
    ready=__builtin_cpu_supports("sse2");
}
int main(int argc, char **argv) {
    if (!ready) return 43;
    return reference(argc>1 && argv[1][0]=='i');
}
'''
RAW = CPU + br'''
int _start(char *args) {
    unsigned bits[64];
    if (probe(bits,7)) return 1;
    return bits[0]+bits[1]==1 ? 42 : 2;
}
'''
EMBED = br'''
#include <libtcc.h>
int main(void) {
    TCCState *s=tcc_new();
    if (!s || tcc_set_output_type(s,TCC_OUTPUT_MEMORY) ||
        tcc_compile_string(s,"int choose(void){__builtin_cpu_init();"
                             "return __builtin_cpu_supports(\"sse2\") && "
                             "!__builtin_cpu_supports(\"avx2\") && "
                             "__builtin_cpu_is(\"amd\") ? 42:0;}") ||
        tcc_relocate(s,TCC_RELOCATE_AUTO)) return 1;
    int (*choose)(void)=tcc_get_symbol(s,"choose");
    int result=choose?choose():2;
    tcc_delete(s);
    return result;
}
'''


def freetype():
    path = suite['REFERENCE'].resolve().parents[2]/'contrib/sdk/samples/freetype/txview/pxdraw/context.c'
    if not path.is_file():
        return None
    source = path.read_bytes()
    dispatch = source[source.index(b'__builtin_cpu_init'):source.index(b'return ctx;')]
    return br'''
typedef int (*draw_t)(void);
typedef struct { draw_t px_rect_simd,px_glyph; } ctx_t;
static int px_rect_xmm(void){return 20;}
static int px_rect_mmx(void){return 10;}
static int px_rect_alu(void){return 2;}
static int px_glyph_sse(void){return 22;}
static int px_glyph_alu(void){return 5;}
int main(void) {
    ctx_t state;
    ctx_t *ctx=&state;
''' + dispatch + br'''
    return ctx->px_rect_simd()+ctx->px_glyph();
}
'''


def check(work, binary, host):
    files = suite['fixture_manifest'](suite['builder'], ROOT/'user/desktop-manifest.json')
    sdk = suite['SDK']
    extra = {p: f for p, f in files.items() if p.startswith(sdk+'SOURCE')
             or p in (sdk+'BOOT.TXT', sdk+'LIB/LIBTCC.A')}
    clang = [os.environ.get('CLANG', 'clang'), '-target', 'x86_64-unknown-linux-gnu',
             '-O1', '-std=gnu11', '-ffreestanding', '-fPIC', '-x', 'c', '-c', '-', '-o', '-']
    inputs = {'cpu.c': CPU, 'ref.o': subprocess.check_output(clang, input=REFERENCE),
              'main.c': MAIN, 'raw.c': RAW, 'embed.c': EMBED}
    invalid = [
        'int f(void){return __builtin_cpu_supports("unknown");}',
        'int f(void){return __builtin_cpu_is("made_up");}',
        'int f(char *p){return __builtin_cpu_supports(p);}',
        'int f(void){return __builtin_cpu_supports("sse2\\0other");}',
        'int f(void){return __builtin_cpu_supports("sse2",1);}',
        'int f(void){return __builtin_cpu_supports();}',
        'void f(void){__builtin_cpu_init(1);}',
        'int g=__builtin_cpu_supports("sse2");',
    ]
    inputs.update((f'bad{i}.c', data.encode()) for i, data in enumerate(invalid))
    original = freetype()
    if original:
        inputs['ft.c'] = original
    for name, data in inputs.items():
        (work/name).write_bytes(data)
        extra['/'+name] = work/name
    cases = [
        ('-Werror -c cpu.c -o /cpu.o', 0), ('cpu.o ref.o -run main.c', 42),
        ('-nostdlib raw.c -o /raw.bin', 0), ('!/raw.bin', 42),
        ('-r cpu.o ref.o -o /both.o', 0), ('both.o main.c -static -o /check.bin', 0),
        ('!/check.bin', 42), ('-Wl,--whole-archive -ltcc -run embed.c', 42),
        ('@'+sdk+'BOOT.TXT -o /self.bin', 0), ('!/self.bin -c cpu.c -o /self.o', 0),
        ('self.o ref.o -run main.c', 42),
        *[(f'-c bad{i}.c -o /cpu.o', 1) for i in range(len(invalid))],
        ('cpu.o ref.o -run main.c', 42),
    ]
    if original:
        cases.append(('-Werror -run ft.c', 42))
    if host:
        subprocess.run([host, '-c cpu.c -o host.o'], cwd=work, check=True)
        extra['/host.o'] = work/'host.o'
        cases.append(('host.o ref.o -run main.c', 42))
    results = suite['run_batch'](work, binary, extra, [cmd for cmd, _ in cases],
                                 cpu='qemu64,+popcnt,vendor=AuthenticAMD,level=5', memory=256)
    for (cmd, expected), (rc, log) in zip(cases, results):
        assert rc == expected, (cmd, rc, log[:500])
        if expected == 1:
            assert b'error:' in log, (cmd, log[:500])
    disk = suite['fat']['Fat32']((work/'disk.img').read_bytes(), long_names=True)
    obj = disk.read('/cpu.o')
    assert obj == disk.read('/self.o') and b'__cpu_model' not in obj
    if host:
        assert obj == (work/'host.o').read_bytes()
    print('PASS', len(cases), 'GNU CPU query cases on AMD, limited basic leaves, libtcc and self-hosting')
    if original:
        print('PASS original FreeType rectangle and glyph dispatch')
    # Reuse the exact application and object on a second CPU. Its CPUID
    # offers AVX2, but the current K64 task switch cannot preserve YMM.
    second = work/'intel'
    second.mkdir()
    copy = {'/ref.o': work/'ref.o', '/main.c': work/'main.c'}
    for name in ('check.bin', 'cpu.o', 'raw.bin'):
        (second/name).write_bytes(disk.read('/'+name))
        copy['/'+name] = second/name
    commands = ['!/check.bin intel', '!/raw.bin', 'cpu.o ref.o -run main.c intel']
    results = suite['run_batch'](second, binary, copy, commands, cpu='max,vendor=GenuineIntel', memory=256)
    for cmd, (rc, log) in zip(commands, results):
        assert rc == 42, (cmd, rc, log[:500])
    print('PASS Intel cross-boot, CPUID and K64 SIMD context checks on guest-generated binaries')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir', type=Path, default=ROOT/'build/fasm2')
    parser.add_argument('--host', type=Path)
    args = parser.parse_args()
    with tempfile.TemporaryDirectory(prefix='k64-cpu.', dir='/tmp') as temp:
        check(Path(temp), args.bin_dir.resolve(), args.host and args.host.resolve())
