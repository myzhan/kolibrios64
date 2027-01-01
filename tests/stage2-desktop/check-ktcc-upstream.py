#!/usr/bin/env python3
"""Run the original TinyCC x86-64 tests2 and preprocessor suites on K64."""
import argparse
import os
from pathlib import Path
import re
import runpy
import struct
import subprocess
import tempfile
import time

from fixture_manifest import fixture_manifest

HERE = Path(__file__).resolve().parent
ROOT = HERE.parents[1]
REFERENCE = Path(os.environ.get('K64_KTCC_REFERENCE', ROOT.parent/'kolibrios/programs/develop/ktcc'))
UPSTREAM = REFERENCE/'source/tests'
SDK = '/KOLIBRIOS/DEVELOP/TCC/'
setup = runpy.run_path(str(HERE/'check-setup.py'))
ktcc = runpy.run_path(str(HERE/'check-ktcc.py'))
builder = runpy.run_path(str(ROOT/'tools/build-fat32-image.py'))
fat = runpy.run_path(str(ROOT/'tests/stage2-fs/fat32_model.py'))


def run_batch(work, bin_dir, extra, commands, *, cpu='qemu64,+popcnt', memory=128,
              disk_mib=None, stdin=None, network=False, command_timeout=180):
    files = fixture_manifest(builder, ROOT/'user/desktop-manifest.json')
    apps = ('/PROGRAMS/RUN.BIN', '/PROGRAMS/TCC.BIN', SDK+'LIB/LIBM.A',
            SDK+'LIB/LIBTCC1.A', SDK+'LIB/SETJMP.O')
    manifest = {name: payload for name, payload in files.items()
                if name in apps or name.startswith(SDK+'INCLUDE/')}
    manifest.update(extra)
    (work/'commands.bin').write_bytes(b''.join(cmd.encode()+b'\0' for cmd in commands))
    fork = Path(os.environ.get('FASM2_DIR', ROOT.parent/'fasm2')).resolve()
    assembler = os.environ.get('FASMG', fork/'build/fasm2-bootstrap/fasmg-macos-x64')
    flags = []
    if stdin is not None:
        assert len(stdin) == len(commands)
        (work/'streams.bin').write_bytes(b''.join(struct.pack('<I', len(buf))+buf for buf in stdin))
        flags.append('-iBATCH_STDIN = 1')
    subprocess.run([assembler, "-iInclude 'fasm2.inc'", *flags, HERE/'ktcc-batch.asm', work/'batch.bin'],
                   env=dict(os.environ, INCLUDE=str(fork/'include')), cwd=work, check=True)
    manifest['/B.BIN'] = work/'batch.bin'
    disk = work/'disk.img'
    disk.write_bytes(builder['build_image'](size_mib=disk_mib, manifest=manifest, include_roms=False)[0])
    art = work/'vm'
    results = []
    offset = 0
    with setup['machine'](art, bin_dir, disk, pcie=True, cpu=cpu, memory=memory, network=network):
        _, run, _, _ = ktcc['compiler_session'](art, disk)
        run('/b.bin')
        deadline = time.monotonic()+command_timeout
        while len(results)<len(commands):
            if time.monotonic()>deadline:
                raise TimeoutError((len(results), commands[len(results)]))
            time.sleep(.45)
            try:
                fs = fat['Fat32'](disk.read_bytes(), long_names=True)
                if any(f.name.upper()=='BATCH.ERR' for f in fs.readdir('/')):
                    raise RuntimeError('batch failed after %d cases' % len(results))
                log = fs.read('/BATCH.LOG')
            except fat['Fat32Error']:
                # The first child may still be running, or FAT is mid-append.
                continue
            while offset+12<=len(log):
                status, size = struct.unpack_from('<qI',log,offset)
                if offset+12+size>len(log):
                    break
                results.append((status,log[offset+12:offset+12+size]))
                offset+=12+size
                deadline = time.monotonic()+command_timeout
                if len(results)%10==0:
                    print('Completed',len(results),'of',len(commands),flush=True)
    assert len(results)==len(commands) and offset==len(log)
    return results


def normalize(data, pp):
    # Match the upstream diff -b, plus blank lines and line markers for -E.
    lines = data.splitlines()
    return [re.sub(rb'[ \t]+',b' ',line.rstrip()) for line in lines
            if not pp or (line.strip() and not line.startswith(b'#'))]


