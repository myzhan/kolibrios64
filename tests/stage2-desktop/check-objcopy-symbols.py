#!/usr/bin/env python3
"""Check ELF64 and COFF renames, ELF64 binding order and KTCC linking."""
import argparse
import os
from pathlib import Path
import runpy
import struct
import subprocess
import tempfile

from fixture_manifest import fixture_manifest

HERE = Path(__file__).resolve().parent
suite = runpy.run_path(str(HERE / 'check-objcopy.py'))
ROOT, setup, ktcc, builder = (suite[n] for n in ('ROOT', 'setup', 'ktcc', 'builder'))
SECTION = struct.Struct('<IIQQQQIIQQ')
SYMBOL = struct.Struct('<IBBHQQ')
RELA = struct.Struct('<QQq')
LOCAL, GLOBAL, WEAK = 0, 1, 2

# Names, bindings, types, visibility, section index, value and size. File and
# section records are local. Mix weak, hidden and protected definitions with
# references and COMMON declarations that must stay externally resolvable.
SYMS = [
    ('', LOCAL, 0, 0, 0, 0, 0),
    ('test.c', LOCAL, 4, 0, 0xfff1, 0, 0),
    ('', LOCAL, 3, 0, 1, 0, 0),
    ('slot', LOCAL, 1, 0, 1, 0, 8),
    ('visible', GLOBAL, 1, 3, 1, 8, 8),
    ('alpha', GLOBAL, 1, 0, 1, 16, 8),
    ('hidden', GLOBAL, 1, 2, 1, 24, 8),
    ('weak', WEAK, 1, 0, 1, 32, 8),
    ('internal', GLOBAL, 1, 1, 1, 40, 8),
    ('external', GLOBAL, 0, 0, 0, 0, 0),
    ('pool', GLOBAL, 1, 0, 0xfff2, 8, 16),
    ('unused', GLOBAL, 0, 0, 0xfff1, 42, 0),
]
REFERENCES = (3, 5, 9, 4, 7, 6)


def fixture(bad=False):
    # Use a shared string table, as in the native fasm2 ELF64 writer.
    strings = bytearray(b'\0')

    def string(s):
        if not s:
            return 0
        off = len(strings)
        strings.extend(s.encode()+b'\0')
        return off

    data = bytearray(64)
    headers = [bytes(64)]

    def section(name, kind, content, flags=0, link=0, info=0, entry=0, align=8):
        label = string(name)
        headers.append(SECTION.pack(label, kind, flags, 0, len(data), len(content),
                                    link, info, align, entry))
        data.extend(content)

    section('.data', 1, bytes(48), flags=3)
    section('.rela.data', 4, b''.join(
        RELA.pack(i*8, ((len(SYMS) if bad and i == 1 else ref) << 32) | 1, i-3)
        for i, ref in enumerate(REFERENCES)), link=3, info=1, entry=24)
    section('.symtab', 2, b''.join(
        SYMBOL.pack(string(n), (bind << 4) | typ, vis, idx, val, size)
        for n, bind, typ, vis, idx, val, size in SYMS), link=4, info=4, entry=24)
    section('.strtab', 3, strings, align=1)
    data.extend(bytes(-len(data) % 8))
    struct.pack_into('<16sHHIQQQIHHHHHH', data, 0, b'\x7fELF\x02\x01\x01',
                     1, 62, 1, 0, 0, len(data), 0, 64, 0, 0, 64, len(headers), 4)
    return bytes(data)+b''.join(headers)


def coff_fixture():
    header = struct.pack('<HHIIIHH', 0x8664, 1, 0, 78, 2, 0, 0)
    sec = struct.pack('<8sIIIIIIHHI', b'.data', 0, 0, 8, 60, 68, 0, 1, 0, 0xc0400040)
    reloc = struct.pack('<IIH', 0, 1, 1)
    symbols = b''.join(struct.pack('<8sIhHBB', name, 0, idx, 0, 2, 0)
                       for name, idx in ((b'self', 1), (b'external', 0)))
    return header+sec+bytes(8)+reloc+symbols+struct.pack('<I', 4)


