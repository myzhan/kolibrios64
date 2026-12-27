#!/usr/bin/env python3
"""Exercise ELF64 groups generated from real Clang coverage instrumentation."""
import argparse
import os
from pathlib import Path
import runpy
import struct
import subprocess
import tempfile
import zlib

from fixture_manifest import fixture_manifest

HERE = Path(__file__).resolve().parent
suite = runpy.run_path(str(HERE / 'check-objcopy-bsd.py'))
ROOT, setup, ktcc, builder, member, MAGIC, elf = (
    suite[key] for key in ('ROOT', 'setup', 'ktcc', 'builder', 'member', 'MAGIC', 'elf'))
archive = suite['suite']['inspect']
SECTION = struct.Struct('<IIQQQQIIQQ')
GROUP, SHF_GROUP, ALLOC = 17, 0x200, 2
SOURCE = '''int data=3;
__attribute__((weak,noinline)) int triple(int n) {return n*data;}
int total(int n) {return triple(n)+3;}
'''


class Object:
    """Use indices throughout. Several sections deliberately share a name."""

    def __init__(self, data):
        self.data = data
        self.start, = struct.unpack_from('<Q', data, 40)
        count, strings = struct.unpack_from('<HH', data, 60)
        self.headers = list(SECTION.iter_unpack(data[self.start:]))
        assert len(self.headers) == count
        names = self.payload(strings)
        self.names = [names[h[0]:names.index(0, h[0])].decode() for h in self.headers]
        self.syms = elf(data)[0] if '.symtab' in self.names else []
        self.groups = {}
        self.owners = {}
        for i, h in enumerate(self.headers):
            if h[1] != GROUP:
                continue
            assert h[8:] == (4, 4) and self.names[h[6]] == '.symtab' and h[7] > 0
            signature = self.syms[h[7]][0]
            assert signature and signature not in self.groups
            flags, *members = struct.unpack(f'<{h[5]//4}I', self.payload(i))
            assert flags in (0, 1) and members
            for m in members:
                assert i < m < count and m not in self.owners
                self.owners[m] = signature
            self.groups[signature] = (i, flags, members)
        for i, h in enumerate(self.headers):
            assert bool(h[2] & SHF_GROUP) == (i in self.owners)
            if h[1] == 4:
                assert self.owners.get(i) == self.owners.get(h[7])
                assert self.names[h[6]] == '.symtab'
                assert self.names[i] == '.rela'+self.names[h[7]]

    def payload(self, i):
        h = self.headers[i]
        return self.data[h[4]:h[4]+h[5]]

    def description(self):
        return {s: (flags, [self.names[m] for m in members])
                for s, (_, flags, members) in self.groups.items()}

    def references(self):
        # Resolve both ends of grouped relocations, including unnamed
        # section symbols for a different member with the same spelling.
        result = []
        for i, h in enumerate(self.headers):
            if h[1] != 4 or i not in self.owners:
                continue
            for pos, info, add in struct.iter_unpack('<QQq', self.payload(i)):
                name, _, _, _, section, _, _ = self.syms[info >> 32]
                result.append((self.owners[i], self.names[h[7]], pos, info & 0xffffffff,
                               name, self.owners.get(section), add))
        return result


