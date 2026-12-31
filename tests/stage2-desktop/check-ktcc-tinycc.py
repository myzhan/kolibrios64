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
    for name, body in {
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
        'missing.c': 'extern int missing(void); int main(void) {return missing();}\n',
        'width.c': 'int width(void) {return sizeof(long)+sizeof(void *);}\n',
        'bad.c': 'int broken(void) { return unknown_name; }\n',
        'start.s': '.text\n.globl _start\n_start:\n mov $42,%eax\n ret\n',
    }.items():
        source = work/name
        source.write_text(body)
        extra['/'+name] = source

    cmds = []
    def add(command, marker=b'', status=0):
        cmds.append((command,marker,status))

    for name,driver,arch in [('tinycc','cc64','x86-64'),('i386','cc32','i386')]:
        add(f'@{BUILD.lower()}{name}.rsp -MD -o /{driver}')
        add(f'!/{driver} -v', b'0.9.26 ('+arch.encode())
        add(f'!/{driver} -c /width.c -o /{driver}.o')
        add(f'!/{driver} -c /start.s -o /{driver}asm.o')
        add(f'!/{driver} -nostdlib -static /{driver}asm.o -o /{driver}.elf')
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
    for bits in (64,32):
        stem = f'/cc{bits}'
        assert fs.read(stem).startswith(b'K64APP01')
        deps = fs.read(stem+'.d').upper().split()
        for name in ('TCC.C','LIBTCC.C','TCCGEN.C','TCCPP.C','TCCELF.C','TCCASM.C','I386-ASM.C',
                     'X86_64-GEN.C' if bits==64 else 'I386-GEN.C'):
            assert (BASE+name).encode() in deps, name
        assert b'\xb8'+struct.pack('<I',bits//4) in elf_text(fs.read(stem+'.o'),bits,1)
        for suffix,kind in [('asm.o',1),('.elf',2)]:
            assert elf_text(fs.read(stem+suffix),bits,kind) == bytes.fromhex('b82a000000c3')
    print('PASS both original TinyCC generators, ELF32/64 objects and static ELF entry points')
    assert b'return 40 + add;' in fs.read('/answer.i')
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
