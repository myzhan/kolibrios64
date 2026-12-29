#!/usr/bin/env python3
"""Check --extract-symbol without losing section identity or archive references."""
import argparse
from pathlib import Path
import runpy
import struct
import subprocess
import tempfile

HERE = Path(__file__).resolve().parent
group = runpy.run_path(str(HERE/'check-objcopy-group.py'))
coff = runpy.run_path(str(HERE/'check-objcopy-coff.py'))
suite, COPY, STRIP = (coff[key] for key in ('suite', 'COPY', 'STRIP'))
symbols = group['suite']['symbols']
Object = group['Object']
EXTRACT = COPY+'--extract-symbol '


def check_elf(src, data):
    out = Object(data)
    assert struct.unpack_from('<QQ', data, 24) == (0, 0)
    assert struct.unpack_from('<HH', data, 54) == (0, 0)
    retained = [i for i, h in enumerate(src.headers) if h[1] != 4]
    remap = {old: new for new, old in enumerate(retained)}
    assert out.names == [src.names[i] for i in retained]
    assert out.syms == [(*s[:4], remap.get(s[4], s[4]), *s[5:]) for s in src.syms]
    assert out.groups == {name: (remap[i], flag, [remap[m] for m in members if m in remap])
                          for name, (i, flag, members) in src.groups.items()}
    for i, orig in enumerate(retained):
        h = out.headers[i]
        assert h[1:4] == src.headers[orig][1:4], out.names[i]
        if h[1] not in (2, 3, 17):
            assert h[5] == 0, out.names[i]
    return out


def check_coff(src, data, big):
    head, width, directory = (56, 20, 48) if big else (20, 18, 8)
    assert coff['DATA'] not in data
    assert data[:directory] == src[:directory]
    for i in range(4):
        off = head+40*i
        assert data[off:off+8] == src[off:off+8]
        assert data[off+8:off+36] == bytes(28)
        assert data[off+36:off+40] == src[off+36:off+40]
    # Verify both weak fallback and associative COMDAT survive, and
    # the section definitions carry no stale lengths, counts or checksums.
    old, count = struct.unpack_from('<II', src, directory)
    pos, new_count = struct.unpack_from('<II', data, directory)
    assert count == new_count == 11
    table = bytearray(src[old:])
    for i in (3, 5):
        table[width*i:width*i+12] = bytes(12)
    assert data[pos:] == table


