#!/usr/bin/env python3
"""Build upstream tiny_libmaker and consume its ELF64 archives inside K64."""
import argparse
import os
from pathlib import Path
import posixpath
import runpy
import subprocess
import tempfile

HERE = Path(__file__).resolve().parent
suite = runpy.run_path(str(HERE/'check-ktcc-upstream.py'))
inspect = runpy.run_path(str(HERE/'check-ar.py'))['inspect']
ROOT = suite['ROOT']
UPSTREAM = ROOT/'user/ktcc/libmaker/upstream'
UNIT = 'win32/tools/tiny_libmaker.c'
SDK = suite['SDK']+'LIBMAKER/'
RECIPE = suite['SDK']+'BUILD/LIBMAKER.RSP'


def archive(data):
    # Original tiny_libmaker uses a single zero byte after an odd-sized
    # index. Verify that byte before using the GNU ar inspector, which
    # expects a line feed. No byte on the guest disk is changed.
    size = int(data[56:66])
    if size & 1:
        pad = 68+size
        assert data[pad] == 0
        data = data[:pad]+b'\n'+data[pad+1:]
    return inspect(data)


def check(work, bin_dir):
    files = suite['fixture_manifest'](suite['builder'], ROOT/'user/desktop-manifest.json')
    files = {p.upper(): v for p, v in files.items()}
    extra = {RECIPE: files[RECIPE]}
    for rel in (UNIT, 'elf.h'):
        path = SDK+rel.upper()
        extra[path] = files[path]
        assert Path(extra[path]).read_bytes() == (UPSTREAM/rel).read_bytes()
    # Compile an independent host copy of exactly the same two files.
    # Only the original libmaker and the compiler runtime go on the guest disk.
    clang = os.environ.get('CLANG', 'clang')
    subprocess.run([os.environ.get('CC', 'cc'), '-std=c11', '-DTCC_TARGET_X86_64', UPSTREAM/UNIT,
                    '-o', work/'host-maker'], check=True)
    # Exceed the initial 250-symbol allocation. Pulling in this member
    # when linking main would fail on its intentionally undefined import.
    unused = b'extern int absent(void); int unused(void){return absent();}\n'
    unused += b''.join(f'int x{i:04d} = {i};\n'.encode() for i in range(251))
    for name, cpu, source in [('unused.o', 'x86_64', unused),
                              ('x86.o', 'i386', b'int x86(void){return 0;}')]:
        subprocess.run([clang, '-target', cpu+'-unknown-linux-gnu', '-ffreestanding',
                        '-c', '-x', 'c', '-', '-o', work/name], input=source, check=True)
        extra['/'+name] = work/name
    for name, source in {
        'base.c': 'static int twice(int v){return 2*v;} int seed(int v){return twice(v);} int bonus=4;',
        'calc.c': 'extern int bonus; int seed(int); int answer(void){return seed(19)+bonus;}',
        'main.c': 'int answer(void); int main(void){return answer();}',
    }.items():
        (work/name).write_text(source)
        extra['/'+name] = work/name

    cases = [
        ('@'+RECIPE.lower()+' -MD -o /maker.bin', 0, b''),
        ('!/maker.bin', 1, b'usage: tiny_libmaker'),
        ('-c /base.c -o /base.o', 0, b''),
        ('-c /calc.c -o /calc.o', 0, b''),
        ('!/maker.bin rcs /libcalc.a /base.o /unused.o /calc.o', 0, b''),
        ('/main.c -L/ -lcalc -o /try.bin', 0, b''),
        ('!/try.bin', 42, b''),
        ('!/maker.bin /base.o /calc.o', 0, b''),
        ('/main.c /ar_test.a -o /again.bin', 0, b''),
        ('!/again.bin', 42, b''),
        ('!/maker.bin /wrong.a /x86.o', 2, b'Unsupported Elf Class'),
        ('!/maker.bin /missing.a /no.o', 2, b"Can't open file"),
    ]
    results = suite['run_batch'](work, bin_dir, extra, [cmd for cmd, _, _ in cases], memory=256)
    for (cmd, status, marker), (code, log) in zip(cases, results, strict=True):
        assert status == code and marker in log, (cmd, code, log[-800:])
    fs = suite['fat']['Fat32']((work/'disk.img').read_bytes(), long_names=True)
    deps = {posixpath.normpath(p) for p in fs.read('/MAKER.D').decode().upper().split()}
    assert {SDK+UNIT.upper(), SDK+'ELF.H'} <= deps, deps
    assert fs.read('/MAKER.BIN').startswith(b'K64APP01')
    assert not any(e.name.upper().endswith('.TMP') for e in fs.readdir('/'))
    print('PASS original KTCC tiny_libmaker and ../../elf.h, usage, ELF32 rejection and missing input')

    short = ['base.o', 'calc.o']
    full = ['base.o', 'unused.o', 'calc.o']
    exports = {'base.o': {'seed', 'bonus'}, 'calc.o': {'answer'},
               'unused.o': {'unused'} | {f'x{i:04d}' for i in range(251)}}
    for name in short:
        obj = fs.read('/'+name)
        assert obj.startswith(b'\x7fELF\x02\x01\x01') and obj[16:20] == b'\x01\0\x3e\0'
        (work/name).write_bytes(obj)
    for filename, members in [('libcalc.a', full), ('ar_test.a', short)]:
        data = fs.read('/'+filename)
        subprocess.run([work/'host-maker', 'rcs', 'host.a', *members], cwd=work, check=True)
        assert data == (work/'host.a').read_bytes(), filename
        assert int(data[56:66]) % 2 == (members == full)
        objects, index = archive(data)
        assert objects == [(name, (work/name).read_bytes()) for name in members]
        assert sorted(index) == sorted((symbol, name) for name in members for symbol in exports[name])
        print('PASS', filename, len(index), 'symbols, host-identical archive, guest link and exit 42')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir', type=Path, default=ROOT/'build/fasm2')
    args = parser.parse_args()
    with tempfile.TemporaryDirectory(prefix='k64-stock-libmaker.') as tmp:
        check(Path(tmp), args.bin_dir.resolve())
