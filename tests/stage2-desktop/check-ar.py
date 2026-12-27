#!/usr/bin/env python3
"""Exercise native ar and consume an indexed long-name archive from KTCC."""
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
MAGIC = b'!<arch>\n'
LIBRARY = '/LIB/LIBPROOF.A'
LONG = 'very_long_answer_name.o'


def member(name, data):
    header = f'{name:16}{0:<12}{0:<6}{0:<6}{"100644":8}{len(data):<10}\x60\n'
    return header.encode() + data + (b'\n' if len(data) % 2 else b'')


def inspect(image):
    """Independently check header alignment, GNU name offsets and BE symbol map."""
    assert image.startswith(MAGIC)
    pos, offsets, entries, strings, index = 8, {}, [], b'', None
    while pos < len(image):
        h = image[pos:pos+60]
        assert h[58:] == b'\x60\n' and not pos % 2
        name = h[:16].decode().rstrip()
        size = int(h[48:58])
        data = image[pos+60:pos+60+size]
        assert len(data) == size
        if name == '/':
            assert pos == 8
            index = data
        elif name == '//':
            assert not strings and not entries
            strings = data
        else:
            if name.startswith('/'):
                offset = int(name[1:])
                assert not offset or strings[offset-1] == 10
                name = strings[offset:strings.index(b'/\n', offset)].decode()
                assert len(name) > 15 or '/' in name
            else:
                assert name.endswith('/')
                name = name[:-1]
            entries.append((name, data))
            offsets[pos] = name
        pos += 60 + size
        if size % 2:
            assert image[pos:pos+1] == b'\n'
            pos += 1
    assert pos == len(image)
    assert bool(strings) == any(len(name) > 15 or '/' in name for name, _ in entries)
    if index is None:
        return entries, None
    n, = struct.unpack_from('>I', index)
    targets = struct.unpack_from(f'>{n}I', index, 4)
    names = index[4+n*4:].split(b'\0')
    assert len(names) == n+1 and not names[-1]
    return entries, [(name.decode(), offsets[target]) for name, target in zip(names, targets)]


