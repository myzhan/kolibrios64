#!/usr/bin/env python3
"""Check objcopy and strip pattern selection, lists, and relocation safety."""
import argparse
import os
from pathlib import Path
import runpy
import struct
import subprocess
import tempfile

from fixture_manifest import fixture_manifest

HERE = Path(__file__).resolve().parent
suite = runpy.run_path(str(HERE / 'check-objcopy-archive.py'))
ROOT, setup, ktcc, builder, member, symbols, elf, sections = (
    suite[n] for n in ('ROOT', 'setup', 'ktcc', 'builder', 'member', 'symbols', 'elf', 'sections'))


def check(work, bin_dir):
    files = fixture_manifest(builder, ROOT / 'user/desktop-manifest.json')
    manifest = {p: files[p] for p in ('/PROGRAMS/RUN.BIN', '/PROGRAMS/TERM.BIN',
                                      '/PROGRAMS/OBJCOPY.BIN', '/PROGRAMS/STRIP.BIN')}
    fork = Path(os.environ.get('FASM2_DIR', ROOT.parent / 'fasm2')).resolve()
    assembler = os.environ.get('FASMG', fork / 'build/fasm2-bootstrap/fasmg-macos-x64')
    runner = work / 'match.bin'
    subprocess.run([assembler, "-iInclude 'fasm2.inc'", HERE / 'objcopy-patterns.asm', runner],
                   env=dict(os.environ, INCLUDE=str(fork / 'include')), check=True)
    manifest['/MATCH.BIN'] = runner
    obj, coff = symbols['fixture'](), symbols['coff_fixture']()
    # Stale System V index. Removing a COFF definition must rebuild the map
    # including every retained definition from the neighboring ELF member.
    stale = member('/', struct.pack('>II', 1, 82)+b'stale\0')
    sources = {
        '/TEST.O': obj, '/TEST.OBJ': coff, '/SAFE': b'unchanged', '/BLOB': b'k64!',
        '/MIX.A': suite['MAGIC']+stale+member('test.o/', obj)+member('test.obj/', coff),
        '/LOCAL': b'\xef\xbb\xbf# local\r\n  a**[p-r]?a # name\r\n\th[!a-h]*',
        '/GLOBAL': b'slo? trailing text\n',
        '/WEAKEN': b'v*e\ri[^a-m]*\r',
        '/EXPORTS': b'!h*\n!*nal\n*\n',
        '/UNUSED': b'alpha\nunused\nexternal\n',
        '/STRIP': b'u*\nintern??\n', '/KEEP': b'i*# inline\n',
        '/SELF': b'se[f-l]f\n', '/BAD': b'alpha\x00unused\n',
        '/HUGE': b'#'+b'a'*65536,
        '/MANY': b''.join(f's{i}\n'.encode() for i in range(129)),
    }
    for i, (name, data) in enumerate(sources.items()):
        path = work / f'source-{i}'
        path.write_bytes(data)
        manifest[name] = path
    disk = work / 'disk.img'
    disk.write_bytes(builder['build_image'](manifest=manifest, include_roms=False,
                                            writable_paths=('/SAFE', '/STRIP'))[0])
    art = work / 'vm'
    with setup['machine'](art, bin_dir, disk, pcie=True):
        _, run, line, _ = ktcc['compiler_session'](art, disk, timeout=75)
        run('term --exec /match.bin')
        line('[Program exited] Status 0')
    read = ktcc['Fat32'](disk.read_bytes(), long_names=True).read
    original, refs = elf(obj)

    def verify(path, local=(), public=(), weak=(), remove=(), rename=None, prefix='', relocs=True):
        def label(name):
            return prefix+(rename or {}).get(name, name) if name else ''

        changes = {n: i for i, names in enumerate((local, public, weak)) for n in names}
        expected = [(label(name), changes.get(name, binding), *rest)
                    for name, binding, *rest in original if name not in remove]
        expected.sort(key=lambda sym: sym[1] != 0)
        actual, targets = elf(read(path))
        assert actual == expected, (path, actual, expected)
        assert targets == ([(pos, kind, label(n), a) for pos, kind, n, a in refs]
                           if relocs else []), (path, targets)

    verify('/LITERAL.O')
    verify('/BIND.O', local=('alpha', 'hidden'), public=('slot',), weak=('visible', 'internal'))
    verify('/FILTER.O', local=('hidden', 'internal'))
    assert read('/FILTER.O') == read('/LISTED.O')
    verify('/API.O', weak=('visible',), prefix='api_')
    for name in ('LEAN', 'KEEP', 'STRIP', 'ESC'):
        verify('/'+name+'.O', remove=('unused',))
    verify('/ODD.O', rename={'unused': 'tmp*'})
    verify('/NOREL.O', remove=('external', 'internal'), relocs=False)
    verify('/REST.O', remove=('hidden',), relocs=False)
    entries, targets = elf(read('/ONLY.O'))
    assert entries == [original[0], original[8]] and not targets
    print('PASS symbol patterns, exclusions, list files, ELF64 bindings and relocation targets')

    single = read('/ONE.OBJ')
    pos, count = struct.unpack_from('<II', single, 8)
    rel, = struct.unpack_from('<I', single, 44)
    assert count == 1 and single[pos:pos+8] == b'external'
    assert struct.unpack_from('<IIH', single, rel) == (0, 0, 1)
    records, index = suite['inspect'](read('/CLEAN.A'))
    assert records[1] == ('test.obj', single) and elf(records[0][1]) == (original, refs)
    assert index == [(n, 'test.o') for n, bind, _, _, sec, _, _ in original if bind and sec], index
    assert read('/COFFDAT') == bytes(8)
    print('PASS AMD64 COFF symbol remapping and mixed archive index')

    sec = read('/SEC.O')
    off, = struct.unpack_from('<Q', sec, 40)
    alloc = [s[2] for s in symbols['SECTION'].iter_unpack(sec[off:]) if s[1] == 1]
    assert alloc == [2, 2] and read('/BOTH') == sources['/BLOB']*2
    cut = sections(read('/CUT.O'))
    assert '.extra' not in cut and cut['.data'] == sources['/BLOB']
    for name, data in sources.items():
        assert read(name) == data, name
    print('PASS section selection and flags, conflicting rules, list and output protection')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir', type=Path, default=ROOT / 'build/fasm2')
    args = parser.parse_args()
    with tempfile.TemporaryDirectory(prefix='k64-objcopy-patterns.', dir='/tmp') as tmp:
        check(Path(tmp), args.bin_dir.resolve())
