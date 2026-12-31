#!/usr/bin/env python3
"""Compile and exercise the original stdio sample and LP64 formatting."""
import argparse
from pathlib import Path
import runpy
import subprocess
import os
import tempfile

from fixture_manifest import fixture_manifest

HERE = Path(__file__).resolve().parent
ROOT = HERE.parents[1]
setup = runpy.run_path(str(HERE/'check-setup.py'))
ktcc = runpy.run_path(str(HERE/'check-ktcc.py'))
builder = runpy.run_path(str(ROOT/'tools/build-fat32-image.py'))


def host(work):
    base=ROOT/'user/ktcc'
    code=(base/'format-print.c').read_text()
    code=code[code.index('#define bool'):].replace(
        '/* K64_FORMAT_NUMBER */',(base/'format-number.c').read_text())
    (work/'formatter.h').write_text(code)
    subprocess.run([os.environ.get('CLANG','clang'),'-std=c11','-O2','-I',work,
                    HERE/'ktcc-format-host.c','-o',work/'host'],check=True)
    subprocess.run([work/'host'],check=True)


def check(work, bin_dir):
    host(work)
    files = fixture_manifest(builder, ROOT/'user/desktop-manifest.json')
    manifest = {p: f for p, f in files.items() if '/TCC/INCLUDE/' in p
                or p in ('/PROGRAMS/RUN.BIN','/PROGRAMS/TERM.BIN','/PROGRAMS/TCC.BIN')}
    sample='/KOLIBRIOS/DEVELOP/TCC/SAMPLES/STDIO_TEST.C'
    manifest[sample]=manifest['/I.C']=files[sample]
    manifest['/LIB/UNICODE.K64']=files['/LIB/UNICODE.K64']
    manifest['/D.C']=files['/KOLIBRIOS/DEVELOP/TCC/SAMPLES/DEFGEN.C']
    manifest['/U.C']=HERE/'ktcc-dll.c'
    manifest['/H.C']=files['/KOLIBRIOS/DEVELOP/TCC/SAMPLES/SHELL_TEST.C']
    for lib in ('SHELL','TCC1'):
        path='/KOLIBRIOS/DEVELOP/TCC/LIB/LIB'+lib+'.A'
        manifest[path]=files[path]
    manifest['/F.C']=files['/KOLIBRIOS/DEVELOP/TCC/SAMPLES/FILE_IO.C']
    manifest['/L.C']=files['/KOLIBRIOS/DEVELOP/TCC/SAMPLES/LIBC_TEST.C']
    manifest['/S.C']=HERE/'ktcc-scan.c'
    manifest['/M.C']=files['/KOLIBRIOS/DEVELOP/TCC/SAMPLES/MATH_TEST.C']
    manifest['/X.C']=HERE/'ktcc-math.c'
    manifest['/P.C']=HERE/'ktcc-format.c'
    disk = work/'disk.img'
    disk.write_bytes(builder['build_image'](manifest=manifest,include_roms=False)[0])
    art = work/'vm'
    with setup['machine'](art,bin_dir,disk,pcie=True):
        ui,run,line,_ = ktcc['compiler_session'](art,disk)
        for stem in ('u','d','h','f','x','m','l','s','p','i'):
            library={'h':' -lshell','p':' -ltcc1'}.get(stem,'')
            run(f'tcc -o /{stem}.bin /{stem}.c'+library)
            line(f'TCC: /{stem}.bin')
            line('[Program exited] Status 0')
            ui.key('esc')
            args=' /lib/unicode.k64 /u.def' if stem=='d' else ''
            run(f'term --exec /{stem}.bin'+args)
            if stem=='u':
                line('DLL OK')
                line('[Program exited] Status 0')
                print('PASS native module lookup, indirect calls and repeated close')
            elif stem=='d':
                line('[Program exited] Status 0')
                expected=(b'LIBRARY unicode.k64\n\nEXPORTS\nutf8.count_codepoints\n'
                          b'utf8.count_graphemes\nutf8.is_valid_char\nutf8.validate\n')
                assert ktcc['Fat32'](disk.read_bytes()).read('/U.DEF')==expected
                print('PASS original defgen.c export order and names')
            elif stem=='h':
                line('SHELL PID=')
                line('Type a string')
                for key in ('a','b','backspace','c','ret'):
                    ui.key(key)
                line('You typed: ac')
                line('Press any key')
                ui.key('k')
                line('You pressed: k')
                line('[Program exited] Status 0')
                print('PASS original shell_test.c with foreground PID and edited input')
            elif stem=='f':
                line('[Program exited] Status 0')
                line('TEST: OK!')
                line('Read string: LIBC_LARGE_FILE_TEST_PASSED')
                line('=== TEST SUCCESSFUL!')
                entries=ktcc['Fat32'](disk.read_bytes(),long_names=True).readdir()
                assert not {'testfile.txt','large_test_file.bin'} & {e.name.lower() for e in entries}
                print('PASS original file_io.c with append, block transfers, seek and cleanup')
            elif stem=='x':
                line('math OK')
                line('[Program exited] Status 0')
                print('PASS math functions, rint in four rounding modes, x87 control word and binary64 edge cases')
            elif stem=='m':
                line('[Program exited] Status 0')
                for expected in ('fmod of 5.3 / 2 is 1.300000','fmod of 18.5 / 4.2 is 1.700000',
                                 '3.141593 = 3.000000 + 0.141593','0.950000 * 2^4 = 15.200000',
                                 '8.000000 = 0.500000 * 2^4','50.000000 = 0.781250 * 2^6'):
                    line(expected)
                print('PASS original math_test.c')
            elif stem in ('l','s'):
                line('End testing.' if stem=='l' else 'scan OK')
                line('[Program exited] Status 0')
                print('PASS', 'original libc_test.c' if stem=='l' else 'float fields and LP64 limits')
            elif stem=='p':
                line('format OK')
                line('[Program exited] Status 0')
                assert ktcc['Fat32'](disk.read_bytes()).read('/FMT.OUT')==b'0'*512+b'7\x001.250'
                print('PASS binary64 rounding, register spills, LP64 and binary file output')
            else:
                line('Tests passed: 2/3')
                for key in 'abcd':
                    ui.key(key)
                    ui.key('ret')
                line('Tests passed: 3/3')
                line('[Program exited] Status 0')
                print('PASS original stdio_test.c reads its own source and four input lines')
            ui.key('esc')


if __name__ == '__main__':
    parser=argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir',type=Path,default=ROOT/'build/fasm2')
    args=parser.parse_args()
    with tempfile.TemporaryDirectory(prefix='k64-ktfmt.',dir='/tmp') as tmp:
        check(Path(tmp),args.bin_dir.resolve())
