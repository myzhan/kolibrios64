#!/usr/bin/env python3
"""Compare KTCC and Clang integer builtins on baseline x86-64 without POPCNT."""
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
symbols = runpy.run_path(str(HERE/'check-ktcc-options.py'))['symbols']

CALC = b'''
typedef unsigned long long U;
void calc(U x, U *r) {
    unsigned y = (unsigned)x;
    r[0] = __builtin_bswap16(x);
    r[1] = __builtin_bswap32(x);
    r[2] = __builtin_bswap64(x);
    r[3] = y ? __builtin_clz(x) : 32;
    r[4] = x ? __builtin_clzl(x) : 64;
    r[5] = x ? __builtin_clzll(x) : 64;
    r[6] = y ? __builtin_ctz(x) : 32;
    r[7] = x ? __builtin_ctzl(x) : 64;
    r[8] = x ? __builtin_ctzll(x) : 64;
    r[9] = __builtin_ffs(x);
    r[10] = __builtin_ffsl(x);
    r[11] = __builtin_ffsll(x);
    r[12] = __builtin_popcount(x);
    r[13] = __builtin_popcountl(x);
    r[14] = __builtin_popcountll(x);
    r[15] = __builtin_parity(x);
    r[16] = __builtin_parityl(x);
    r[17] = __builtin_parityll(x);
    r[18] = __builtin_popcountll((signed char)x);
    r[19] = __builtin_bswap64((unsigned)x);
    r[20] = __builtin_bswap64((int)x);
    r[21] = x + __builtin_popcountll(x) * __builtin_ffs(y) + __builtin_parityll(~x);
    r[22] = __builtin_bswap64(__builtin_bswap32(x));
    struct { unsigned a:4, b:12; } bits;
    bits.a=3;
    bits.b=x;
    r[23] = __builtin_popcount(bits.b);
}
'''
COMPARE = b'''
typedef unsigned long long U;
void calc(U, U *);
void reference(U, U *);
static int check(U x) {
    U a[24], b[24];
    calc(x,a);
    reference(x,b);
    for (int i=0;i<24;++i)
        if (a[i]!=b[i]) return 60+i;
    return 0;
}
int main(void) {
    U x=0;
    int rc=check(x);
    if (rc) return rc;
    for (int i=0;i<64;++i) {
        U one=1ULL<<i;
        if ((rc=check(one)) || (rc=check(~one))) return rc;
    }
    for (int j=0;j<512;++j) {
        x = x*6364136223846793005ULL + 1442695040888963407ULL;
        if ((rc=check(x))) return rc;
    }
    return 42;
}
'''
CONSTANT = b'''
enum { N=__builtin_popcountll(-1), HIGH=__builtin_ffsll(1ULL<<63) };
static int ok[(N==64 && HIGH==64 && __builtin_clzl(1)==63 &&
               __builtin_ctzl(1UL<<43)==43 && __builtin_ffs(0)==0 &&
               __builtin_clz(1)==31 && __builtin_parityl(7)==1) ? 1 : -1];
static unsigned long swapped=__builtin_bswap64(0x0123456789abcdefULL);
static unsigned short half=__builtin_bswap16(0x123456);
static unsigned word=__builtin_bswap32(0x12345678);
static volatile unsigned long x=0;
static unsigned long counter;
static unsigned long next(void) { ++counter; return 0x8000000000000001UL; }
int main(void) {
    if (sizeof(ok)!=4 || swapped!=0xefcdab8967452301UL ||
        half!=0x5634 || word!=0x78563412U) return 2;
    if (sizeof(__builtin_bswap16(next()))!=2 || sizeof(__builtin_popcountll(x))!=4 ||
        sizeof(__builtin_bswap64(0))!=8 || !__builtin_constant_p(__builtin_parity(3)) ||
        __builtin_constant_p(__builtin_ctzl(next())) || counter) return 3;
    if (__builtin_popcountl(next())!=2 || counter!=1) return 4;
    if (__builtin_clzll(x)!=64 || __builtin_ctz(x)!=32 ||
        __builtin_ctzll(0)!=64 || __builtin_clz(0)!=32) return 5;
    if (__builtin_ffsll(++x)!=1 || x!=1 || __builtin_ffsll(x++)!=1 || x!=2) return 6;
    if (__builtin_bswap32(128)<1 || __builtin_popcountll(~0U)!=32) return 7;
    signed char b=-1;
    if (__builtin_popcountll(b)!=64 || __builtin_popcount(b)!=32) return 8;
    return 42;
}
'''
EMBED = br'''
#include <libtcc.h>
int main(void) {
    TCCState *s=tcc_new();
    if (!s || tcc_set_output_type(s,TCC_OUTPUT_MEMORY) ||
        tcc_compile_string(s,"int bits(unsigned long x){ return __builtin_ctzl(x)"
                             "+__builtin_popcountll(x); }") ||
        tcc_relocate(s,TCC_RELOCATE_AUTO)) return 1;
    int (*f)(unsigned long)=tcc_get_symbol(s,"bits");
    int result=f ? f(3UL<<40) : 2;
    tcc_delete(s);
    return result;
}
'''