def fixtures(work):
    src = work / 'unit.c'
    src.write_text(SOURCE)
    def compile_c(name, *extra):
        obj = work / name
        subprocess.run([os.environ.get('CLANG', 'clang'), '-target', 'x86_64-unknown-linux-gnu',
                        '-O2', '-g', '-ffreestanding', '-fPIC', '-ffunction-sections',
                        '-fdata-sections', '-fasynchronous-unwind-tables', *extra,
                        '-c', src, '-o', obj], check=True)
        return Object(obj.read_bytes())

    unit = compile_c('unit.o', '-fprofile-instr-generate', '-fcoverage-mapping')
    guard = compile_c('guard.o', '-fsanitize-coverage=trace-pc-guard')
    cov = [s for s, (_, flag, _) in unit.groups.items() if flag]
    assert len(cov) == 2 and sum(bool(v[1]) for v in guard.groups.values()) >= 1
    assert any(h[1] == 14 and i in guard.owners for i, h in enumerate(guard.headers))
    mapping = {cov[0]: 'summary', '__profc_triple': 'triple_count', '__profc_total': 'total_count'}
    g, _, (counter, profile, reloc) = unit.groups['__profc_triple']
    g2, _, other = unit.groups['__profc_total']
    group = unit.start+g*64
    head = unit.headers[g][4]
    def patch(at, fmt, value):
        data = bytearray(unit.data)
        struct.pack_into('<'+fmt, data, at, value)
        return bytes(data)

    duplicate = patch(head+8, 'I', counter)
    directory = MAGIC+member('/', bytes(4))+member('unit.o/', unit.data)
    sources = {
        '/UNIT.O': unit.data, '/GUARD.O': guard.data,
        '/MAIN.C': b'int total(int); int main(void) { return total(13); }\n',
        '/NAMES': ''.join(f'{k} {v}\n' for k, v in mapping.items()).encode(),
        '/UNITS.A': directory+member('guard.o/', guard.data),
        '/LATE.A': directory+member('bad.o/', duplicate),
        '/SAFE': b'untouched',
        '/BADINFO.O': patch(group+44, 'I', len(unit.syms)),
        '/BADLINK.O': patch(group+40, 'I', 0),
        '/BADTYPE.O': patch(group+44, 'I', next(i for i, s in enumerate(unit.syms) if s[2] == 4)),
        '/BADSIZE.O': patch(group+32, 'Q', 4),
        '/BADENTRY.O': patch(group+56, 'Q', 8),
        '/BADFLAG.O': patch(head, 'I', 2),
        '/BADINDEX.O': patch(head+4, 'I', len(unit.headers)),
        '/NESTED.O': patch(head+4, 'I', g2),
        '/DUPLICATE.O': duplicate,
        '/ORPHAN.O': patch(unit.start+2*64+8, 'Q', SHF_GROUP | 6),
        '/MISSING.O': patch(unit.start+profile*64+8, 'Q', ALLOC | 1),
        '/BADREL.O': patch(unit.start+reloc*64+44, 'I', other[1]),
    }
    return sources, unit, guard, mapping


