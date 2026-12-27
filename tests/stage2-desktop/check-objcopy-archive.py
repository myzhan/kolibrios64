#!/usr/bin/env python3
"""Transform native static libraries in the guest and link through their rebuilt maps."""
import argparse
import os
from pathlib import Path
import runpy
import struct
import subprocess
import tempfile

from fixture_manifest import fixture_manifest

HERE = Path(__file__).resolve().parent
ar = runpy.run_path(str(HERE / 'check-ar.py'))
symbols = runpy.run_path(str(HERE / 'check-objcopy-symbols.py'))
ROOT, setup, ktcc, builder = (ar[n] for n in ('ROOT', 'setup', 'ktcc', 'builder'))
MAGIC, member, inspect = (ar[n] for n in ('MAGIC', 'member', 'inspect'))
elf, SECTION = symbols['inspect'], symbols['SECTION']
LONG = ar['LONG']


def sections(data):
    off, = struct.unpack_from('<Q', data, 40)
    entries = list(SECTION.iter_unpack(data[off:]))
    table, = struct.unpack_from('<H', data, 62)

    def payload(s):
        return data[s[4]:s[4]+s[5]]

    names = payload(entries[table])
    return {names[s[0]:names.index(0, s[0])].decode(): payload(s) for s in entries}


def check(work, bin_dir):
    files = fixture_manifest(builder, ROOT / 'user/desktop-manifest.json')
    apps = ('RUN', 'TERM', 'OBJCOPY', 'STRIP', 'TCC', 'AR')
    manifest = {k: files[k] for k in (f'/PROGRAMS/{a}.BIN' for a in apps)}
    fork = Path(os.environ.get('FASM2_DIR', ROOT.parent / 'fasm2')).resolve()
    assembler = os.environ.get('FASMG', fork / 'build/fasm2-bootstrap/fasmg-macos-x64')
    runner = work / 'archive.bin'
    subprocess.run([assembler, "-iInclude 'fasm2.inc'", HERE / 'objcopy-archive.asm', runner],
                   env=dict(os.environ, INCLUDE=str(fork / 'include')), check=True)
    manifest['/ARCHIVE.BIN'] = runner
    sdk = Path(files['/KOLIBRIOS/DEVELOP/TCC/LIB/LIBC.A']).read_bytes()
    obj = symbols['fixture']()
    record = member('test.o/', obj)
    plain = MAGIC+record+member('test.o/', obj)+member('nothing/', b'')
    # A valid but stale map must be regenerated from the new symbols.
    # The first object includes a non-default timestamp, uid, gid and mode.
    special = b'1234        12    34    100755  '
    assert len(special) == 32
    stale = member('/', struct.pack('>II', 1, 82)+b'stale\0')
    mixed = MAGIC+stale+record[:16]+special+record[48:]+member('other.obj/', symbols['coff_fixture']())
    sources = {
        '/SEED.C': b'long bias=4; long seed(long n) { return n*2+bias; }\n',
        '/VERY_LONG_ANSWER_NAME.C': b'long seed(long); long answer(long n) { return seed(n)+1; }\n',
        # Eager extraction or an index pointing at the wrong member fails the link.
        '/UNUSED.C': b'long missing(void); long omit(void) { return missing(); }\n',
        '/MAIN.C': b'long api_calculate(long); int main(void) { return api_calculate(19)!=43; }\n',
        '/NAMES': b'seed scale\nanswer calculate\n',
        '/LIB/KEEP': b'x',
        '/NOTE.TXT': b'first',
        '/DOC/NOTE.TXT': b'second note\n',
        '/SDK.A': sdk,
        '/PLAIN.A': plain,
        '/MIXED.A': mixed,
        '/EMPTY.A': MAGIC,
        '/LOCKED.A': mixed,
        '/SAFE': b'untouched',
        '/BADMAP.A': MAGIC+member('/', struct.pack('>II', 1, 83)+b'wrong\0')+record,
        '/BADREL.A': MAGIC+record+member('bad.o/', symbols['fixture'](bad=True)),
        '/LATE.A': MAGIC+record+member('bad.o/', b'\x7fELF\x02\x01\x01'),
        '/LONG.A': MAGIC+member('//', b'very_long_object_name.o/\n')+member('/1', obj),
        '/BADPAD.A': MAGIC+member('note/', b'foo')[:-1]+b'x',
        '/SHORT.A': MAGIC+record[:-1],
        '/ESCAPE.A': MAGIC+member('../file/', obj),
        '/THIN.A': b'!<thin>\n'+record,
        '/BADSTR.A': MAGIC+member('/', struct.pack('>II', 1, 82)+b'no-nul')+record,
        '/UNKNOWN.A': MAGIC+stale+member('bad.o/', b'not an indexed object'),
    }
    for i, (name, data) in enumerate(sources.items()):
        path = work / f'source-{i}'
        path.write_bytes(data)
        manifest[name] = path
    disk = work / 'disk.img'
    writable = ('/SDK.A', '/PLAIN.A', '/SAFE', '/BADREL.A')
    disk.write_bytes(builder['build_image'](manifest=manifest, include_roms=False,
                                            writable_paths=writable)[0])
    art = work / 'vm'
    with setup['machine'](art, bin_dir, disk, pcie=True):
        _, run, line, _ = ktcc['compiler_session'](art, disk, timeout=65)
        run('term --exec /archive.bin')
        line('[Program exited] Status 0')
    volume = ktcc['Fat32'](disk.read_bytes(), long_names=True)
    read = volume.read
    original, _ = inspect(read('/IN.A'))
    assert [name for name, data in original] == ['seed.o', 'note.txt', LONG, 'unused.o', 'note.txt']
    assert original[1][1] == sources['/NOTE.TXT'] and original[-1][1] == sources['/DOC/NOTE.TXT']
    exports = [('api_scale', 'seed.o'), ('api_calculate', LONG), ('api_omit', 'unused.o')]

    def renamed(name):
        return 'api_'+{'seed': 'scale', 'answer': 'calculate'}.get(name, name) if name else ''

    for path in ('/EDIT.A', '/LIB/LIBPROOF.A'):
        objects, index = inspect(read(path))
        assert index == exports, (path, index)
        for (name, old), (newname, data) in zip(original, objects, strict=True):
            assert name == newname
            if name == 'note.txt':
                assert data == old
                continue
            entries, refs = elf(data)
            old_refs = elf(old)[1]
            assert refs == [(off, kind, renamed(label), add) for off, kind, label, add in old_refs]
            assert refs and sections(old)['.text'] == sections(data)['.text']
            if name == 'seed.o':
                bindings = {s[0]: s[1] for s in entries}
                assert bindings['api_scale'] == 2 and bindings['api_bias'] == 0
    assert read('/GO.BIN')[:8] == b'K64APP01'
    print('PASS KTCC + ar, objcopy rename and binding, strip, long names, lazy -L/-l link and execution')
    stripped, index = inspect(read('/ALL.A'))
    assert index is None
    for (name, old), (newname, data) in zip(original, stripped, strict=True):
        assert name == newname
        if name.endswith('.o'):
            names = sections(data)
            assert '.symtab' not in names and not any(k.startswith('.rela') for k in names)
        else:
            assert old == data
    for path, note in (('/ADD.A', '/NOTE.TXT'), ('/UPDATE.A', '/DOC/NOTE.TXT')):
        objects, index = inspect(read(path))
        assert index == inspect(read('/IN.A'))[1]
        for (name, old), (newname, data) in zip(original, objects, strict=True):
            assert name == newname
            if name.endswith('.o'):
                assert sections(data)['.payload'] == sources[note] and elf(data)[1] == elf(old)[1]
            else:
                assert data == old
    before, directory = inspect(sdk)
    after, index = inspect(read('/SDK.A'))
    assert index == directory and [n for n, _ in after] == [n for n, _ in before]
    assert inspect(read('/PLAIN.A'))[1] is None
    assert read('/COPY.A') == MAGIC
    print('PASS SDK libc.a map, unindexed and empty archives, duplicate data, section updates and strip-all')
    meta = read('/META.A')
    det = read('/DET.A')
    objects, index = inspect(meta)
    assert inspect(det) == (objects, index)
    members = [(name, 'test.o') for name, bind, typ, _, sec, _, _ in elf(objects[0][1])[0]
               if bind in (1, 2) and sec and typ not in (3, 4)]
    assert index == members+[('lib_self', 'other.obj')], index
    assert all(name.startswith('lib_') for name, _ in index)
    assert special in meta and special not in det and det == read('/AGAIN.A')
    for path, data in sources.items():
        if path not in ('/SDK.A', '/PLAIN.A'):
            assert read(path) == data, path
    print('PASS stale map rebuilt for ELF64/COFF, deterministic metadata, invalid inputs and write protection')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir', type=Path, default=ROOT / 'build/fasm2')
    args = parser.parse_args()
    with tempfile.TemporaryDirectory(prefix='k64-objcopy-archive.', dir='/tmp') as tmp:
        check(Path(tmp), args.bin_dir.resolve())
