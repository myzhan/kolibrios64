#!/usr/bin/env python3
"""Link guest-compiled C units with a fasm2 ELF64 object in KolibriOS64."""
import argparse
import os
from pathlib import Path
import runpy
import struct
import subprocess
import tempfile
from fixture_manifest import fixture_manifest

HERE = Path(__file__).resolve().parent
ROOT = HERE.parents[1]
setup = runpy.run_path(str(HERE/'check-setup.py'))
ktcc = runpy.run_path(str(HERE/'check-ktcc.py'))
builder = runpy.run_path(str(ROOT/'tools/build-fat32-image.py'))


def check(work, bin_dir):
    files = fixture_manifest(builder, ROOT/'user/desktop-manifest.json')
    manifest = {p: f for p, f in files.items() if '/TCC/INCLUDE/' in p or
                p in ('/PROGRAMS/RUN.BIN','/PROGRAMS/TERM.BIN','/PROGRAMS/TCC.BIN')}
    manifest['/AR.C']=files['/KOLIBRIOS/DEVELOP/TCC/TINY_LIBMAKER.C']
    gb='/KOLIBRIOS/DEVELOP/TCC/LIB/LIBGB.A'
    manifest[gb]=files[gb]
    manifest['/GB.C']=HERE/'ktcc-gb.c'
    context='/KOLIBRIOS/DEVELOP/TCC/LIB/SETJMP.O'
    manifest[context]=files[context]
    manifest['/H.C']=HERE/'ktcc-headers.c'
    (work/'error.c').write_text('int main(void) { return 0;\n')
    manifest['/ERROR.C']=work/'error.c'
    manifest['/FMT.O']=files['/KOLIBRIOS/DEVELOP/TCC/SAMPLES/FASM/SPRINTF_TEST.O']
    fork = Path(os.environ.get('FASM2_DIR', ROOT.parent/'fasm2')).resolve()
    asm = os.environ.get('FASMG', fork/'build/fasm2-bootstrap/fasmg-macos-x64')
    subprocess.run([asm, "-iInclude 'fasm2.inc'", HERE/'ktcc-object.asm', work/'asm.o'],
                   env=dict(os.environ, INCLUDE=str(fork/'include')), check=True)
    (work/'bias.h').write_text('#define BIAS (1L << SHIFT)\n')
    (work/'a.c').write_text("""
        #include "bias.h"
        long bias=BIAS;
        static long counter;
        static long values[]={1,40,3};
        unsigned long base=(unsigned long)&values[1];
        long add_bias(long);
        long calc(void) { return add_bias(*(long *)base + ++counter); }
    """)
    (work/'b.c').write_text("""
        #include <stdio.h>
        static long counter=1;
        long calc(void);
        int main(void) {
            if (calc()!=0x100000029L || counter!=1) return 1;
            printf("linked %ld\\n",calc());
            return 0;
        }
    """)
    (work/'bad.o').write_bytes((work/'asm.o').read_bytes()[:64])
    for name in ('a.c','b.c','bias.h','asm.o','bad.o'):
        manifest['/'+name.upper()] = work/name
    disk = work/'disk.img'
    disk.write_bytes(builder['build_image'](manifest=manifest,include_roms=False)[0])
    with setup['machine'](work/'vm',bin_dir,disk,pcie=True):
        ui,run,line,binary = ktcc['compiler_session'](work/'vm',disk)
        def execute(command, expected, status=0):
            run(command)
            line(expected)
            line(f'[Program exited] Status {status}')
            ui.key('esc')
        execute('tcc -c -MD -DSHIFT=32 /a.c','TCC: /a.o')
        execute('tcc -E -P -o /b.i /b.c','TCC: /b.i')
        execute('tcc -c -o /main.o /b.i','TCC: /main.o')
        volume = ktcc['Fat32'](disk.read_bytes(),long_names=True)
        rule=volume.read('/A.D')
        assert rule.startswith(b'/a.o:') and b'/a.c' in rule and b'/bias.h' in rule
        expanded=volume.read('/B.I')
        assert b'#include' not in expanded and b'printf(' in expanded and b'linked' in expanded
        for path in ('/A.O','/MAIN.O'):
            data = volume.read(path)
            assert data[:7]==b'\x7fELF\x02\x01\x01' and struct.unpack_from('<HH',data,16)==(1,62)
            assert b'__k64_start' not in data and b'calc\0' in data
        for source in ('/main.o','/b.c'):
            execute(f'tcc /a.o /asm.o {source} -o /test.bin','TCC: /test.bin')
            execute('term --exec /test.bin','linked 4294967338')
        image = binary()
        execute('tcc /bad.o -o /test.bin','tcc: error: invalid ELF64 object',1)
        assert binary()==image
        execute('tcc /ar.c -o /ar.bin','TCC: /ar.bin')
        def make_archive(inputs,status):
            run('term --exec /ar.bin rcs /liba.a '+inputs)
            line(f'[Program exited] Status {status}')
            ui.key('esc')
            return ktcc['Fat32'](disk.read_bytes(),long_names=True).read('/LIBA.A')
        # add_bias is needed only after calc is pulled in. Pulling main.o
        # too would duplicate the application's entry point.
        archive=make_archive('/asm.o /a.o /main.o',0)
        assert archive[:10]==b'!<arch>\n/ ' and archive[66:68]==b'`\n'
        n=struct.unpack_from('>I',archive,68)[0]
        offsets=struct.unpack_from(f'>{n}I',archive,72)
        names=archive[72+4*n:].split(b'\0',n)
        entries=dict(zip(names,offsets))
        for symbol,member in ((b'add_bias',b'asm.o'),(b'calc',b'a.o'),(b'main',b'main.o')):
            offset=entries[symbol]
            assert archive[offset:offset+len(member)]==member
            assert archive[offset+60:offset+64]==b'\x7fELF'
        assert make_archive('/a.o /bad.o',2)==archive
        execute('tcc /main.o -L/ -la -o /test.bin','TCC: /test.bin')
        execute('term --exec /test.bin','linked 4294967338')
        execute('tcc /fmt.o -o /fmt.bin','TCC: /fmt.bin')
        execute('term --exec /fmt.bin','Test successful!')
        execute('tcc -Werror -MD /gb.c -lgb -o /gb.bin','TCC: /gb.bin')
        deps=ktcc['Fat32'](disk.read_bytes(),long_names=True).read('/GB.D')
        assert gb.encode() in deps.upper(),deps
        execute('term --exec /gb.bin','libgb OK')
        print('PASS installed libgb.a search, dependencies, clipped drawing and transparent blits')
        execute('tcc -Werror -c /h.c','TCC: /h.o')
        execute('tcc -MD /h.o -o /h.bin','TCC: /h.bin')
        saved=ktcc['Fat32'](disk.read_bytes(),long_names=True)
        assert context.encode() in saved.read('/H.D').upper()
        execute('tcc /error.c -o /h.bin','/error.c:',1)
        assert saved.read('/H.BIN')==ktcc['Fat32'](disk.read_bytes(),long_names=True).read('/H.BIN')
        execute('term --exec /h.bin','KTCC headers OK')
        print('PASS nested setjmp, LP64 integer formats, float limits and syntax error recovery')
    print('PASS ELF64 compile, mixed link, tiny_libmaker, archive lookup and fasm2 sprintf')


if __name__=='__main__':
    parser=argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir',type=Path,default=ROOT/'build/fasm2')
    args=parser.parse_args()
    with tempfile.TemporaryDirectory(prefix='k64-obj.',dir='/tmp') as tmp:
        check(Path(tmp),args.bin_dir.resolve())