def check(work, bin_dir, ar_bin):
    files = fixture_manifest(builder, ROOT / 'user/desktop-manifest.json')
    apps = ('/PROGRAMS/RUN.BIN', '/PROGRAMS/TERM.BIN', '/PROGRAMS/TCC.BIN', '/PROGRAMS/AR.BIN')
    manifest = {p: f for p, f in files.items() if '/TCC/INCLUDE/' in p or p in apps}
    if ar_bin:
        manifest['/PROGRAMS/AR.BIN'] = ar_bin.resolve()
    sdk_library = Path(files['/KOLIBRIOS/DEVELOP/TCC/LIB/LIBC.A']).read_bytes()
    sdk_members, sdk_exports = inspect(sdk_library)
    broken_object = bytearray(sdk_members[0][1])
    struct.pack_into('<Q', broken_object, 40, 0xffffffffffffffc0)
    sources = {
        '/SEED.C': b'long seed(long n) { return n*2; }\n',
        '/VERY_LONG_ANSWER_NAME.C': b'long seed(long); long answer(long n) { return seed(n)+4; }\n',
        '/NEW.C': b'long seed(long n) { return n*3; } long bonus = 9;\n',
        '/MAIN.C': b'''#include <stdio.h>
            long answer(long);
            int main(void) {
                if (answer(19)!=42) return 1;
                puts("Archive link OK");
                return 0;
            }
        ''',
        '/LIB/KEEP': b'x',
        '/ALT/INFO.TXT': b'first note\n',
        '/DOC/INFO.TXT': b'second note\n',
        '/BAD.O': b'\x7fELF\x02\x01\x01',
        '/SDK.A': sdk_library,
        '/LOCKED.A': MAGIC + member('readme/', b'original'),
        '/BROKEN.O': broken_object,
        '/EMPTY.A': MAGIC + member('empty.txt/', b''),
        '/BAD.A': MAGIC + member('/', struct.pack('>II', 1, 9)+b'bad\0') + member('x/', b'data'),
        '/SELF.A': (MAGIC + member('info.txt/', b'first') + member('info.txt/', b'overwrite')
                    + member('self.a/', b'first') + member('self.a/', b'overwrite')),
        '/EVIL.A': MAGIC + member('../escape/', b'bad'),
        '/BROKEN.A': MAGIC + member('//', b'long_name_start_here/\n') + member('/1', b'x'),
    }
    for i, (name, source) in enumerate(sources.items()):
        path = work / f'source-{i}'
        path.write_bytes(source)
        manifest[name] = path
    disk = work / 'disk.img'
    writable = ('/SDK.A', '/BAD.A', '/EVIL.A', '/BROKEN.A')
    disk.write_bytes(builder['build_image'](manifest=manifest, include_roms=False,
                                            writable_paths=writable)[0])

    def volume():
        return ktcc['Fat32'](disk.read_bytes(), long_names=True)

    def library():
        return volume().read(LIBRARY)

    with setup['machine'](work / 'vm', bin_dir, disk, pcie=True):
        ui, run, line, _ = ktcc['compiler_session'](work / 'vm', disk)

        def execute(command, *expected, status=0):
            run(command)
            for text in expected:
                line(text)
            line(f'[Program exited] Status {status}')
            ui.key('esc')

        execute('tcc -c /seed.c /very_long_answer_name.c', 'TCC: /seed.o', 'TCC: /'+LONG)
        execute('ar rcS /lib/libproof.a /seed.o /'+LONG)
        first = volume()
        objects = [('seed.o', first.read('/SEED.O')), (LONG, first.read('/'+LONG.upper()))]
        assert inspect(first.read(LIBRARY)) == (objects, None)
        execute('ar s /lib/libproof.a')
        assert inspect(library()) == (objects, [('seed', 'seed.o'), ('answer', LONG)])
        execute('ar t /lib/libproof.a', 'seed.o', LONG)
        execute('ar mv /lib/libproof.a seed.o', 'm - seed.o')
        assert inspect(library()) == (objects[::-1], [('answer', LONG), ('seed', 'seed.o')])
        execute('tcc /main.c -L/lib -lproof -o /test.bin', 'TCC: /test.bin')
        execute('term --exec /test.bin', 'Archive link OK')
        execute('ar -m -i '+LONG+' /lib/libproof.a seed.o')
        assert inspect(library()) == (objects, [('seed', 'seed.o'), ('answer', LONG)])
        print('PASS unindexed creation, long names, move to end, insert before and KTCC linking')

        execute('tcc -c /new.c -o /alt/seed.o', 'TCC: /alt/seed.o')
        execute('ar rv /lib/libproof.a /alt/seed.o', 'r - seed.o')
        new = volume().read('/ALT/SEED.O')
        members, exports = inspect(library())
        assert new != objects[0][1] and members == [('seed.o', new), objects[1]]
        assert sorted(exports) == [('answer', LONG), ('bonus', 'seed.o'), ('seed', 'seed.o')]
        first_note = ('info.txt', b'first note\n')
        second_note = ('info.txt', b'second note\n')
        reverse_exports = exports[-1:] + exports[:-1]
        # GNU ar looks up the anchor separately for each argument. Inserting
        # after it puts the last input closest to it, before preserves order.
        execute('ar rb seed.o /lib/libproof.a /alt/info.txt /'+LONG)
        assert inspect(library()) == ([first_note] + members[::-1], reverse_exports)
        execute('ar -r -a '+LONG+' /lib/libproof.a /alt/info.txt /alt/seed.o')
        assert inspect(library()) == (members[::-1] + [first_note], reverse_exports)
        execute('ar ma seed.o /lib/libproof.a '+LONG+' info.txt')
        assert inspect(library()) == ([members[0], first_note, members[1]], exports)
        execute('ar mbS absent.o /lib/libproof.a info.txt')
        assert inspect(library()) == (members + [first_note], None)
        execute('ar d /lib/libproof.a info.txt')
        assert inspect(library()) == (members, exports)
        print('PASS positioned replacement and insertion, repeated anchor lookup and missing-anchor append')

        execute('ar q /lib/libproof.a /alt/info.txt /doc/info.txt /alt/info.txt')
        duplicate = library()
        assert inspect(duplicate) == (members + [first_note, second_note, first_note], exports)
        execute('ar -xv -N 2 /lib/libproof.a info.txt', 'x - info.txt')
        assert volume().read('/INFO.TXT') == second_note[1]
        execute('ar xN 3 /lib/libproof.a info.txt seed.o', 'ar: no such member', status=1)
        execute('ar xN 2 /self.a info.txt self.a', 'ar: would replace archive', status=1)
        assert volume().read('/INFO.TXT') == second_note[1]
        execute('ar dN 2 /lib/libproof.a info.txt seed.o', 'ar: no such member', status=1)
        assert library() == duplicate
        execute('ar dNv 2 /lib/libproof.a info.txt info.txt', 'd - info.txt')
        assert inspect(library()) == (members + [first_note], exports)
        execute('ar q /lib/libproof.a /doc/info.txt')
        assert inspect(library()) == (members + [first_note, second_note], exports)
        execute('ar p /lib/libproof.a info.txt', 'first note')
        execute('ar d /lib/libproof.a info.txt')
        assert inspect(library()) == (members + [('info.txt', b'second note\n')], exports)
        execute('ar xv /lib/libproof.a info.txt', 'x - info.txt')
        assert volume().read('/INFO.TXT') == b'second note\n'
        execute('ar d /lib/libproof.a '+LONG)
        before = library()
        members, exports = inspect(before)
        assert members == [('seed.o', new), ('info.txt', b'second note\n')]
        assert sorted(exports) == [('bonus', 'seed.o'), ('seed', 'seed.o')]
        print('PASS replacement, append, duplicate selection, extraction and index updates')

        execute('ar -s /sdk.a')
        sdk_rebuilt = volume().read('/SDK.A')
        assert inspect(sdk_rebuilt) == (sdk_members, sdk_exports)
        execute('ar sD /sdk.a')
        assert volume().read('/SDK.A') == sdk_rebuilt
        execute('ar x /sdk.a')
        extracted = volume()
        for name, data in sdk_members:
            assert extracted.read('/'+name.upper()) == data
        execute('ar x /empty.a')
        assert volume().read('/EMPTY.TXT') == b''
        print('PASS deterministic SDK libc.a reindexing and byte-exact binary and empty file extraction')

        execute('ar r /lib/libproof.a /bad.o', 'ar: invalid ELF64 object', status=1)
        assert library() == before
        execute('ar r /lib/libproof.a /broken.o', 'ar: invalid ELF64 object', status=1)
        assert library() == before
        execute('ar d /lib/libproof.a seed.o absent.o', 'ar: no such member', status=1)
        assert library() == before
        for args, diagnostic in (
                ('m /lib/libproof.a seed.o absent.o', 'ar: no such member'),
                ('ri info.txt /lib/libproof.a /alt/seed.o /absent.o', 'ar: cannot read'),
                ('dN 0 /lib/libproof.a info.txt', 'ar: invalid occurrence'),
                ('dN 2x /lib/libproof.a info.txt', 'ar: invalid occurrence'),
                ('dN 999999999999 /lib/libproof.a seed.o', 'ar: invalid occurrence'),
                ('mN 1 /lib/libproof.a info.txt', 'Usage: ar'),
                ('rab seed.o /lib/libproof.a /alt/info.txt', 'Usage: ar')):
            execute('ar '+args, diagnostic, status=1)
            assert library() == before
        for op, path in (('s', '/bad.a'), ('x', '/evil.a'), ('r', '/broken.a')):
            execute(f'ar {op} {path}', 'ar: invalid archive', status=1)
            assert volume().read(path.upper()) == sources[path.upper()]
        execute('ar s /locked.a', 'ar: cannot commit archive', status=1)
        assert volume().read('/LOCKED.A') == sources['/LOCKED.A']
        print('PASS malformed archives, invalid ELF, missing members and read-only target protection')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir', type=Path, default=ROOT / 'build/fasm2')
    parser.add_argument('--ar-bin', type=Path)
    args = parser.parse_args()
    with tempfile.TemporaryDirectory(prefix='k64-ar.', dir='/tmp') as tmp:
        check(Path(tmp), args.bin_dir.resolve(), args.ar_bin)
