#!/usr/bin/env python3
"""Transform large Clang objects and ar members with split DWARF under K64."""
import argparse
import os
from pathlib import Path
import runpy
import subprocess
import tempfile

from fixture_manifest import fixture_manifest

HERE = Path(__file__).resolve().parent
suite = runpy.run_path(str(HERE / 'check-ktcc-upstream.py'))
archive = runpy.run_path(str(HERE / 'check-objcopy-archive.py'))
sections = runpy.run_path(str(HERE / 'check-ktcc-archives.py'))['sections']
llvm_tools = runpy.run_path(str(HERE / 'check-objcopy-bsd.py'))['llvm_tools']
ROOT = suite['ROOT']
COPY = '!/PROGRAMS/OBJCOPY.BIN '
STRIP = '!/PROGRAMS/STRIP.BIN '
MIB = 1024 * 1024
SOURCE = b'''
#define LARGE (9*1024*1024+8193)
__attribute__((section(".resource"))) const unsigned char payload[LARGE] =
    {[0]=0x5a, [4*1024*1024]=0x37, [LARGE-1]=0xa5};
int total(int n) { return n+17; }
'''


def contents(obj):
    return {name: obj[h[4]:h[4]+h[5]] for name, (_, h) in sections(obj).items()}


def check(work, bin_dir, tools):
    files = fixture_manifest(suite['builder'], ROOT / 'user/desktop-manifest.json')
    programs = {p: files[p] for p in ('/PROGRAMS/OBJCOPY.BIN', '/PROGRAMS/STRIP.BIN')}
    main = work / 'main.c'
    main.write_bytes(b'int answer(int); int main(void) { return answer(25); }\n')
    programs['/MAIN.C'] = main
    big = work / 'big.o'
    subprocess.run([os.environ.get('CLANG', 'clang'), '-target', 'x86_64-unknown-linux-gnu',
                    '-ffreestanding', '-O1', '-gdwarf-4', '-gsplit-dwarf=single', '-c',
                    '-x', 'c', '-', '-o', big], input=SOURCE, check=True)
    obj = big.read_bytes()
    original = contents(obj)
    assert len(original['.resource']) > 9*MIB
    dwo = {k: v for k, v in original.items() if k.endswith('.dwo')}
    assert '.debug_info.dwo' in dwo and '.debug_info' in original

    def batch(name, extra, cases):
        # Each disk has room for a large source and a separate atomic output.
        folder = work / name
        folder.mkdir()
        results = suite['run_batch'](folder, bin_dir, {**programs, **extra},
                                     [cmd for cmd, _ in cases], memory=128)
        for (cmd, expected), (status, log) in zip(cases, results):
            assert status == expected, (cmd, expected, status, log)
        return suite['fat']['Fat32']((folder / 'disk.img').read_bytes(), long_names=True).read

    def verify_outline(data):
        current = contents(data)
        assert not current.keys() & dwo.keys()
        for key in ('.resource', '.text', '.debug_info', '.debug_abbrev'):
            assert current[key] == original[key], key
        assert '.symtab' in current and '.rela.debug_info' in current

    read = batch('object', {'/BIG.O': big}, [
        (COPY+'--extract-dwo /big.o /unit.dwo', 0),
        (STRIP+'--strip-dwo -o /outline.o /big.o', 0),
        (COPY+'-g -R .resource --redefine-sym total=answer /outline.o /small.o', 0),
        ('/main.c /small.o -o /proof.bin', 0), ('!/proof.bin', 42),
        # Neither an unsupported format nor an invalid strip option may overwrite the DWO.
        (COPY+'-O binary --extract-dwo /big.o /unit.dwo', 1),
        (STRIP+'--extract-dwo -o /unit.dwo /big.o', 1),
    ])
    assert read('/BIG.O') == obj
    verify_outline(read('/OUTLINE.O'))
    assert '.resource' not in sections(read('/SMALL.O'))
    split = read('/UNIT.DWO')
    assert {k: v for k, v in contents(split).items() if k not in ('', '.strtab', '.shstrtab')} == dwo
    print('PASS large ELF64, split DWARF, protected outputs and KTCC executable on 128 MiB')

    member = archive['member']
    lib = work / 'big.a'
    lib.write_bytes(archive['MAGIC']+member('/', bytes(4))+member('big.o/', obj))
    read = batch('archive', {'/BIG.A': lib}, [
        (COPY+'--strip-dwo --redefine-sym total=answer /big.a /clean.a', 0),
        (COPY+'--extract-dwo /big.a /split.a', 0),
        (STRIP+'-g -R .resource -o /lean.a /clean.a', 0),
        ('/main.c /lean.a -o /proof.bin', 0), ('!/proof.bin', 42),
    ])
    assert read('/BIG.A') == lib.read_bytes()
    entries, index = archive['inspect'](read('/CLEAN.A'))
    assert len(entries) == 1 and entries[0][0] == 'big.o'
    assert sorted(index) == [('answer', 'big.o'), ('payload', 'big.o')], index
    verify_outline(entries[0][1])
    entries, index = archive['inspect'](read('/SPLIT.A'))
    assert entries == [('big.o', split)] and index is None
    entries, index = archive['inspect'](read('/LEAN.A'))
    assert index == [('answer', 'big.o')] and '.resource' not in sections(entries[0][1])
    print('PASS large archive, split member, rebuilt symbol directory and KTCC execution')
    if tools:
        path = work / 'unit.dwo'
        path.write_bytes(split)
        result = subprocess.run([tools / 'llvm-dwarfdump', '--verify', path],
                                text=True, capture_output=True)
        assert result.returncode == 0, result.stdout+result.stderr
        print('PASS LLVM DWARF verification')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir', type=Path, default=ROOT / 'build/fasm2')
    parser.add_argument('--require-llvm', action='store_true')
    args = parser.parse_args()
    tools = llvm_tools()
    if tools and not (tools / 'llvm-dwarfdump').is_file():
        tools = None
    if args.require_llvm and not tools:
        parser.error('set LLVM_BIN to the LLVM tools directory')
    with tempfile.TemporaryDirectory(prefix='k64-objcopy-large.', dir='/tmp') as tmp:
        check(Path(tmp), args.bin_dir.resolve(), tools)
