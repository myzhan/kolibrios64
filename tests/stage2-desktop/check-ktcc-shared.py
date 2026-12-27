#!/usr/bin/env python3
"""Link guest C clients with the shared linker's and defgen's import files."""
import argparse
from pathlib import Path
import runpy
import struct
import tempfile

from fixture_manifest import fixture_manifest

HERE = Path(__file__).resolve().parent
ROOT = HERE.parents[1]
setup = runpy.run_path(str(HERE / 'check-setup.py'))
ktcc = runpy.run_path(str(HERE / 'check-ktcc.py'))
builder = runpy.run_path(str(ROOT / 'tools/build-fat32-image.py'))


def check_library(image, definition):
    magic, size, exports, rw, span, relocs, end, deps, imports = struct.unpack_from(
        '<8s8I', image)
    assert magic == b'K64LIB03' and size == len(image)
    assert (exports, deps, imports) == (2, 1, 1)
    assert relocs and rw % 4096 == 0 and end < rw < size < span <= 65536
    reloc_table = 40 + exports * 8
    dep_table = reloc_table + relocs * 4
    strings = dep_table + deps * 4 + imports * 12
    assert strings < end

    def string(rva):
        assert strings <= rva < end
        return image[rva:image.index(b'\0', rva, end)].decode('ascii')

    symbols = {}
    for i in range(exports):
        entry, name = struct.unpack_from('<II', image, 40 + i * 8)
        symbols[string(name)] = entry
    assert set(symbols) == {'advance', 'balance'}, symbols
    assert end <= symbols['advance'] < rw
    balance = symbols['balance']
    assert rw <= balance <= size - 8
    assert struct.unpack_from('<q', image, balance)[0] == 0x100000007

    # The private initialized pointer must be encoded as a local RVA,
    # separate from the zero slot patched by the dependency loader.
    lowest = end
    found_slot = False
    for patch in struct.unpack_from(f'<{relocs}I', image, reloc_table):
        assert patch % 8 == 0 and lowest <= patch <= size - 8
        target, = struct.unpack_from('<Q', image, patch)
        assert target < span
        if patch >= rw and target == balance:
            found_slot = True
        lowest = patch + 8
    assert found_slot
    path, patch, index, symbol = struct.unpack_from('<IIII', image, dep_table)
    assert string(path).upper() == '/LIB/UNICODE.K64'
    assert index == 0 and string(symbol) == 'utf8.count_codepoints'
    assert patch % 8 == 0 and end <= patch <= size - 8
    assert image[patch:patch + 8] == bytes(8)

    lines = [s.strip() for s in definition.decode('ascii').splitlines() if s.strip()]
    assert lines[0].upper().split() == ['LIBRARY', '/MATH.K64'], lines
    assert lines[1].upper() == 'EXPORTS'
    assert len(lines) == 2 + exports and set(lines[2:]) == set(symbols), lines


def check(work, bin_dir):
    files = fixture_manifest(builder, ROOT / 'user/desktop-manifest.json')
    paths = ('/PROGRAMS/RUN.BIN', '/PROGRAMS/TERM.BIN', '/PROGRAMS/TCC.BIN',
             '/LIB/UNICODE.K64', '/KOLIBRIOS/DEVELOP/TCC/LIB/UNICODE.DEF')
    manifest = {p: f for p, f in files.items() if '/TCC/INCLUDE/' in p or p in paths}
    manifest['/X.C'] = HERE / 'ktcc-shared-math.c'
    manifest['/MAIN.C'] = HERE / 'ktcc-shared-main.c'
    manifest['/GEN.C'] = files['/KOLIBRIOS/DEVELOP/TCC/SAMPLES/DEFGEN.C']
    # A distinct public name also reveals premature replacement of the .def.
    bad = work / 'bad.c'
    bad.write_text('extern long missing(void);\nlong replacement(void) { return missing(); }\n')
    manifest['/BAD.C'] = bad
    disk = work / 'disk.img'
    disk.write_bytes(builder['build_image'](manifest=manifest, include_roms=False)[0])
    with setup['machine'](work / 'vm', bin_dir, disk, pcie=True):
        ui, run, line, _ = ktcc['compiler_session'](work / 'vm', disk)

        def execute(command, expected=None, status=0):
            run(command)
            if expected:
                line(expected)
            line(f'[Program exited] Status {status}')
            ui.key('esc')

        execute('tcc -shared -o /math.k64 /x.c -lunicode', 'TCC: /math.k64')
        volume = ktcc['Fat32'](disk.read_bytes(), long_names=True)
        check_library(volume.read('/MATH.K64'), volume.read('/MATH.DEF'))
        print('PASS K64LIB03 exports, initialized pointer relocation and Unicode dependency')

        execute('tcc -shared -o /math.k64 /bad.c', 'tcc: error:', 1)
        after = ktcc['Fat32'](disk.read_bytes(), long_names=True)
        for path in ('/MATH.K64', '/MATH.DEF'):
            assert after.read(path) == volume.read(path), path
        execute('tcc -o /a.bin /main.c /math.def', 'TCC: /a.bin')
        execute('term --exec /a.bin', 'KTCC shared OK')
        print('PASS failed shared link preserves both files, guest data imports and per-process BSS')

        # Reconstruct the imports from the loaded module. A basename here
        # would incorrectly direct the second client to /LIB/MATH.K64.
        execute('tcc -o /gen.bin /gen.c', 'TCC: /gen.bin')
        execute('term --exec /gen.bin /math.k64 /other.def')
        regenerated = ktcc['Fat32'](disk.read_bytes(), long_names=True)
        check_library(regenerated.read('/MATH.K64'), regenerated.read('/OTHER.DEF'))
        assert regenerated.read('/MATH.DEF') == volume.read('/MATH.DEF')
        execute('tcc -MD -o /b.bin /main.c /other.def', 'TCC: /b.bin')
        rule = ktcc['Fat32'](disk.read_bytes(), long_names=True).read('/B.D').upper().split()
        assert rule[0] == b'/B.BIN:' and b'/OTHER.DEF' in rule and b'/MATH.DEF' not in rule, rule
        execute('term --exec /b.bin', 'KTCC shared OK')
    print('PASS guest defgen preserves the absolute module path and links an independent client')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir', type=Path, default=ROOT / 'build/fasm2')
    args = parser.parse_args()
    with tempfile.TemporaryDirectory(prefix='k64-shared.', dir='/tmp') as tmp:
        check(Path(tmp), args.bin_dir.resolve())
