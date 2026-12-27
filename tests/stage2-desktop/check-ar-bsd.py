#!/usr/bin/env python3
"""Verify native ar edits, extraction and MRI conversions of BSD/Darwin archives."""
import argparse
import os
from pathlib import Path
import runpy
import struct
import subprocess
import tempfile

from fixture_manifest import fixture_manifest

HERE = Path(__file__).resolve().parent
bsd = runpy.run_path(str(HERE / 'check-objcopy-bsd.py'))
ROOT, setup, ktcc, builder, MAGIC, member, archive, extended, parse, OBJ, LONG, DATA, llvm_tools = (
    bsd[key] for key in ('ROOT', 'setup', 'ktcc', 'builder', 'MAGIC', 'member', 'archive',
                         'extended', 'parse', 'OBJ', 'LONG', 'DATA', 'llvm_tools'))
inspect = runpy.run_path(str(HERE / 'check-ar.py'))['inspect']
EXPORTS = ['visible', 'alpha', 'hidden', 'weak', 'internal', 'pool', 'unused']


def big_archive(entries, label, *, repeats=1, classic=False, darwin=False):
    """A valid target-order ranlib whose stale names must be replaced."""
    word = struct.Struct('>Q' if '_64' in label else '>I').pack

    def directory(start):
        records = (word(0) + word(start)) * repeats
        payload = word(len(records)) + records + word(4) + b'old\0' + bytes(4)
        return member(label, payload) if classic else extended(label, payload, 8)

    start = 8 + len(directory(0))
    data = bytearray(MAGIC + directory(start))
    for name, content in entries:
        if darwin:
            content += b'\n' * (-len(content) % 8)
        data.extend(extended(name, content, len(data), aligned=not classic))
    return bytes(data)


def parse_big(data, label, darwin=False):
    # Convert just the map words for the existing independent parser.
    # Use the output itself to locate the member boundary and string pool.
    base = 68 + int(data[11:24])
    end = 68 + int(data[56:66])
    field = struct.Struct('>Q' if '_64' in label else '>I')
    w = field.size
    size, = field.unpack_from(data, base)
    assert 0 < size <= end-base-2*w and size % (2*w) == 0
    length, = field.unpack_from(data, base+w+size)
    assert 0 <= end-base-2*w-size-length < 8
    little = bytearray(data)
    for offset in range(base, base+size+2*w, w):
        little[offset:offset+w] = data[offset:offset+w][::-1]
    return parse(bytes(little), darwin=darwin)