def without_popcnt(work, obj):
    # K64's own physical allocator uses POPCNT at boot. Run the exact
    # freestanding calc code from the guest object under UEFI separately.
    offset, = struct.unpack_from('<Q', obj, 40)
    sections = list(struct.iter_unpack('<IIQQQQIIQQ', obj[offset:]))
    _, index, start, size = symbols(obj)['calc']
    text = sections[index]
    assert text[2] & 4 and start + size <= text[5] and size
    assert not any(s[1] in (4, 9) and s[7] == index for s in sections)
    (work/'calc.bin').write_bytes(obj[text[4]+start:text[4]+start+size])
    (work/'probe.asm').write_text('''
format pe64 efi
entry start
section '.text' code readable executable
start:
        cli
        mov eax,1
        cpuid
        bt ecx,23
        jc failed
        and rsp,-16
        sub rsp,24*8
        mov rdi,0x8000000000000007
        mov rsi,rsp
        call calc
        mov rax,0x0700000000000080
        cmp [rsp+2*8],rax
        jne failed
        cmp qword [rsp+3*8],29
        jne failed
        cmp qword [rsp+12*8],3
        jne failed
        cmp qword [rsp+14*8],4
        jne failed
        cmp qword [rsp+15*8],1
        jne failed
        cmp qword [rsp+17*8],0
        jne failed
        mov al,33
        jmp finish
failed:
        mov al,34
finish:
        ; isa-debug-exit is asynchronous. Report exactly one result.
        out 0xf4,al
.wait:
        hlt
        jmp .wait
calc:
        file 'calc.bin'
''')
    fork = Path(os.environ.get('FASM2_DIR', ROOT.parent/'fasm2')).resolve()
    assembler = os.environ.get('FASMG', fork/'build/fasm2-bootstrap/fasmg-macos-x64')
    esp = work/'probe'
    boot = esp/'EFI/BOOT'
    boot.mkdir(parents=True)
    subprocess.run([assembler, "-iInclude 'fasm2.inc'", 'probe.asm', boot/'BOOTX64.EFI'],
                   env=dict(os.environ, INCLUDE=str(fork/'include')), cwd=work, check=True)
    vm = subprocess.run(['qemu-system-x86_64', '-accel', 'tcg', '-cpu', 'qemu64,-popcnt',
                         '-m', '128', '-bios', ROOT/'OVMF.fd', '-drive', f'format=raw,file=fat:rw:{esp}',
                         '-device', 'isa-debug-exit,iobase=0xf4,iosize=4', '-display', 'none',
                         '-serial', 'none', '-monitor', 'none', '-nic', 'none', '-no-reboot'],
                        timeout=30)
    assert vm.returncode == 67, vm.returncode
    print('PASS guest calc machine code in a UEFI fixture with POPCNT disabled')


