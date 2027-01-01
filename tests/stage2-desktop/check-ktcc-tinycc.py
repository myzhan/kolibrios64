#!/usr/bin/env python3
"""Build the unmodified KolibriOS TinyCC driver, both x86 generators and ELF writer."""
import argparse
from pathlib import Path
import runpy
import struct
import tempfile

HERE = Path(__file__).resolve().parent
suite = runpy.run_path(str(HERE/'check-ktcc-upstream.py'))
ROOT, SDK = suite['ROOT'], suite['SDK']
BASE = SDK+'TINYCC/'
BUILD = SDK+'BUILD/'


def elf_text(data, bits, kind):
    # Inspect the target class, machine, entry point and actual x86 code.
    ident, filetype, machine = struct.unpack_from('<6s10xHH',data)
    assert (ident,filetype,machine) == (b'\x7fELF'+bytes((bits//32,1)),kind,62 if bits==64 else 3)
    if bits == 64:
        entry, _, offset = struct.unpack_from('<QQQ',data,24)
        size, count, names = struct.unpack_from('<HHH',data,58)
        form = '<IIQQQQIIQQ'
        if kind == 1:
            assert offset%8 == 0
    else:
        entry, _, offset = struct.unpack_from('<III',data,24)
        size, count, names = struct.unpack_from('<HHH',data,46)
        form = '<IIIIIIIIII'
    assert size == struct.calcsize(form)
    headers = [struct.unpack_from(form,data,offset+i*size) for i in range(count)]
    strings = headers[names][4]
    for header in headers:
        if data.startswith(b'.text\0',strings+header[0]):
            assert entry == header[3]
            return data[header[4]:header[4]+header[5]]
    raise AssertionError('No code section')


def check(work, bin_dir):
    files = suite['fixture_manifest'](suite['builder'], ROOT/'user/desktop-manifest.json')
    extra = {p: v for p,v in files.items() if p.startswith((BASE,SDK+'LIBMAKER/')) or p in
             (BUILD+'TINYCC.RSP',BUILD+'I386.RSP',BUILD+'LIBMAKER.RSP',SDK+'LIB/LIBC.A')}
    installed = {64: '/SYS/DEVELOP/TINYCC', 32: '/SYS/DEVELOP/TCC-I386'}
    for path in installed.values():
        extra[path] = files[path]
    imports = runpy.run_path(str(HERE/'check-ktcc-import.py'))
    extra['/import.c'] = HERE/'ktcc-import.c'
    for path in ('/LIB/BASE64.K64','/LIB/UNICODE.K64',imports['UNICODE_DEF']):
        extra[path] = files[path]
    for name, body in {
        'b.def': 'LIBRARY BASE64.K64\nEXPORTS\nencode_alias=base64_encode\nencode_ordinal @0 NONAME\nbase64_decode\n',
        'bad.def': 'LIBRARY BAD.K64\nEXPORTS\nmissing @256\n',
        'largeimp.c': r'''#include <stdio.h>
extern unsigned long utf8_count_codepoints(const char *);
static char bytes[5<<20];
int main(void) {
    bytes[sizeof(bytes)-1]=42;
    printf("large imports %lu %d\n",utf8_count_codepoints("hello"),bytes[sizeof(bytes)-1]);
    return 0;
}
''',
        'badhex.c': 'double value = 0x1p+;\n',
        'infinity.c': r'''#include <stdio.h>
#include <math.h>
#include <float.h>
static const float f = INFINITY;
static const double d = HUGE_VAL;
static const long double l = HUGE_VALL;
int main(void) {
    if (!(f>FLT_MAX && d>DBL_MAX && l>LDBL_MAX && HUGE_VALF==f)) return 1;
    if (sizeof(HUGE_VALF)!=4 || sizeof(HUGE_VAL)!=8 || sizeof(HUGE_VALL)!=16) return 2;
    union { float x; unsigned bits; } a;
    union { double x; unsigned long bits; } b;
    union { long double x; struct {unsigned long mant; unsigned short se;} raw; } c;
    a.x = 0X1.000001000000000001P+0f;
    b.x = 0x1.000000000000080001p0;
    c.x = LDBL_MAX;
    if (a.bits!=0x3f800001 || b.bits!=0x3ff0000000000001UL) return 3;
    if (c.raw.mant!=~0UL || c.raw.se!=0x7ffe) return 4;
    c.x = LDBL_TRUE_MIN;
    if (c.raw.mant!=1 || c.raw.se!=0) return 5;
    puts("positive infinity OK");
    return 0;
}
''',
        'legacy.c': r'''#include <stdio.h>
int explicit(void) { return 1; }
int main(void) {
    printf("width %d %d\n",(int)sizeof(implicit()),(int)sizeof(explicit()));
    return 0;
}
implicit() { return 1; }
''',
        'oldcall.c': r'''#include <stdio.h>
int main(void) {
    long v = old(0x10000002aL);
    printf("K&R %ld\n",v);
    return 0;
}
old(x) long x; { return x; }
''',
        'badint.c': 'void f(void) { __asm__ volatile("int $0x40"::"a"(5),"b"(100)); }\n',

        'input.h': '#define BASE 40\n',
        'answer.c': '#include "input.h"\nlong answer(long add) { return BASE + add; }\n',
        'main.c': r'''#include <stdio.h>
extern long answer(long);
static const char suffix[] = "ELF64";
int main(void) {
    long n = answer(2);
    printf("%s result %ld, long %d, pointer %d\n", suffix,n,(int)sizeof(long),(int)sizeof(void*));
    return n == 42 && sizeof(long) == 8 ? 0 : 1;
}
''',
        'large.c': r'''#include <stdio.h>
static char data[5*1024*1024];
static const char *label = "large";
int main(void) {
    data[sizeof(data)-1] = 37;
    printf("%s %d %d\n",label,data[0],data[sizeof(data)-1]);
    return 0;
}
''',
        'args.c': r'''#include <stdio.h>
int main(int n, char **v) {
    if(n!=3 || v[n]) return 1;
    printf("%s <%s> <%s>\n",v[0],v[1],v[2]);
    return 23;
}
''',
        'prefix.h': '#define BEFORE 38\n',
        'second.h': '#ifndef BEFORE\n#error wrong order\n#endif\n#define SUM (BEFORE + 4)\n',
        'inc.rsp': '; use both forced includes\r\n-include\r\n/prefix.h\r\n-include\r\n/second.h\r\n',
        'both.rsp': '@/inc.rsp\n/left.c\n/right.c\n',
        'long.rsp': 'x'*1100+'\n',
        'swap.c': r"""#include <stdio.h>
int main(void) {
    unsigned v = 0x1234cd89;
    unsigned swapped = __builtin_bswap32(v++);
    printf("%x %x\n",swapped,v);
    return 0;
}
""",
        'loop.rsp': '@/loop.rsp\n',
        'left.c': 'int left(void) { return SUM + __LINE__; }\n',
        'right.c': r'''#include <stdio.h>
#if !__KOLIBRIOS64__ || __STDC_HOSTED__ || defined(__unix__) || defined(unix) || defined(__linux__)
#error wrong target
#endif
int left(void);
int main(void) { printf("forced %d %d\n",left(),SUM); }
''',
        'abi.c': r'''#include <stdio.h>
#include <time.h>
#include <sys/gui.h>
_Static_assert(sizeof(ksys_ipc_buffer)==8, "IPC header size");
_Static_assert(sizeof(void*)==8, "LP64");
int main(void) {
    struct tm tm = {0};
    char date[32];
    tm.tm_year = 126;
    tm.tm_mday = 1;
    strftime(date,sizeof date,"%Y-%m-%d",&tm);
    printf("ABI %d %d %s\n",(int)sizeof(ksys_ipc_buffer),(int)__alignof__(ksys_ipc_buffer),date);
    return 0;
}
''',
        'fail.c': '_Static_assert(sizeof(long)==4, "wrong ABI");\n',
        'missing.c': 'extern int missing(void); int main(void) {return missing();}\n',
        'width.c': 'int width(void) {return sizeof(long)+sizeof(void *);}\n',
        'bad.c': 'int broken(void) { return unknown_name; }\n',
        'native.s': '.text\n.globl _start\n_start:\n syscall\n ret\n',
        'start.s': '.text\n.globl _start\n_start:\n mov $42,%eax\n ret\n',
    }.items():
        source = work/name
        source.write_text(body)
        extra['/'+name] = source

    cmds = []
    def add(command, marker=b'', status=0):
        cmds.append((command,marker,status))

    for name,driver,arch in [('tinycc','cc64','x86-64'),('i386','cc32','i386')]:
        tool = installed[int(driver[-2:])].lower()
        add('!'+tool+' -v', b'0.9.26 ('+arch.encode())
        add(f'!{tool} -c /width.c -o /pre{driver}.o')
        add(f'@{BUILD.lower()}{name}.rsp -MD -o /{driver}')
        add(f'!/{driver} -v', b'0.9.26 ('+arch.encode())
        add(f'!/{driver} -c /width.c -o /{driver}.o')
        add(f'!/{driver} -c /start.s -o /{driver}asm.o')
        add(f'!/{driver} -nostdlib -static /{driver}asm.o -o /{driver}.elf')
    add('!/sys/develop/tinycc /main.c /answer.c -o /fromsdk')
    add('!/fromsdk', b'ELF64 result 42, long 8, pointer 8')
    add('!/cc64 -c /native.s -o /native.o')
    add('!/cc64 -E /answer.c -o /answer.i')
    add('!/cc64 -c -MD -bench /answer.c -o /answer.o', b'lines/s')
    add('!/cc64 -c /main.c -o /main.o')
    add('/main.o /answer.o -o /test.bin')
    add('!/test.bin', b'ELF64 result 42, long 8, pointer 8')
    add('!/cc64 -r /main.o /answer.o -o /both.o')
    add('/both.o -o /merged.bin')
    add('!/merged.bin', b'ELF64 result 42, long 8, pointer 8')
    add('!/cc64 -c /bad.c -o /bad.o', b'unknown_name', 1)
    add('!/cc64 /main.c /answer.c -MD -o /direct.bin')
    add('!/direct.bin', b'ELF64 result 42, long 8, pointer 8')
    add('!/cc64 /missing.c -o /direct.bin', b"undefined symbol 'missing'", 1)
    add('!/direct.bin', b'ELF64 result 42, long 8, pointer 8')
    add('!/cc64 /main.c /answer.c -o /./MAIN.C', b'output would replace input', 1)
    add('!/cc64 /large.c -o /large.bin')
    add('!/large.bin', b'large 0 37')
    add('!/cc64 -run /args.c "hi you" ""', b'/args.c <hi you> <>', 23)
    add('!/cc64 -o /direct.bin -run /args.c', b'-run cannot be combined', 1)
    add('!/cc64 -run /bad.c', b'unknown_name', 1)
    add('!/cc64 -run /args.c @missing -include', b'/args.c <@missing> <-include>', 23)
    add('!/cc64 @/both.rsp -MD -o /forced.bin')
    add('!/forced.bin', b'forced 43 42')
    add('!/cc64 @/inc.rsp -E /left.c -o /forced.i')
    add('!/cc64 -include', b'missing argument to -include', 1)
    add('!/cc64 @/long.rsp', b'response line too long', 1)
    add('!/cc64 -run /swap.c', b'89cd3412 1234cd8a')
    add('!/cc64 @/loop.rsp', b'recursively include', 1)
    add('!/cc64 -c /fail.c -o /fail.o', b'', 1)
    for compiler in ('','!/cc64 '):
        add(compiler+'-run /abi.c', b'ABI 8 8 2026-01-01')
    add('!/cc64 -c /badhex.c -o /badhex.o', b'invalid hexadecimal floating constant', 1)
    add('!/cc64 -Werror -run /infinity.c', b'positive infinity OK')
    add('!/cc64 -w -fimplicit-long -run /legacy.c', b'width 8 4')
    add('!/cc64 -w -fimplicit-long -fno-implicit-long -run /legacy.c', b'width 4 4')
    add('!/cc64 -w -fimplicit-long -run /oldcall.c', b'K&R 4294967338')
    add('!/cc64 -c /badint.c -o /badint.o', b'unsupported int 0x40 service', 1)
    udef = imports['UNICODE_DEF'].lower()
    add(f'!/cc64 /import.c /b.def {udef} -MD -o /import.bin')
    add('!/import.bin', b'KTCC imports OK')
    add(f'!/cc64 /largeimp.c {udef} -o /largeimp.bin')
    add('!/largeimp.bin', b'large imports 5 42')
    add(f'!/cc64 {udef} -run /largeimp.c', b'large imports 5 42')
    add('!/cc64 /bad.def /main.c -o /import.bin', b'invalid definition file', 1)
    add('!/import.bin', b'KTCC imports OK')
    root = BASE.lower()
    build = f'-DONE_SOURCE -I{root}k64 -I{root} -c {root}k64/driver.c'
    for driver, obj, binary in [('cc64','self','second'),('second','again','third')]:
        add(f'!/{driver} {build} -o /{obj}.o')
        # No installed KTCC command between the first build and generation 3.
        add(f'!/{driver} @{BUILD.lower()}tinycc.rsp -o /{binary}')
        add(f'!/{binary} -v', b'0.9.26 (x86-64')
        add(f'!/{binary} -c /answer.c -o /{binary}.o')
    add('!/third -c /main.c -o /thirdmain.o')
    add(f'!/third @{BUILD.lower()}libmaker.rsp -o /maker')
    add('!/maker rcs /libanswer.a /third.o')
    add('!/third /thirdmain.o -L/ -lanswer -o /final.bin')
    add('!/final.bin', b'ELF64 result 42, long 8, pointer 8')
    for name, arg, message in [('ex1','',b'Hello World'),('ex3',' 12',b'fib(12) = 144'),
                               ('ex5','',b'Hello World')]:
        path = SDK+'EXAMPLES/'+name.upper()+'.C'
        extra[path] = files[path]
        assert Path(files[path]).read_bytes() == (suite['REFERENCE']/'source/examples'/(name+'.c')).read_bytes()
        add(f'!/third -c {path.lower()} -o /{name}.o')
        add(f'!/third /{name}.o -o /{name}.bin')
        add(f'!/{name}.bin{arg}',message)
    results = suite['run_batch'](work, bin_dir, extra, [cmd for cmd,_,_ in cmds],memory=384)
    for (cmd, marker, status), (code, log) in zip(cmds,results,strict=True):
        assert code == status and marker in log, (cmd,code,log[-500:])
    fs = suite['fat']['Fat32']((work/'disk.img').read_bytes(), long_names=True)
    imports['check_imports'](fs.read('/import.bin'),'/LIB/BASE64.K64')
    assert b'/b.def' in fs.read('/import.d') and udef.encode() in fs.read('/import.d')
    header, _, flags, libraries, patches = struct.unpack_from('<IIQII',fs.read('/largeimp.bin'),8)
    assert (header,flags,libraries,patches)==(48,7,1,1)
    print('PASS K&R result width, legacy interrupt diagnostics, compact and segmented K64 imports')
    for bits in (64,32):
        stem = f'/cc{bits}'
        assert fs.read(stem).startswith(b'K64APP01')
        assert fs.read('/precc'+str(bits)+'.o') == fs.read(stem+'.o')
        print('PASS installed and rebuilt TinyCC produce identical ELF'+str(bits)+' objects')
        deps = fs.read(stem+'.d').upper().split()
        for name in ('TCC.C','LIBTCC.C','TCCGEN.C','TCCPP.C','TCCELF.C','TCCASM.C','I386-ASM.C',
                     'X86_64-GEN.C' if bits==64 else 'I386-GEN.C'):
            assert (BASE+name).encode() in deps, name
        assert b'\xb8'+struct.pack('<I',bits//4) in elf_text(fs.read(stem+'.o'),bits,1)
        for suffix,kind in [('asm.o',1),('.elf',2)]:
            assert elf_text(fs.read(stem+suffix),bits,kind) == bytes.fromhex('b82a000000c3')
    print('PASS both original TinyCC generators, ELF32/64 objects and static ELF entry points')
    assert elf_text(fs.read('/native.o'),64,1) == bytes.fromhex('0f05c3')
    assert b'return 40 + add;' in fs.read('/answer.i')
    assert b'38 + 4' in fs.read('/forced.i')
    deps = fs.read('/forced.d')
    for name in (b'/left.c',b'/right.c',b'/prefix.h',b'/second.h'):
        assert name in deps, (name,deps)
    print('PASS nested response files, forced include order, argument boundaries, IPC ABI and libc time')
    assert b'/input.h' in fs.read('/answer.d')
    assert fs.read('/test.bin') == fs.read('/merged.bin')
    print('PASS preprocess, -MD, direct and partial linking, native 64-bit execution and diagnostics')
    print('PASS original ex1, ex3 and ex5 built by the third compiler and linked for K64')
    assert fs.read('/direct.bin').startswith(b'K64APP01')
    assert fs.read('/main.c') == (work/'main.c').read_bytes()
    assert b'/input.h' in fs.read('/direct.d')
    assert not any(e.name.upper().endswith('.TMP') for e in fs.readdir('/'))
    large = fs.read('/large.bin')
    assert large.startswith(b'K64APP01') and len(large) < 2**21
    assert struct.unpack_from('<I',large,8)[0] == 48
    assert struct.unpack_from('<I',large,44)[0] >= 5*1024*1024
    print('PASS direct executable link, native -run, large BSS, error recovery and rebuilt LibMaker')
    assert fs.read('/answer.o') == fs.read('/second.o') == fs.read('/third.o')
    assert fs.read('/self.o') == fs.read('/again.o')
    assert fs.read('/second') == fs.read('/third')
    print('PASS three generations, identical last two compiler images,',len(fs.read('/third')),'bytes')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir',type=Path,default=ROOT/'build/fasm2')
    with tempfile.TemporaryDirectory(prefix='k64-tinycc.') as tmp:
        check(Path(tmp),parser.parse_args().bin_dir.resolve())