def check(work, bin_dir, tools):
    files = fixture_manifest(builder, ROOT / 'user/desktop-manifest.json')
    manifest = {p: files[p] for p in ('/PROGRAMS/RUN.BIN', '/PROGRAMS/TERM.BIN',
                                      '/PROGRAMS/AR.BIN', '/PROGRAMS/TCC.BIN')}
    pair = [(LONG, OBJ), ('second member.o', OBJ)]
    narrow = archive(pair, '__.SYMDEF SORTED')
    wide = archive(pair, '__.SYMDEF_64 SORTED')
    be32 = big_archive(pair, '__.SYMDEF')
    be64 = big_archive(pair, '__.SYMDEF_64')
    # 65536 bytes of big-endian pairs also read as a plausible 256 bytes
    # in little endian. The entire directory decides the interpretation.
    sorted32 = big_archive(pair, '__.SYMDEF SORTED', repeats=8192)
    sorted64 = big_archive(pair, '__.SYMDEF_64 SORTED', darwin=True)
    empty = extended('__.SYMDEF', bytes(8), 8)
    gnu64 = MAGIC+member('/SYM64/', struct.pack('>QQ', 1, 88)+b'old\0')+member('test.o/', OBJ)

    def damaged(image, offset, value):
        start = 8+60+int(image[11:24])+offset
        return image[:start]+struct.pack('<I', value)+image[start+4:]

    invalid = [
        MAGIC+member('#1/500', b'bad'), MAGIC+member('#1/0', b'bad'),
        MAGIC+member('#1/9', b'four\0junk'+OBJ), MAGIC+member('#1/6', b'../bad'+OBJ),
        MAGIC+member('#1/3', b'bad')[:-1]+b'X', MAGIC+empty+empty,
        MAGIC+empty+member('//', b'longname/\n'),
        damaged(narrow, 0, 9), damaged(narrow, 4, 1), damaged(narrow, 8, 8),
        damaged(narrow, 12, 99), damaged(narrow, 20, 123 << 24),
        damaged(wide, 4, 1), damaged(wide, 12, 1), damaged(wide, 20, 1),
        damaged(wide, 28, 1), gnu64[:76]+struct.pack('>I', 1)+gnu64[80:],
        narrow+extended('later.o', OBJ[:-11], len(narrow)),
    ]
    # All four nonzero high halves, mixed orders, a member payload offset,
    # an interior string, nonzero padding and corruption in the last pair.
    invalid += [damaged(be64, off, 1) for off in (0, 8, 16, 24)]
    invalid += [
        damaged(be32, 0, 8), damaged(be32, 4, 1 << 24),
        damaged(be32, 12, 4), damaged(be32, 20, 1),
        damaged(sorted32, 65536, 0),
    ]
    base = 68 + int(be32[11:24])
    start, = struct.unpack_from('>I', be32, base+8)
    invalid.append(be32[:base+8]+struct.pack('>I', start+60)+be32[base+12:])
    bad = {f'/BAD{i:02}.A': data for i, data in enumerate(invalid, 1)}
    max_name = 'x'*255
    imp = runpy.run_path(str(HERE / 'check-ar-coff.py'))['short'](b'api_code')
    sources = {
        '/SLASH.A': archive(pair, '__.SYMDEF/', classic=True),
        '/LIMIT.A': archive([(max_name, b'data')], label=None, classic=True),
        '/PORT.A': MAGIC+empty, '/API.OBJ': imp, '/__.SYMDEF': b'literal', '/#1': b'prefix',
        '/BSD.A': bsd['mixed'](work, tools, 'bsd'), '/DARWIN.A': bsd['mixed'](work, tools, 'darwin'),
        '/SORT.A': narrow, '/SORT64.A': wide, '/WIDE.A': archive(pair, '__.SYMDEF_64'),
        '/CLASSIC.A': archive(pair, classic=True), '/GNU64.A': gnu64,
        '/BE32.A': big_archive(pair+[('tail', b'odd')], '__.SYMDEF/', classic=True),
        '/BE64.A': be64, '/BS32.A': sorted32, '/BS64.A': sorted64,
        '/BEDEST.A': big_archive(pair+[('tail', b'odd')], '__.SYMDEF_64 SORTED'),
        '/EDIT.A': archive(DATA, classic=True), '/EMPTY.A': MAGIC+empty,
        '/PLAIN.A': MAGIC+member('memo', b'msg')+extended(LONG, OBJ, 72, aligned=False),
        '/DEST.A': wide, '/SHORT': b'hi',
        '/UNIT.C': b'int answer(void){return 42;}\n',
        '/MAIN.C': b'int answer(void); int main(void){return answer()!=42;}\n',
        '/MIX.MRI': (f'OPEN /dest.a\nCLEAR\nADDLIB /raw.a (unit.o)\nSAVE\n'
                     f'CREATE /mix.a\nADDMOD /unit.o\nADDLIB /bsd.a ("{LONG}")\n'
                     'DIRECTORY /darwin.a /list.txt\nSAVE\n'
                     'OPEN /bedest.a\nCLEAR\nADDLIB /raw.a (unit.o)\nSAVE\nEND\n').encode(),
        **bad,
    }
    fork = Path(os.environ.get('FASM2_DIR', ROOT.parent / 'fasm2')).resolve()
    assembler = os.environ.get('FASMG', fork / 'build/fasm2-bootstrap/fasmg-macos-x64')
    runner = work / 'bsd.bin'
    subprocess.run([assembler, "-iInclude 'fasm2.inc'", f'-iBAD_COUNT = {len(bad)}',
                    HERE / 'ar-bsd.asm', runner], env=dict(os.environ, INCLUDE=str(fork / 'include')),
                   check=True)
    manifest['/BSD.BIN'] = runner
    for i, (name, data) in enumerate(sources.items()):
        path = work / f'source-{i}'
        path.write_bytes(data)
        manifest[name] = path
    disk = work / 'disk.img'
    writable = [path for path in sources if path.endswith('.A')]
    disk.write_bytes(builder['build_image'](manifest=manifest, include_roms=False,
                                            writable_paths=writable)[0])
    art = work / 'vm'
    with setup['machine'](art, bin_dir, disk, pcie=True):
        _, run, line, _ = ktcc['compiler_session'](art, disk, timeout=65)
        run('term --exec /bsd.bin')
        line('[Program exited] Status 0')
    read = ktcc['Fat32'](disk.read_bytes(), long_names=True).read
    for path, orig in bad.items():
        assert read(path) == orig, path

    def verify(path, expected, label, index, darwin=False):
        data = read(path)
        records, actual_label, entries = parse(data, darwin=darwin)
        assert records == expected and actual_label == label, (path, actual_label)
        assert entries == index, (path, entries, index)
        bsd['verify_tools'](work, tools, path[1:], data, records, entries)

    assert read('/'+LONG) == OBJ and read('/MEMO') == b'seven!!'
    mixed_index = [(s, 1) for s in EXPORTS]+[('self', 2)]
    verify('/BSD.A', DATA, '__.SYMDEF', mixed_index)
    darwin = parse(sources['/DARWIN.A'], darwin=True)[0]+[('short', b'hi'+b'\n'*6)]
    verify('/DARWIN.A', darwin, '__.SYMDEF', mixed_index, darwin=True)
    edited = [DATA[2], DATA[3], DATA[1], ('short', b'hi')]
    verify('/EDIT.A', edited, '__.SYMDEF', [('self', 0)]+[(s, 2) for s in EXPORTS])
    assert parse(read('/PLAIN.A')) == ([(LONG, OBJ), ('memo', b'msg')], None, None)
    assert parse(read('/EMPTY.A')) == ([], '__.SYMDEF', [])
    assert parse(read('/LIMIT.A')) == ([(max_name, b'data')], '__.SYMDEF', [])
    assert parse(read('/PORT.A'), darwin=True) == (
        [('api.obj', imp+b'\n'*(-len(imp) % 8))], '__.SYMDEF', [('__imp_api_code', 0), ('api_code', 0)])
    assert b'__.SYMDEF/\n#1/\n' in read('/LITERAL.A')
    print('PASS BSD and Darwin extraction, alignment, replacement, duplicate deletion, moves and append')
    for path, label in [('/CLASSIC.A', '__.SYMDEF'), ('/SLASH.A', '__.SYMDEF'),
                        ('/SORT.A', '__.SYMDEF SORTED'),
                        ('/SORT64.A', '__.SYMDEF_64 SORTED'), ('/WIDE.A', '__.SYMDEF_64')]:
        expected = [(s, i) for i in range(2) for s in EXPORTS]
        if label.endswith(' SORTED'):
            expected.sort(key=lambda entry: entry[0])
        verify(path, pair, label, expected)
    data = read('/GNU64.A')
    assert data[8:24].rstrip() == b'/SYM64/'
    length = int(data[56:66])
    start = 68+length+length % 2
    n, = struct.unpack_from('>Q', data, 68)
    assert n == len(EXPORTS) and struct.unpack_from(f'>{n}Q', data, 76) == (start,)*n
    assert data[76+8*n:68+length].split(b'\0') == [s.encode() for s in EXPORTS]+[b'']
    assert data[start:] == member('test.o/', OBJ)
    bsd['verify_tools'](work, tools, 'GNU64.A', data, [('test.o', OBJ)], [(s, 0) for s in EXPORTS])
    print('PASS classic, 32/64-bit sorted and unsorted ranlib, GNU64, stable ties and bad input protection')
    unit = read('/UNIT.O')
    for path, label, records, darwin_pad in [
        ('/BE32.A', '__.SYMDEF', [pair[1], ('tail', b'odd'), ('unit.o', unit), pair[0]], False),
        ('/BE64.A', '__.SYMDEF_64', pair, False),
        ('/BS32.A', '__.SYMDEF SORTED', pair, False),
        ('/BS64.A', '__.SYMDEF_64 SORTED', pair, True),
        ('/BEDEST.A', '__.SYMDEF_64 SORTED', [('unit.o', unit)], False),
    ]:
        expected = [(s, i) for i, (_, data) in enumerate(records)
                    for s in (EXPORTS if data == OBJ else ['answer'] if data == unit else [])]
        if label.endswith(' SORTED'):
            expected.sort(key=lambda entry: entry[0])
        if darwin_pad:
            records = [(name, data+b'\n'*(-len(data) % 8)) for name, data in records]
        assert parse_big(read(path), label, darwin_pad) == (records, label, expected), path
    assert read('/BEGO.BIN').startswith(b'K64APP01')
    print('PASS big-endian 32/64-bit ranlib, ambiguous length, stable duplicates, edits, MRI and KTCC')
    verify('/DEST.A', [('unit.o', unit)], '__.SYMDEF_64 SORTED', [('answer', 0)])
    assert inspect(read('/MIX.A')) == ([(LONG, OBJ), ('unit.o', unit)],
                                      [(s, LONG) for s in EXPORTS]+[('answer', 'unit.o')])
    assert read('/LIST.TXT').decode().splitlines() == [name for name, _ in darwin]
    assert read('/GO.BIN').startswith(b'K64APP01')
    print('PASS MRI conversions in both directions, Darwin DIRECTORY and KTCC link and execution')
    if tools:
        print(f'PASS llvm-ar list and llvm-nm --print-armap ({tools})')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir', type=Path, default=ROOT / 'build/fasm2')
    group = parser.add_mutually_exclusive_group()
    group.add_argument('--require-llvm', action='store_true')
    group.add_argument('--no-llvm', action='store_true')
    args = parser.parse_args()
    tools = None if args.no_llvm else llvm_tools()
    if args.require_llvm and not tools:
        parser.error('Set LLVM_BIN to a directory containing llvm-ar and llvm-nm')
    with tempfile.TemporaryDirectory(prefix='k64-ar-bsd.', dir='/tmp') as tmp:
        check(Path(tmp), args.bin_dir.resolve(), tools)