def check(work, bin_dir, tools):
    files = fixture_manifest(builder, ROOT / 'user/desktop-manifest.json')
    manifest = {p: files[p] for p in ('/PROGRAMS/RUN.BIN', '/PROGRAMS/TERM.BIN',
                '/PROGRAMS/OBJCOPY.BIN', '/PROGRAMS/STRIP.BIN', '/PROGRAMS/TCC.BIN')}
    fork = Path(os.environ.get('FASM2_DIR', ROOT.parent / 'fasm2')).resolve()
    assembler = os.environ.get('FASMG', fork / 'build/fasm2-bootstrap/fasmg-macos-x64')
    runner = work / 'groups.bin'
    subprocess.run([assembler, "-iInclude 'fasm2.inc'", HERE / 'objcopy-group.asm', runner],
                   env=dict(os.environ, INCLUDE=str(fork / 'include')), check=True)
    manifest['/GROUPS.BIN'] = runner
    sources, unit, guard, mapping = fixtures(work)
    for i, (name, data) in enumerate(sources.items()):
        path = work / f'source-{i}'
        path.write_bytes(data)
        manifest[name] = path
    disk = work / 'disk.img'
    disk.write_bytes(builder['build_image'](manifest=manifest, include_roms=False,
                                            writable_paths=('/SAFE', '/DUPLICATE.O'))[0])
    art = work / 'vm'
    with setup['machine'](art, bin_dir, disk, pcie=True):
        _, run, line, _ = ktcc['compiler_session'](art, disk, timeout=70)
        run('term --exec /groups.bin')
        line('[Program exited] Status 0')
    read = ktcc['Fat32'](disk.read_bytes(), long_names=True).read
    for name, data in sources.items():
        assert read(name) == data, name

    def obj(name):
        return Object(read('/'+name.upper()))

    def renamed(text):
        return mapping.get(text, text)

    original = unit.description()
    copy = obj('copy.o')
    assert copy.description() == original and copy.references() == unit.references()
    edit = obj('edit.o')
    changed = {renamed(k): v for k, v in original.items()}
    assert edit.description() == changed
    assert edit.references() == [tuple(map(renamed, row)) for row in unit.references()]
    bindings = {s[0]: s[1] for s in edit.syms}
    assert bindings['summary'] == 0 and bindings['total_count'] == 1
    flags = obj('flags.o')
    assert flags.description() == {k: (f, [name.replace('__llvm_prf_data', '.metrics') for name in v])
                                   for k, (f, v) in original.items()}
    for name in ('prune.o', 'only.o'):
        assert obj(name).description() == {s: (0, ['__llvm_prf_cnts'])
                                           for s in ('__profc_total', '__profc_triple')}
    assert obj('keep.o').description() == {'__profc_total': (0, ['__llvm_prf_cnts', '__llvm_prf_data'])}
    assert obj('drop.o').description() == {s: v for s, v in original.items() if s != '__profc_total'}
    assert not obj('bare.o').groups and not obj('bare.o').syms
    assert not obj('flat.o').groups and not obj('link.o').groups
    linked = {s: (flag, [members[0]]) for s, (flag, members) in original.items()}
    assert obj('grouped.o').description() == obj('part.o').description() == linked
    assert obj('final.o').description() == {renamed(s): v for s, v in linked.items()}
    assert read('/GO.BIN')[:8] == b'K64APP01'
    print('PASS Clang C groups, COMDAT signatures, remapped member and relocation indices, KTCC execution')

    for name, src in (('unit.dbg', unit), ('guard.dbg', guard)):
        dbg = obj(name)
        assert dbg.description() == src.description() and dbg.references() == src.references()
        for i, h in enumerate(src.headers):
            if h[2] & ALLOC:
                assert dbg.headers[i][1] == 8 and dbg.headers[i][5] == h[5]
            if src.names[i].startswith('.debug_'):
                assert dbg.payload(i) == src.payload(i)
    assert read('/GUARD.DBG') == read('/AGAIN.DBG')
    assert obj('guarded.o').description() == guard.description()
    lean = obj('lean.o')
    assert lean.description() == original and '.debug_info' not in lean.names
    link = lean.payload(lean.names.index('.gnu_debuglink'))
    assert link == b'unit.dbg\0\0\0\0'+struct.pack('<I', zlib.crc32(read('/UNIT.DBG')))
    entries, index = archive(read('/NAMED.A'))
    assert [name for name, _ in entries] == ['unit.o', 'guard.o']
    assert Object(entries[0][1]).description() == changed
    assert Object(entries[1][1]).description() == guard.description()
    assert ('summary', 'unit.o') in index and ('triple_count', 'unit.o') in index
    print('PASS grouped init arrays, debug split, archive member isolation and malformed input protection')

    if tools:
        for name in ('EDIT.O', 'FLAGS.O', 'PRUNE.O', 'KEEP.O', 'DROP.O',
                     'UNIT.DBG', 'GUARD.DBG', 'NAMED.A', 'FINAL.O'):
            path = work / name
            path.write_bytes(read('/'+name))
            result = subprocess.run([tools / 'llvm-readelf', '-WgSr', path], check=True,
                                    text=True, capture_output=True)
            assert not result.stderr and 'group section' in result.stdout, (name, result.stderr)
            if name.endswith('.DBG'):
                res = subprocess.run([tools / 'llvm-dwarfdump', '--verify', path],
                                     text=True, capture_output=True)
                assert res.returncode == 0, res.stdout+res.stderr
        print('PASS LLVM readelf section groups and DWARF verification')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir', type=Path, default=ROOT / 'build/fasm2')
    parser.add_argument('--require-llvm', action='store_true')
    args = parser.parse_args()
    tools = suite['llvm_tools']()
    if tools and not all((tools / name).is_file() for name in ('llvm-readelf', 'llvm-dwarfdump')):
        tools = None
    if args.require_llvm and not tools:
        parser.error('set LLVM_BIN to the LLVM tools directory')
    with tempfile.TemporaryDirectory(prefix='k64-objcopy-group.', dir='/tmp') as tmp:
        check(Path(tmp), args.bin_dir.resolve(), tools)
