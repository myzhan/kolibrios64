#!/usr/bin/env python3
"""Exercise OpenJPEG in two guest C compilers and cross-check against a native build."""
import argparse
import os
from pathlib import Path
import runpy
import struct
import subprocess
import sys
import tempfile

HERE = Path(__file__).resolve().parent
suite = runpy.run_path(str(HERE/'check-ktcc-upstream.py'))
ROOT, SDK = suite['ROOT'], suite['SDK']
sys.path.insert(0, str(ROOT/'tools'))
try:
    LIB = runpy.run_path(str(ROOT/'tools/gen-ktcc-openjpeg.py'))['OPENJPEG']
finally:
    sys.path.pop(0)
PROJECT, PUBLIC = SDK+'LIBOPENJPEG/', SDK+'INCLUDE/OPENJPEG.H'
ARCHIVE, MAKER = SDK+'LIB/LIBOPENJPEG.A', SDK+'TINY_LIBMAKER.C'
CASES = [('gray','j2k'),('rgb','jp2'),('lossy','j2k')]


def validate(data, mode):
    # Check the top-level boxes plus the codestream's SIZ and tile parts
    # independently of OpenJPEG. All fixtures use 32-bit box lengths.
    if mode == 'rgb':
        boxes = {}
        while data:
            length, kind = struct.unpack_from('>I4s',data)
            assert 8 <= length <= len(data)
            boxes[kind],data = data[8:length],data[length:]
        assert list(boxes) == [b'jP  ', b'ftyp', b'jp2h', b'jp2c']
        assert boxes[b'jP  '] == b'\r\n\x87\n' and boxes[b'ftyp'][:4] == b'jp2 '
        data = boxes[b'jp2c']
    assert data.startswith(b'\xffO\xffQ') and data.endswith(b'\xff\xd9')
    assert struct.unpack_from('>IIII',data,8) == (79,53,0,0)
    assert struct.unpack_from('>II',data,24) == ((40,32) if mode=='rgb' else (79,53))
    assert struct.unpack_from('>H',data,40)[0] == (1 if mode=='gray' else 3)
    assert data[42] == (0x8b if mode=='gray' else 7)
    assert data.count(b'\xff\x90') == (4 if mode=='rgb' else 1)


def reference(work):
    exe = work/'reference'
    src = [LIB.upstream/(name+'.c') for name in LIB.units() if name!='clock']
    # Use the host's lrintf, not the guest adapter. No installed JPEG2000
    # codec, third-party sample images or external utilities are needed.
    subprocess.run([os.environ.get('CLANG','clang'), '-std=gnu99', '-O1', '-U__SSE__',
                    '-I',LIB.upstream, LIB.port/'selftest.c', *src, LIB.port/'k64/clock.c',
                    '-lm','-o',exe],check=True)
    for mode,ext in CASES:
        path = work/f'{mode}.{ext}'
        subprocess.run([exe,'write',mode,path],check=True)
        validate(path.read_bytes(),mode)
        subprocess.run([exe,'read',mode,path],check=True)
    return exe


def check(work,bin_dir):
    files = suite['fixture_manifest'](suite['builder'],ROOT/'user/desktop-manifest.json')
    files = {name.upper():path for name,path in files.items()}
    extra = {p:f for p,f in files.items() if p.startswith((PROJECT,SDK+'TINYCC/')) or
             p in (ARCHIVE,MAKER,SDK+'LIB/LIBC.A',SDK+'BUILD/TINYCC.RSP')}
    for original in LIB.upstream.iterdir():
        name = PUBLIC if original.name=='openjpeg.h' else PROJECT+original.name.upper()
        assert Path(files[name]).read_bytes()==original.read_bytes(), name
    installed = Path(files[ARCHIVE]).read_bytes()
    LIB.check_exports(installed)
    kernels = (b'v4dwt_decode_step1_sse', b'v4dwt_decode_step2_sse')
    assert all(kernel in installed for kernel in kernels)
    host = reference(work)
    for mode,ext in CASES:
        extra[f'/{mode}.{ext}'] = work/f'{mode}.{ext}'
    commands = []

    def add(cmd, marker=b'', status=0):
        commands.append((cmd,marker,status))

    root = PROJECT.lower()
    add('@'+SDK.lower()+'build/tinycc.rsp -o /cc',b'TCC: /cc')
    compilers = [('k',''),('t','!/cc ')]
    for tag,prefix in compilers:
        add(prefix+MAKER.lower()+' -o /maker')
        add(f'{prefix}@{root}build.rsp -MD -o /{tag}.o')
        add(f'!/maker rcs /{tag}.a /{tag}.o')
    variants = [('ksdk','','-lopenjpeg'), ('tsdk','!/cc ','-lopenjpeg'),
                ('kcross','','/t.a'), ('tcross','!/cc ','/k.a')]
    for tag,prefix,archive in variants:
        add(f'{prefix}-Werror {root}selftest.c {archive} -lm -o /{tag}')
        for mode,ext in CASES:
            add(f'!/{tag} read {mode} /{mode}.{ext}', b'OpenJPEG verified 79x53')
            add(f'!/{tag} write {mode} /{tag}{mode}.{ext}', b'OpenJPEG encoded 79x53')
    for mode,ext in CASES:
        add(f'!/kcross read {mode} /tcross{mode}.{ext}',b'OpenJPEG verified 79x53')
        add(f'!/tcross read {mode} /kcross{mode}.{ext}',b'OpenJPEG verified 79x53')
    add('!/ksdk write rgb /rgb.jp2',b'',2)
    results = suite['run_batch'](work,bin_dir,extra,[cmd for cmd,_,_ in commands],memory=256)
    for (cmd,marker,expected),(status,log) in zip(commands,results,strict=True):
        assert status==expected and marker in log,(cmd,status,log[-500:])
    fs = suite['fat']['Fat32']((work/'disk.img').read_bytes(),long_names=True)
    for tag,_ in compilers:
        archive = fs.read('/'+tag+'.a')
        LIB.check_exports(archive)
        assert all((kernel in archive) == (tag == 'k') for kernel in kernels), tag
        deps = set(fs.read('/'+tag+'.d').upper().split())
        assert any(path.endswith(b'/XMMINTRIN.H') for path in deps) == (tag == 'k'), (tag,deps)
        names = [PROJECT+n.upper()+'.C' for n in LIB.units() if n!='clock']
        for name in names+[PUBLIC,PROJECT+'T1_LUTS.H',PROJECT+'K64/CLOCK.C',PROJECT+'K64/COMPAT.H']:
            assert name.encode() in deps,(tag,name,deps)
    print('PASS KTCC SSE and TinyCC scalar OpenJPEG 1.4 archives and 21 public exports')
    for mode,ext in CASES:
        name = f'{mode}.{ext}'
        assert fs.read('/'+name)==(work/name).read_bytes()
        for tag,_,_ in variants:
            path = work/(tag+name)
            data = fs.read('/'+path.name)
            validate(data,mode)
            path.write_bytes(data)
            subprocess.run([host,'read',mode,path],check=True)
    print('PASS 12 cross-decoded streams, signed 12-bit J2K, four-tile RGB JP2 and irreversible 9/7 J2K')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir',type=Path,default=ROOT/'build/fasm2')
    args = parser.parse_args()
    with tempfile.TemporaryDirectory(prefix='k64-openjpeg.',dir='/tmp') as tmp:
        check(Path(tmp),args.bin_dir.resolve())