def original_cases(work):
    sources = {'/18_include.h': UPSTREAM/'tests2/18_include.h'}
    cases = []
    for folder in ('tests2','pp'):
        pp = folder=='pp'
        for path in sorted((UPSTREAM/folder).iterdir()):
            if path.suffix not in ('.c','.S'):
                continue
            # Same exclusions as tests2/Makefile on x86-64.
            if path.name in ('34_array_assignment.c','73_arm64.c'):
                continue
            sources['/'+path.name] = path
            cmd = ('-E -P ' if pp else '-run ')+path.name
            if path.name=='31_args.c':
                cmd+=' arg1 arg2 arg3 arg4 arg5'
            if path.name=='46_grep.c':
                # grep reads itself. Its end anchor expects the LF file used
                # for the reference, even in a CRLF checkout.
                fixture=work/path.name
                fixture.write_bytes(path.read_bytes().replace(b'\r\n',b'\n'))
                sources['/'+path.name]=fixture
                cmd+=r' "[^* ]*[:a:d: ]+\:\*-/: $" 46_grep.c'
            if path.name=='76_dollars_in_identifiers.c':
                cmd='-fdollars-in-identifiers '+cmd
            if path.name=='000_cvttoftol.c':
                # No .expect in this revision. Round the operand to binary32
                # as the C cast requires before multiplying by exactly 0.25.
                n=int(struct.unpack('<f',struct.pack('<f',176401255))[0]*.25)
                expected=f't2a={n} t2b={n} \n'.encode()
            else:
                expected=path.with_suffix('.expect').read_bytes()
            if path.name=='83_utf8_in_identifiers.c':
                # The old .expect uses %g. The source and clang both use
                # the default six fractional digits for %f.
                assert b'%f' in path.read_bytes()
                expected=expected.replace('привет=0.1\n'.encode(), 'привет=0.100000\n'.encode())
            status=int(b': error:' in expected or path.name=='63_local_enumerator_redefinition.c')
            cases.append((cmd,expected,status,pp))
    assert len(cases)==92
    return sources, cases


def check(work,bin_dir):
    sources,cases=original_cases(work)
    sources['/vla_test.c']=UPSTREAM/'vla_test.c'
    cases.append(('-run vla_test.c',b'test1... success\ntest2... success\ntest3... success\n',0,False))
    extra=work/'fall.c'
    extra.write_text(r'''#include <stdio.h>
int main(int argc,char **argv) {
    if(argc>1) return 39;
    if(0x1.0000000000000001p0L!=1 || 0x1.00000000000000010001p0L<=1) return 40;
    if(0x1.ffffffffffffffffp0L!=2 || 0x1p-16446L!=0 || 0x1.8p-16446L==0) return 41;
    if(0x1.00000000000008p0!=1 || 0x1.0000010000000000001p0f<=1) return 42;
    printf("%.0Lf %.2f %d %.6Le %.6LG %.3Lf %Lf\n",
           0x1.0000000000000002p63L,1.25,7,0x1p16383L,0x1p-16382L,-0.0L,3.5L);
}
''')
    sources['/fall.c']=extra
    cases.extend([('-run fall.c',b'9223372036854775809 1.25 7 5.948657e+4931 3.3621E-4932 -0.000 3.500000\n',0,False),
                  ('-run fall.c explicit',b'',39,False)])
    results=run_batch(work,bin_dir,sources,[case[0] for case in cases])
    problems=[]
    for (cmd,expected,status,pp),(actual,output) in zip(cases,results):
        if status!=actual or normalize(expected,pp)!=normalize(output,pp):
            print('FAIL',cmd,'status',actual,'want',status,repr(output[:180]),'want',repr(expected[:180]))
            problems.append(cmd)
    assert not problems,problems
    fs=fat['Fat32']((work/'disk.img').read_bytes(),long_names=True)
    assert fs.read('/FRED.TXT')==b'hello\nhello\n'
    assert not any(f.name.upper().endswith('.TMP') for f in fs.readdir('/'))
    print('PASS original TinyCC x86-64 tests2 (79) and pp (13), VLA, x87 and main exit status')


if __name__=='__main__':
    parser=argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir',type=Path,default=ROOT/'build/fasm2')
    args=parser.parse_args()
    with tempfile.TemporaryDirectory(prefix='k64-ktcc-upstream.',dir='/tmp') as tmp:
        check(Path(tmp),args.bin_dir.resolve())
