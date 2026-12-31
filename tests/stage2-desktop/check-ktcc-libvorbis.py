#!/usr/bin/env python3
"""Cross-check KTCC and TinyCC Vorbis archives with native upstream C and synthetic PCM."""
import argparse
import os
from pathlib import Path
import runpy
import subprocess
import sys
import tempfile

HERE = Path(__file__).resolve().parent
suite = runpy.run_path(str(HERE/'check-ktcc-upstream.py'))
ROOT, SDK = suite['ROOT'], suite['SDK']
sys.path.insert(0, str(ROOT/'tools'))
try:
    LIBS = runpy.run_path(str(ROOT/'tools/gen-ktcc-libvorbis.py'))['LIBS']
finally:
    sys.path.pop(0)
PROJECT, PUBLIC = SDK+'LIBVORBIS/', SDK+'INCLUDE/VORBIS/'
MAKER = SDK+'TINY_LIBMAKER.C'


def reference(work):
    # Compile the original sources independently of both guest compilers.
    # No host codec library or media file is required.
    port = LIBS[0].port
    ogg = port.parent/'libogg/upstream'
    tool = work/'reference'
    sources = [lib.source/(unit+'.c') for lib in LIBS for unit in lib.units()]
    subprocess.run([os.environ.get('CLANG','clang'),'-std=gnu99','-O1','-include','alloca.h',
                    '-I',port/'upstream/include','-I',port/'upstream/lib','-I',ogg/'include',
                    port/'selftest.c',*sources,ogg/'src/bitwise.c',ogg/'src/framing.c',
                    '-lm','-o',tool],check=True)
    subprocess.run([tool,'write',work/'ref.ogg'],check=True)
    subprocess.run([tool,'read',work/'ref.ogg'],check=True)
    return tool


def check(work,bin_dir):
    files = suite['fixture_manifest'](suite['builder'],ROOT/'user/desktop-manifest.json')
    files = {name.upper():path for name,path in files.items()}
    libraries = [SDK+'LIB/'+lib.library.upper()+'.A' for lib in LIBS]
    extra = {p:f for p,f in files.items() if p.startswith((PROJECT,SDK+'TINYCC/')) or
             p in (*libraries,MAKER,SDK+'LIB/LIBC.A',SDK+'LIB/LIBOGG.A',SDK+'BUILD/TINYCC.RSP')}
    core = LIBS[0]
    for header in core.public:
        assert Path(files[PUBLIC+header.upper()]).read_bytes()==(core.headers/header).read_bytes()
    for path in core.source.rglob('*'):
        if path.is_file():
            name = PROJECT+'LIB/'+path.relative_to(core.source).as_posix().upper()
            assert Path(files[name]).read_bytes()==path.read_bytes(),name
    for name,lib in zip(libraries,LIBS):
        lib.check_exports(Path(files[name]).read_bytes())
    assert Path(files[PROJECT+'COPYING']).read_bytes()==(core.port/'COPYING').read_bytes()
    tool = reference(work)
    extra['/ref.ogg'] = work/'ref.ogg'
    (work/'bad.ogg').write_bytes(b'Not an Ogg stream\n')
    extra['/bad.ogg'] = work/'bad.ogg'
    commands = []
    def add(cmd, marker=b'', status=0):
        commands.append((cmd,marker,status))

    root = PROJECT.lower()
    add('@'+SDK.lower()+'build/tinycc.rsp -o /cc',b'TCC: /cc')
    compilers = [('k',''),('t','!/cc ')]
    for tag,prefix in compilers:
        add(prefix+MAKER.lower()+' -o /maker')
        for recipe in ('build','file','enc'):
            base = '/'+tag+recipe
            add(f'{prefix}@{root}{recipe}.rsp -MD -o {base}.o')
            add(f'!/maker rcs {base}.a {base}.o')
    # Link each compiler against both the shipped libraries and the
    # other compiler's fresh archives. Validate both directions of I/O.
    streams = []
    for tag,prefix in compilers:
        other = 't' if tag=='k' else 'k'
        for mode,libs in [('sdk','-lvorbisfile -lvorbisenc -lvorbis'),
                          ('cross',f'/{other}file.a /{other}enc.a /{other}build.a')]:
            stem = tag+mode
            add(f'{prefix}-Werror {root}selftest.c {libs} -logg -lm -o /{stem}')
            add(f'!/{stem} read /ref.ogg',b'Vorbis read 5033 frames, tag and exact seek')
            add(f'!/{stem} write /{stem}.ogg',b'Vorbis wrote 5033 frames')
            add(f'!/{stem} read /bad.ogg',b'Vorbis check failed',1)
            streams.append(stem)
    add('!/tcross read /kcross.ogg',b'Vorbis read 5033 frames')
    add('!/kcross read /tcross.ogg',b'Vorbis read 5033 frames')
    add('!/ksdk write /ref.ogg',b'',2)
    results = suite['run_batch'](work,bin_dir,extra,[cmd for cmd,_,_ in commands],memory=384)
    for (cmd,marker,expected),(status,log) in zip(commands,results,strict=True):
        assert status==expected and marker in log,(cmd,status,log[-500:])
    fs = suite['fat']['Fat32']((work/'disk.img').read_bytes(),long_names=True)
    for tag,_ in compilers:
        for recipe,lib in zip(('build','file','enc'),LIBS):
            base = '/'+tag+recipe
            lib.check_exports(fs.read(base+'.a'))
            deps = set(fs.read(base+'.d').upper().split())
            paths = [PROJECT+'LIB/'+n.upper()+'.C' for n in lib.units()]
            paths.extend([PUBLIC+lib.api.upper(),SDK+'INCLUDE/OGG/OGG.H'])
            for name in paths:
                assert name.encode() in deps,(base,name,deps)
    print('PASS KTCC and TinyCC Vorbis core, file and encoder archives, 22 units, 78 API exports')
    assert fs.read('/ref.ogg')==(work/'ref.ogg').read_bytes()
    for stem in streams:
        path = work/(stem+'.ogg')
        path.write_bytes(fs.read('/'+path.name))
        subprocess.run([tool,'read',path],check=True)
    print('PASS original C cross-decoding, synthetic PCM, EOS, comments, seek and invalid input')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir',type=Path,default=ROOT/'build/fasm2')
    args = parser.parse_args()
    with tempfile.TemporaryDirectory(prefix='k64-vorbis.',dir='/tmp') as tmp:
        check(Path(tmp),args.bin_dir.resolve())