def check(work, binary, host):
    files = suite['fixture_manifest'](suite['builder'], ROOT/'user/desktop-manifest.json')
    sdk = suite['SDK']
    extra = {p: f for p, f in files.items() if p.startswith(sdk+'SOURCE')
             or p in (sdk+'BOOT.TXT', sdk+'LIB/LIBTCC.A')}
    clang = subprocess.check_output([
        os.environ.get('CLANG', 'clang'), '-target', 'x86_64-unknown-linux-gnu',
        '-O1', '-ffreestanding', '-mno-popcnt', '-fPIC', '-Dcalc=reference',
        '-x', 'c', '-c', '-', '-o', '-'], input=CALC)
    inputs = {'bits.c': CALC, 'main.c': COMPARE, 'ref.o': clang, 'embed.c': EMBED,
              'const.c': CONSTANT, 'raw.c': CONSTANT.replace(b'main(void)', b'_start(char *p)')}
    invalid = [
        'int f(void){return __builtin_ctz();}',
        'int f(void){return __builtin_bswap64(1, 2);}',
        'int f(int *p){return __builtin_popcount(p);}',
        'int f(void){return __builtin_parityll(0.5);}',
        'void g(void); int f(void){return __builtin_clz(g());}',
        'struct S {int a;}; int f(struct S s){return __builtin_ffs(s);}',
        'int n; int a=__builtin_clz(n);',
    ]
    inputs.update((f'bad{i}.c', data.encode()) for i, data in enumerate(invalid))
    for name, data in inputs.items():
        (work/name).write_bytes(data)
        extra['/'+name] = work/name
    cases = [
        ('-run const.c', 42), ('-nostdlib raw.c -o /raw.bin', 0), ('!/raw.bin', 42),
        ('-c bits.c -o /bits.o', 0), ('-r bits.o ref.o -o /both.o', 0),
        ('both.o -run main.c', 42), ('-Wl,--whole-archive -ltcc -run embed.c', 42),
        ('@'+sdk+'BOOT.TXT -o /self.bin', 0), ('!/self.bin -run const.c', 42),
        ('!/self.bin -c bits.c -o /self.o', 0), ('self.o ref.o -run main.c', 42),
        *[(f'-c bad{i}.c -o /bits.o', 1) for i in range(len(invalid))],
        ('bits.o ref.o -run main.c', 42),
    ]
    if host:
        subprocess.run([host, '-c bits.c -o host.o'], cwd=work, check=True)
        extra['/host.o'] = work/'host.o'
        cases.append(('host.o ref.o -run main.c', 42))
    results = suite['run_batch'](work, binary, extra, [cmd for cmd, _ in cases], memory=256)
    for (command, expected), (rc, log) in zip(cases, results):
        assert rc == expected, (command, rc, log[:500])
        if expected == 1:
            assert b'error:' in log, (command, log[:500])
    disk = suite['fat']['Fat32']((work/'disk.img').read_bytes(), long_names=True)
    assert disk.read('/bits.o') == disk.read('/self.o')
    if host:
        assert disk.read('/bits.o') == (work/'host.o').read_bytes()
    print('PASS 18 integer builtins, 641 inputs x 24 Clang comparisons')
    print('PASS folding, LP64, single evaluation, -nostdlib, -r, libtcc, self-hosted compiler')
    print('PASS', len(invalid), 'invalid calls and initializers rejected without replacing output')
    without_popcnt(work, disk.read('/bits.o'))


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir', type=Path, default=ROOT/'build/fasm2')
    parser.add_argument('--host', type=Path, help='also compare a --host-only compiler')
    args = parser.parse_args()
    with tempfile.TemporaryDirectory(prefix='k64-bits.', dir='/tmp') as temp:
        check(Path(temp), args.bin_dir.resolve(), args.host and args.host.resolve())