def inspect(image):
    assert image[:7] == b'\x7fELF\x02\x01\x01'
    off, = struct.unpack_from('<Q', image, 40)
    count, = struct.unpack_from('<H', image, 60)
    assert len(image) == off+count*64
    headers = list(SECTION.iter_unpack(image[off:]))
    index, = [i for i, s in enumerate(headers) if s[1] == 2]
    symbols = headers[index]
    assert symbols[9] == 24 and headers[symbols[6]][1] == 3

    def content(s):
        return image[s[4]:s[4]+s[5]]

    strings = content(headers[symbols[6]])
    entries = []
    for pos, flags, vis, sec, value, size in SYMBOL.iter_unpack(content(symbols)):
        name = strings[pos:strings.index(0, pos)].decode()
        bind = flags >> 4
        assert (bind == LOCAL) == (len(entries) < symbols[7]), (name, symbols[7])
        entries.append((name, bind, flags & 15, vis, sec, value, size))
    assert entries[0] == SYMS[0] and 1 <= symbols[7] <= len(entries)
    refs = []
    for s in headers:
        if s[1] == 4:
            assert s[6] == index and s[9] == 24 and 0 < s[7] < count
            for pos, info, delta in RELA.iter_unpack(content(s)):
                refs.append((pos, info & 0xffffffff, entries[info >> 32][0], delta))
    return entries, refs