def check(work, bin_dir, tools):
    files = suite['fixture_manifest'](suite['builder'], suite['ROOT']/'user/desktop-manifest.json')
    extra = {p: files[p] for p in ('/PROGRAMS/OBJCOPY.BIN', '/PROGRAMS/STRIP.BIN')}
    sources, unit, guard, _ = group['fixtures'](work)
    src = {p: sources[p] for p in ('/UNIT.O', '/UNITS.A', '/LATE.A')}
    raw = b'original-resource-contents'
    imp = b'answer\0native.dll\0'
    record = struct.pack('<HHHHIIHH', 0, 65535, 0, 0x8664, 0, len(imp), 0, 4)+imp
    src.update({'/SYM.O': symbols['fixture'](), '/BAD.O': symbols['fixture'](bad=True),
                '/A.OBJ': coff['obj'](4, False), '/B.OBJ': coff['obj'](4, True),
                '/BAD.OBJ': coff['obj'](4, True, reference=3),
                '/IMPORT.A': group['MAGIC']+group['member']('a.obj/', record),
                '/NOTE': raw, '/MAIN.C': b'extern char _binary__note_size; '
                    b'char *size = &_binary__note_size; int main(void) {return (long)size;}'})
    cases = [
        (EXTRACT+'/unit.o /empty.o', 0),
        (EXTRACT+'/units.a /empty.a', 0),
        (EXTRACT+'--set-start 777 --dump-section .data=/dump /sym.o /copy.o', 0),
        (EXTRACT+'-N external --rename-section .data=.old --add-section .meta=/note /sym.o /new.o', 0),
        (EXTRACT+'-I binary -O elf64-x86-64 /note /raw.o', 0),
        (EXTRACT+'/a.obj /aout.obj', 0),
        (EXTRACT+'/b.obj /bout.obj', 0),
        (COPY+'--compress-debug-sections=zlib-gnu /unit.o /zip.o', 0),
        (EXTRACT+'/zip.o /none.o', 0),
        (STRIP+'-g -o /nodebug.o /none.o', 0),
    ]
    # Cross-link a static ELF when LLD is available. The output must retain
    # the executable's absolute addresses but no program headers or entry.
    if tools and (tools/'ld.lld').is_file():
        subprocess.run([tools/'ld.lld', '-static', '-e', 'total', work/'unit.o',
                        '--defsym=__llvm_profile_runtime=0', '-o', work/'app'], check=True)
        src['/APP'] = (work/'app').read_bytes()
        bad = bytearray(src['/APP'])
        struct.pack_into('<Q', bad, 32, len(bad)-8)
        src['/BADAPP'] = bad
        cases.extend([(EXTRACT+'/app /map', 0), (EXTRACT+'/badapp /safe', 1)])
    cases.extend([
        (COPY+'-I binary -O elf64-x86-64 /note /full.o', 0),
        (EXTRACT+'-j .data /full.o /data.o', 0),
        (COPY+'--dump-section .data=/safe /full.o', 0),
        (EXTRACT+'/bad.o /safe', 1), (EXTRACT+'/bad.obj /safe', 1),
        (EXTRACT+'/late.a /safe', 1), (EXTRACT+'/import.a /safe', 1),
        (EXTRACT+'-O binary /sym.o /safe', 1),
        (EXTRACT+'--update-section .data=/note /sym.o /safe', 1),
        (EXTRACT+'--only-keep-debug /sym.o /safe', 1),
        (EXTRACT+'--reverse-bytes=4 /sym.o /safe', 1),
        (STRIP+'--extract-symbol -o /safe /sym.o', 1),
        # KTCC checks defined offsets against section size. A symbol map
        # contains end offsets past zero, so link just the ABS definition.
        (EXTRACT+'-S -K _binary__note_size /full.o /size.o', 0),
        ('/main.c /size.o -o /test.bin', 0), ('!/test.bin', len(raw)),
    ])
    for i, (name, data) in enumerate(src.items()):
        extra[name] = work/f'in-{i}'
        extra[name].write_bytes(data)
    results = suite['run_batch'](work, bin_dir, extra, [cmd for cmd, _ in cases])
    for (cmd, expected), (status, log) in zip(cases, results):
        assert status == expected and (log or status != 1), (cmd, status, log[:300])
    read = suite['fat']['Fat32']((work/'disk.img').read_bytes(), long_names=True).read
    for name, data in src.items():
        assert read(name) == data, name
    assert read('/safe') == raw and read('/dump') == bytes(48)
    check_elf(unit, read('/empty.o'))
    check_elf(Object(src['/SYM.O']), read('/copy.o'))
    edited = Object(read('/new.o'))
    assert edited.names[1] == '.old' and not edited.payload(1)
    assert all(s[0] != 'external' for s in edited.syms)
    assert edited.payload(edited.names.index('.meta')) == raw
    assert any(n.startswith('.zdebug') for n in Object(read('/none.o')).names)
    assert not any(n.startswith(('.debug', '.zdebug')) for n in Object(read('/nodebug.o')).names)
    for path in ('/raw.o', '/data.o'):
        asset = check_elf(Object(read('/full.o')), read(path))
        assert raw not in asset.data and asset.syms[3][4:6] == (0xfff1, len(raw))
    print('PASS ELF64 values, groups, empty compressed debug, resource symbols and KTCC execution')
    members, index = group['archive'](read('/empty.a'))
    assert [n for n, _ in members] == ['unit.o', 'guard.o']
    assert ('triple', 'unit.o') in index and ('total', 'guard.o') in index
    for (_, data), original in zip(members, (unit, guard)):
        check_elf(original, data)
    check_coff(src['/A.OBJ'], read('/aout.obj'), False)
    check_coff(src['/B.OBJ'], read('/bout.obj'), True)
    print('PASS archive indexing, COFF and BigObj auxiliaries, strip and malformed input protection')
    if '/APP' in src:
        app = Object(src['/APP'])
        assert struct.unpack_from('<Q', app.data, 24)[0] and struct.unpack_from('<H', app.data, 56)[0]
        check_elf(app, read('/map'))
        print('PASS static LLD executable preserved absolute symbols without entry or program headers')
    if tools:
        for name in ('empty.o', 'empty.a', 'aout.obj', 'bout.obj'):
            (work/name).write_bytes(read('/'+name))
            result = subprocess.run([tools/'llvm-readobj', '--sections', '--symbols', '--relocations',
                                     work/name], check=True, capture_output=True)
            assert not result.stderr, result.stderr
        def nm(name):
            return subprocess.check_output([tools/'llvm-nm', '-P', work/name])
        assert nm('empty.o') == nm('unit.o')
        print('PASS LLVM readobj and nm')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir', type=Path, default=suite['ROOT']/'build/fasm2')
    parser.add_argument('--require-llvm', action='store_true')
    args = parser.parse_args()
    llvm = group['suite']['llvm_tools']()
    if llvm and not (llvm/'llvm-readobj').is_file():
        llvm = None
    if args.require_llvm and (not llvm or not (llvm/'ld.lld').is_file()):
        parser.error('set LLVM_BIN to a directory containing llvm-readobj, llvm-nm, llvm-ar and ld.lld')
    with tempfile.TemporaryDirectory(prefix='k64-obj-extract.', dir='/tmp') as tmp:
        check(Path(tmp), args.bin_dir.resolve(), llvm)
