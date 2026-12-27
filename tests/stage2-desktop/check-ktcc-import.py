#!/usr/bin/env python3
"""Link native K64 modules from guest C and check the loader on two CPUs."""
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
UNICODE_DEF = '/KOLIBRIOS/DEVELOP/TCC/LIB/UNICODE.DEF'


def check_imports(image, base64):
    magic, header, entry, flags, deps, count, end, reserved = struct.unpack_from(
        '<8sIIQIIII', image)
    assert (magic, header, flags, reserved) == (b'K64APP01', 40, 3, 0)
    assert (deps, count) == (2, 5), (deps, count)
    records = header + deps * 4
    strings = records + count * 12
    assert strings < end <= 4096
    startup = (end + 15) & ~15
    assert entry == startup + 40 and startup + 224 <= len(image)

    def string(rva):
        assert strings <= rva < end
        return image[rva:image.index(b'\0', rva, end)].decode('ascii')

    paths = [string(p).upper() for p in struct.unpack_from(f'<{deps}I', image, header)]
    assert set(paths) == {base64, '/LIB/UNICODE.K64'}, paths
    imports = set()
    lowest = end
    for i in range(count):
        patch, index, symbol = struct.unpack_from('<III', image, records + i * 12)
        assert lowest <= patch <= len(image) - 8 and patch % 8 == 0
        assert image[patch:patch + 8] == bytes(8)
        lowest = patch + 8
        assert index < deps
        target = symbol & 0x7fffffff if symbol & 0x80000000 else string(symbol)
        imports.add((paths[index], target))
    assert imports == {(base64, 'base64_encode'), (base64, 'base64_decode'), (base64, 0),
                       ('/LIB/UNICODE.K64', 'utf8.count_codepoints'),
                       ('/LIB/UNICODE.K64', 'utf8.count_graphemes')}, imports


def check(work, bin_dir):
    files = fixture_manifest(builder, ROOT / 'user/desktop-manifest.json')
    paths = ('/PROGRAMS/RUN.BIN', '/PROGRAMS/TERM.BIN', '/PROGRAMS/TCC.BIN',
             '/LIB/BASE64.K64', '/LIB/UNICODE.K64', UNICODE_DEF)
    manifest = {p: f for p, f in files.items() if '/TCC/INCLUDE/' in p or p in paths}
    manifest['/I.C'] = HERE / 'ktcc-import.c'
    # Eight independent paths require all eight slots. Every invocation
    # consumes a distinct import cell, including those beyond slot four.
    wide = work / 'wide.c'
    wide.write_text('#include <stdio.h>\n' +
                    ''.join(f'extern long f{i}(const char *);\n' for i in range(8)) +
                    'int main(void) {\n' +
                    ''.join(f'if(f{i}("import")!=6) return {i+1};\n' for i in range(8)) +
                    'puts("Eight imports OK"); return 0; }\n')
    manifest['/W.C'] = wide
    for i in range(8):
        path = work / f'{i}.def'
        path.write_text(f'LIBRARY u{i}.k64\nEXPORTS\nf{i}=utf8.count_codepoints\n')
        manifest[f'/{i}.DEF'] = path
        manifest[f'/LIB/U{i}.K64'] = files['/LIB/UNICODE.K64']

    # An unused export and a wholly unused module must never reach the
    # loader. Neither exists, so either mistake would prevent startup.
    definition = ('LIBRARY BASE64.K64\r\n\r\nEXPORTS\r\n'
                  'encode_alias=base64_encode\r\n'
                  'encode_ordinal @0 NONAME\r\n'
                  'base64_decode\r\n'
                  'never_called\r\n')
    definitions = {
        'b.def': definition,
        'u.def': 'LIBRARY ABSENT.K64\nEXPORTS\nunused_function\n',
        'bad.def': definition.replace('@0', '@256'),
        'g.def': definition.replace('BASE64.K64', '/LIB/GONE.K64'),
    }
    for name, data in definitions.items():
        (work / name).write_bytes(data.encode('ascii'))
        manifest['/' + name.upper()] = work / name
    disk = work / 'disk.img'
    disk.write_bytes(builder['build_image'](manifest=manifest, include_roms=False)[0])
    with setup['machine'](work / 'vm', bin_dir, disk, pcie=True):
        ui, run, line, _ = ktcc['compiler_session'](work / 'vm', disk)

        def execute(command, expected, status=0):
            run(command)
            line(expected)
            line(f'[Program exited] Status {status}')
            ui.key('esc')

        execute('tcc -Werror -c /i.c', 'TCC: /i.o')
        execute('tcc /i.o /g.def -lunicode -o /gone.bin', 'TCC: /gone.bin')
        execute('tcc -MD /i.o /b.def /u.def -lunicode -o /test.bin', 'TCC: /test.bin')
        volume = ktcc['Fat32'](disk.read_bytes(), long_names=True)
        check_imports(volume.read('/GONE.BIN'), '/LIB/GONE.K64')
        image = volume.read('/TEST.BIN')
        check_imports(image, '/LIB/BASE64.K64')
        rule = volume.read('/TEST.D').upper()
        assert rule.startswith(b'/TEST.BIN:')
        for path in ('/I.O', '/B.DEF', '/U.DEF', UNICODE_DEF):
            assert path.encode() in rule.split(), (path, rule)
        print('PASS K64APP01 import metadata, aliases, ordinal zero and .def dependencies')

        execute('tcc -MD /i.o /bad.def -lunicode -o /test.bin', 'tcc: error:', 1)
        after = ktcc['Fat32'](disk.read_bytes(), long_names=True)
        for path in ('/TEST.BIN', '/TEST.D'):
            assert after.read(path) == volume.read(path), path
        execute('term --exec /test.bin', 'KTCC imports OK')
        defs = ' '.join(f'/{i}.def' for i in range(8))
        execute('tcc /w.c -o /w.bin ' + defs, 'TCC: /w.bin')
        execute('term --exec /w.bin', 'Eight imports OK')
        print('PASS eight simultaneously imported module paths')
    print('PASS guest KTCC calls and function pointers, missing module and invalid definition')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir', type=Path, default=ROOT / 'build/fasm2')
    args = parser.parse_args()
    with tempfile.TemporaryDirectory(prefix='k64-import.', dir='/tmp') as tmp:
        check(Path(tmp), args.bin_dir.resolve())
