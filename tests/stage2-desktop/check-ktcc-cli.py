#!/usr/bin/env python3
"""Exercise KTCC list files, independent compilation and partial links in the guest."""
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


def globals_in(image):
    assert image[:7] == b'\x7fELF\x02\x01\x01'
    assert struct.unpack_from('<HH', image, 16) == (1, 62)
    offset, = struct.unpack_from('<Q', image, 40)
    sections = list(struct.iter_unpack('<IIQQQQIIQQ', image[offset:]))
    symbols, = [section for section in sections if section[1] == 2]
    strings = sections[symbols[6]][4]
    result = {}
    for pos in range(symbols[4], symbols[4] + symbols[5], symbols[9]):
        name, info, _, index = struct.unpack_from('<IBBH', image, pos)
        if info >> 4:
            start = strings + name
            result[image[start:image.index(b'\0', start)].decode()] = index
    assert '__k64_start' not in result
    return result


def check(work, bin_dir):
    files = fixture_manifest(builder, ROOT / 'user/desktop-manifest.json')
    apps = ('/PROGRAMS/RUN.BIN', '/PROGRAMS/TERM.BIN', '/PROGRAMS/TCC.BIN')
    manifest = {p: f for p, f in files.items() if '/TCC/INCLUDE/' in p or p in apps}
    sources = {
        '/batch.txt': '\ufeff ; options in another file\r\n  @/opts.txt  \r\n\r\n-c\r\n/a.c\r\n/b.c',
        '/opts.txt': '-nostdinc\n-isystem\n/config x\n-I/local\n-DVALUE=10\n-Werror\n',
        '/config x/pick.h': '#error higher priority -I directory was ignored\n',
        '/local/pick.h': '#define FIRST 16\n',
        '/config x/final.h': '#define SECOND 2\n',
        '/a.c': '''
            #include <pick.h>
            #define LEAK 1
            static long counter = FIRST;
            long base = VALUE;
            long eval(void) { return ++counter + base; }
        ''',
        '/b.c': '''
            #include <final.h>
            #if defined(LEAK) || VALUE != 10
            #error translation unit isolation failed
            #endif
            static long counter = SECOND;
            extern long residue;
            long eval(void), missing_fn(long);
            long get(void) { return missing_fn(eval() + counter + residue); }
        ''',
        '/extra.c': 'long residue = 1;\n',
        '/last.c': '''
            #include <stdio.h>
            long get(void);
            long missing_fn(long x) { return x + 12; }
            int main(void) {
                if (get() != 42 || get() != 43) return 1;
                puts("partial link OK");
                return 0;
            }
        ''',
        '/sdk/include/reloc.h': '#define HELLO 21\n',
        '/reloc.c': '#include <reloc.h>\nint answer = HELLO;\n',
        '/loop.txt': '@/./LOOP.TXT\n',
        '/bad.txt': '-c\n/a.c\x00\n',
        '/overwrite.txt': '-c\n/extra.c\n-o\n/overwrite.txt\n',
    }
    for i, (name, source) in enumerate(sources.items()):
        path = work / f'source-{i}'
        path.write_bytes(source.encode())
        manifest[name.upper()] = path
    disk = work / 'disk.img'
    disk.write_bytes(builder['build_image'](manifest=manifest, include_roms=False)[0])

    def volume():
        return ktcc['Fat32'](disk.read_bytes(), long_names=True)

    with setup['machine'](work / 'vm', bin_dir, disk, pcie=True):
        ui, run, line, _ = ktcc['compiler_session'](work / 'vm', disk)

        def execute(command, *expected, status=0):
            run(command)
            for text in expected:
                line(text)
            line(f'[Program exited] Status {status}')
            ui.key('esc')

        execute('tcc -B/sdk -I/local -print-search-dirs', 'install: /sdk',
                '  /local', '  /sdk/INCLUDE', '  /sdk/LIB')
        execute('tcc -B /sdk -c /reloc.c', 'TCC: /reloc.o')
        assert globals_in(volume().read('/RELOC.O'))['answer']
        execute('tcc -nostdinc -c /last.c', '/last.c:', status=1)
        execute('tcc @/batch.txt -MD', 'TCC: /a.o', 'TCC: /b.o')
        first = volume()
        a = globals_in(first.read('/A.O'))
        b = globals_in(first.read('/B.O'))
        assert a['eval'] and 'get' not in a and 'counter' not in a
        assert b['get'] and not b['eval'] and not b['residue'] and 'base' not in b
        rules = [first.read(path).lower() for path in ('/A.D', '/B.D')]
        for name, other, rule in zip((b'a', b'b'), (b'b', b'a'), rules):
            assert rule.startswith(b'/' + name + b'.o:'), rule
            assert b'/' + name + b'.c' in rule and b'/' + other + b'.c' not in rule, rule
            assert b'/batch.txt' in rule and b'/opts.txt' in rule, rule
        assert b'/local/pick.h' in rules[0] and b'final.h' not in rules[0], rules
        assert b'/config\\ x/final.h' in rules[1] and b'pick.h' not in rules[1], rules
        execute('tcc @/batch.txt -MD -MF /all.mk', 'TCC: /b.o')
        assert volume().read('/ALL.MK').lower() == b''.join(rules)
        print('PASS nested KTCC lists, include precedence, -B, -nostdinc, separate and combined rules')

        execute('tcc -r /a.o /b.o /extra.c -MD -o /pair.o', 'TCC: /pair.o')
        second = volume()
        pair = globals_in(second.read('/PAIR.O'))
        assert all(pair[name] for name in ('eval', 'get', 'base', 'residue')), pair
        assert pair['missing_fn'] == 0, pair
        deps = second.read('/PAIR.D').lower()
        assert all(name in deps for name in (b'/pair.o:', b'/a.o', b'/b.o', b'/extra.c')), deps
        execute('tcc -r /a.o /a.o -o /pair.o', 'tcc: error:', status=1)
        assert volume().read('/PAIR.O') == second.read('/PAIR.O')
        execute('tcc /pair.o /last.c -o /test.bin', 'TCC: /test.bin')
        execute('term --exec /test.bin', 'partial link OK')
        print('PASS ELF64 partial link, deferred externals, duplicate definitions and final execution')

        execute('tcc @/loop.txt', 'tcc: error: recursive list', status=1)
        execute('tcc @/bad.txt', 'tcc: error: NUL in list', status=1)
        execute('tcc @/overwrite.txt', 'tcc: error: output would replace', status=1)
        execute('tcc -c /extra.c /EXTRA.C', 'tcc: error: duplicate output', status=1)
        execute('tcc @/batch.txt -o /pair.o', 'tcc: error: multiple files', status=1)
        execute('tcc @/batch.txt -MD -MF /b.o', 'tcc: error: dependency file', status=1)
        after = volume()
        for path in ('/PAIR.O', '/A.O', '/B.O', '/OVERWRITE.TXT'):
            assert after.read(path) == second.read(path), path
        print('PASS recursive and malformed lists, ambiguous outputs and dependency collision checks')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir', type=Path, default=ROOT / 'build/fasm2')
    args = parser.parse_args()
    with tempfile.TemporaryDirectory(prefix='k64-cli.', dir='/tmp') as tmp:
        check(Path(tmp), args.bin_dir.resolve())
