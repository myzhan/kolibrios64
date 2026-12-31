#!/usr/bin/env python3
"""Exercise a complete toolchain from the original KolibriOS install paths."""
import argparse
import base64
import csv
from pathlib import Path
import runpy
import struct
import tempfile

HERE = Path(__file__).resolve().parent
suite = runpy.run_path(str(HERE/'check-ktcc-upstream.py'))
ROOT = suite['ROOT']
FASM = '/SYS/DEVELOP/FASM'
OBJCONV = '/KOLIBRIOS/DEVELOP/UTILS/OBJCONV'
TCC = '/KOLIBRIOS/DEVELOP/TCC/TCC'
CMM = '/KOLIBRIOS/DEVELOP/C--/C--'
EXAMPLES = '/KOLIBRIOS/DEVELOP/C--/EXAMPLES/'
PATHS = (FASM, OBJCONV, TCC, CMM)
MODULE = b"""format ELF64
section '.text' executable
public add_above_4g
add_above_4g:
        mov rax, 100000000h
        add rax, rdi
        ret
"""
CLIENT = b"""#include <stdio.h>
extern unsigned long long add_above_4g(unsigned long long);
int main(void) {
    unsigned long long v = add_above_4g(4294967303ULL);
    if (sizeof(void *) != 8 || v != 8589934599ULL) return 2;
    printf("wide sum %llu\\n", v);
    return 37;
}
"""


def check(work, bin_dir):
    files = suite['fixture_manifest'](suite['builder'], ROOT/'user/desktop-manifest.json')
    with (ROOT/'docs/PROGRAM-PATHS.csv').open(newline='') as source:
        original = {row['install_path']:row['native_payload'] for row in csv.DictReader(source)
                    if row['original_target'].startswith('programs/develop/')}
    extra = {p:files[p] for p in (*PATHS, EXAMPLES+'ENCODE.C', EXAMPLES+'BASE64.H')}
    extra.update((p, src) for p, src in files.items() if p == '/FASM' or p.startswith('/FASM/'))
    for path in PATHS:
        assert (ROOT/extra[path]).read_bytes() == (ROOT/original[path]).read_bytes(), path
    assert (ROOT/extra[EXAMPLES+'BASE64.H']).read_bytes() == (HERE/'cmm/base64.h').read_bytes()

    for name, data in (('ADD.ASM', MODULE), ('MAIN.C', CLIENT), ('BAD.ASM', b'badop 0\n'),
                       ('BAD.C', b'int main(}\n')):
        (work/name).write_bytes(data)
        extra['/'+name] = work/name
    # Use explicit paths for every tool. The ELF round trip must retain
    # a symbol callable with 64-bit System V arguments from a real C file.
    cases = [
        (FASM, '/add.asm /add.o', 0, b''),
        (FASM, '/bad.asm /add.o', 2, b''),
        (OBJCONV, '-fcoff64 /add.o /add.obj', 0, b''),
        (OBJCONV, '-felf64 /add.obj /back.o', 0, b''),
        (TCC, '-Werror /main.c /back.o -o /wide.bin', 0, b'TCC: /wide.bin'),
        (TCC, '/bad.c -o /wide.bin', 1, b''),
        ('/wide.bin', '', 37, b'wide sum 8589934599'),
        (CMM, '-Werror -o /encode.bin '+EXAMPLES.lower()+'encode.c', 0, b'C--: /encode.bin'),
        ('/encode.bin', '/wide.bin', 0, b'Created /wide.bin.b64'),
        ('/encode.bin', '/missing', 1, b'Cannot open input'),
    ]
    commands = [('!'+path+' '+args).rstrip() for path, args, _, _ in cases]
    results = suite['run_batch'](work, bin_dir, extra, commands, memory=256)
    for (path, args, status, expected), (actual, out) in zip(cases, results, strict=True):
        assert status == actual and expected in out, (path, args, actual, out[:500])

    disk = suite['fat']['Fat32']((work/'disk.img').read_bytes(), long_names=True)
    for obj in ('/ADD.O', '/BACK.O'):
        assert struct.unpack_from('<6s10xHH',disk.read(obj)) == (b'\x7fELF\x02\x01', 1, 62)
    assert struct.unpack_from('<H', disk.read('/ADD.OBJ')) == (0x8664,)
    wide = disk.read('/WIDE.BIN')
    assert wide.startswith(b'K64APP01') and disk.read('/ENCODE.BIN').startswith(b'K64APP01')
    assert disk.read('/WIDE.BIN.B64') == base64.b64encode(wide)
    print(f'PASS {len(PATHS)}/{len(original)} original develop paths in this test, {len(cases)} commands')
    print('PASS FASM ELF64, Objconv AMD64 COFF round trip, KTCC wide call and C-- Base64 of the result')
    # A pre-attached console bypasses the desktop --cli launcher. Exercise
    # its second process without /PROGRAMS/FASM.BIN and compare the object.
    setup = runpy.run_path(str(HERE / 'check-setup.py'))
    session = runpy.run_path(str(HERE / 'check-ktcc.py'))['compiler_session']
    launch = {p: files[p] for p in (FASM, '/PROGRAMS/TERM.BIN', '/PROGRAMS/RUN.BIN')}
    launch.update((p, src) for p, src in extra.items() if p.startswith('/FASM/') or p in ('/FASM', '/ADD.ASM'))
    image = work / 'desktop.img'
    image.write_bytes(suite['builder']['build_image'](manifest=launch, include_roms=False)[0])
    art = work / 'desktop'
    with setup['machine'](art, bin_dir, image, pcie=True, memory=256):
        _, run, line, binary = session(art, image)
        run('/sys/develop/fasm --cli /add.asm /test.bin')
        line('[Program exited] Status 0')
        assert binary() == disk.read('/ADD.O')
    print('PASS FASM Run --cli without an alias produces the same ELF64 object')
    # Start the compiler from Run on a disk without either /PROGRAMS
    # alias. Also exercise a path that must be quoted by --exec.
    launch = {p: files[p] for p in (TCC, '/SYS/TERMINAL', '/PROGRAMS/RUN.BIN')}
    launch['/My Tools/C Compiler'] = files[TCC]
    launch.update((p,v) for p,v in files.items() if p.startswith(suite['SDK']+'INCLUDE/'))
    launch['/MAIN.C'] = extra['/MAIN.C']
    image.write_bytes(suite['builder']['build_image'](manifest=launch, include_roms=False)[0])
    art = work / 'compiler'
    with setup['machine'](art, bin_dir, image, pcie=True, memory=256):
        ui, run, line, binary = session(art, image)
        run(TCC.lower()+' -c /main.c -o /test.bin')
        line('TCC: /test.bin')
        line('[Program exited] Status 0')
        obj = binary()
        assert obj.startswith(b'\x7fELF\x02\x01')
        ui.key('esc')
        run('"/my tools/c compiler" -c /main.c -o /copy.o')
        line('TCC: /copy.o')
        line('[Program exited] Status 0')
        assert suite['fat']['Fat32'](image.read_bytes(),long_names=True).read('/copy.o') == obj
    print('PASS desktop launch at the original TCC path and a spaced filename')



if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir', type=Path, default=ROOT/'build/fasm2')
    args = parser.parse_args()
    with tempfile.TemporaryDirectory(prefix='k64-tool-paths.', dir='/tmp') as tmp:
        check(Path(tmp), args.bin_dir.resolve())