def check(work, bin_dir):
    files = fixture_manifest(builder, ROOT / 'user/desktop-manifest.json')
    manifest = {p: files[p] for p in ('/PROGRAMS/RUN.BIN', '/PROGRAMS/TERM.BIN',
                '/PROGRAMS/OBJCOPY.BIN', '/PROGRAMS/STRIP.BIN', '/PROGRAMS/TCC.BIN')}
    fork = Path(os.environ.get('FASM2_DIR', ROOT.parent / 'fasm2')).resolve()
    assembler = os.environ.get('FASMG', fork / 'build/fasm2-bootstrap/fasmg-macos-x64')
    runner = work / 'bind.bin'
    subprocess.run([assembler, "-iInclude 'fasm2.inc'", HERE / 'objcopy-symbols.asm', runner],
                   env=dict(os.environ, INCLUDE=str(fork / 'include')), check=True)
    manifest['/BIND.BIN'] = runner
    original = fixture()
    sources = {
        'test.o': original, 'locked.o': original, 'bad.o': fixture(bad=True),
        'safe': b'unchanged', 'blob': b'1234567',
        'test.obj': coff_fixture(),
        'map': (b'\xef\xbb\xbf # simultaneous renames\r\n  alpha\titem  # comment\r\n'
                b'\texternal  dependency\nself public_data\r\ntotal  entry'),
        'tail': b'hidden secret\n',
        'swap': b'visible alpha\nalpha visible\n',
        'short': b'alpha\n',
        'extra': b'alpha item extra\n',
        'binary': b'alpha item\x00junk\n',
        'large': b'#'+b'a'*65536,
        'unit.c': b'''static int slot=5;
int exported=7;
int fallback=1;
extern int external;
int total(void) { return slot+exported+fallback+external; }
''',
        'main.c': b'''extern int p_slot;
int p_entry(void);
int p_exported=100;
int p_choice=30;
int p_dependency=4;
int main(void) { return p_entry()==46 && p_slot==5 && p_exported==100 ? 0 : 7; }
''',
    }
    for name, data in sources.items():
        path = work / name
        path.write_bytes(data)
        manifest['/'+name.upper()] = path
    disk = work / 'disk.img'
    disk.write_bytes(builder['build_image'](manifest=manifest, include_roms=False,
                                            writable_paths=('/SAFE', '/MAP'))[0])
    art = work / 'vm'
    with setup['machine'](art, bin_dir, disk, pcie=True):
        _, run, line, _ = ktcc['compiler_session'](art, disk, timeout=60)
        run('term --exec /bind.bin')
        line('[Program exited] Status 0')
    volume = ktcc['Fat32'](disk.read_bytes(), long_names=True)

    def read(name):
        return volume.read('/'+name.upper())

    def verify(name, order, bindings, rename=None, prefix='', relocs=True):
        def renamed(label):
            return prefix + (rename or {}).get(label, label) if label else ''

        entries, refs = inspect(read(name))
        expected = [(renamed(SYMS[i][0]), bindings.get(i, SYMS[i][1]), *SYMS[i][2:])
                    for i in order]
        assert entries == expected, (name, entries, expected)
        targets = [(i*8, 1, renamed(SYMS[ref][0]), i-3)
                   for i, ref in enumerate(REFERENCES)] if relocs else []
        assert refs == targets, (name, refs, targets)

    mixed = [0, 1, 2, 5, 7, 3, 4, 6, 8, 9, 10, 11]
    changes = {3: GLOBAL, 4: WEAK, 5: LOCAL, 7: LOCAL}
    verify('mix.o', mixed, changes, rename={'alpha': 'alias'})
    verify('debug.o', mixed, changes, rename={'alpha': 'alias'})
    verify('lean.o', mixed[:1]+mixed[3:], changes, rename={'alpha': 'alias'})
    verify('files.o', [0, 1], {}, relocs=False)
    verify('hidden.o', [0, 1, 2, 3, 6, 8, 4, 5, 7, 9, 10, 11],
           {4: WEAK, 5: WEAK, 6: LOCAL, 8: LOCAL, 11: WEAK})
    verify('exports.o', [0, 1, 2, 3, 5, 6, 8, 11, 4, 7, 9, 10],
           {5: LOCAL, 6: LOCAL, 8: LOCAL, 11: LOCAL})
    verify('select.o', range(11), {})
    assert [s[1] for s in inspect(read('resource.o'))[0]] == [LOCAL, LOCAL, LOCAL, GLOBAL]
    for name in sources:
        assert read(name) == sources[name], name
    print('PASS ELF64 bindings, stable local partition, sh_info, visibility, RELA and strip protection')
    verify('swap.o', range(len(SYMS)), {}, rename={'alpha': 'visible', 'visible': 'alpha'})
    verify('api.o', [0, 1, 2, 5, 3, 4, 6, 7, 8, 9, 10, 11], {3: GLOBAL, 4: WEAK, 5: LOCAL},
           rename={'alpha': 'item', 'external': 'dependency', 'weak': 'optional',
                   'hidden': 'secret'}, prefix='api_')
    coff = read('api.obj')
    pos, count = struct.unpack_from('<II', coff, 8)
    assert count == 2
    base = pos+count*18
    assert struct.unpack_from('<I', coff, base)[0] == len(coff)-base
    for i, expected in enumerate((b'ns_public_data', b'ns_dependency')):
        zero, offset = struct.unpack_from('<II', coff, pos+18*i)
        assert not zero and coff[base+offset:coff.index(0, base+offset)] == expected
        assert coff[pos+18*i+8:pos+18*(i+1)] == sources['test.obj'][78+18*i+8:78+18*(i+1)]
    rel, = struct.unpack_from('<I', coff, 44)
    assert coff[rel:rel+10] == sources['test.obj'][68:78]
    print('PASS ELF64 and COFF name maps, swaps, prefixes, collision and map file protection')
    entries, refs = inspect(read('link.o'))
    mapping = {s[0]: s[1] for s in entries}
    assert mapping['slot'] == GLOBAL and mapping['exported'] == LOCAL
    assert mapping['choice'] == WEAK and mapping['external'] == GLOBAL
    assert {'slot', 'exported', 'choice', 'external'} <= {r[2] for r in refs}
    def linked_name(name):
        return 'p_'+{'total': 'entry', 'external': 'dependency'}.get(name, name) if name else ''

    named, named_refs = inspect(read('named.o'))
    assert named == [(linked_name(label), *rest) for label, *rest in entries]
    assert named_refs == [(pos, kind, linked_name(label), delta)
                          for pos, kind, label, delta in refs]
    assert read('go.bin')[:8] == b'K64APP01'
    print('PASS KTCC private definition, exported local, strong override of weak symbol and execution')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir', type=Path, default=ROOT / 'build/fasm2')
    args = parser.parse_args()
    with tempfile.TemporaryDirectory(prefix='k64-objcopy-symbols.', dir='/tmp') as tmp:
        check(Path(tmp), args.bin_dir.resolve())
