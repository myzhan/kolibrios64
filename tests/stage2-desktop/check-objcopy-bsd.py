#!/usr/bin/env python3
"""Exercise BSD and Darwin archives under QEMU, with optional LLVM interop."""
import argparse
import os
from pathlib import Path
import runpy
import shutil
import struct
import subprocess
import tempfile

from fixture_manifest import fixture_manifest

HERE = Path(__file__).resolve().parent
suite = runpy.run_path(str(HERE / 'check-objcopy-archive.py'))
ROOT, setup, ktcc, builder, MAGIC, member, symbols, elf = (
    suite[key] for key in ('ROOT', 'setup', 'ktcc', 'builder', 'MAGIC', 'member', 'symbols', 'elf'))
OBJ = symbols['fixture']()
LONG = 'an object name with spaces.o'
DATA = [('memo', b'hello'), (LONG, OBJ), ('defs.obj', symbols['coff_fixture']()), ('memo', b'seven!!')]


def llvm_tools():
    candidates = []
    if 'LLVM_BIN' in os.environ:
        candidates.append(Path(os.environ['LLVM_BIN']))
    if shutil.which('llvm-ar'):
        candidates.append(Path(shutil.which('llvm-ar')).parent)
    candidates.extend(Path('/opt/homebrew/opt').glob('llvm*/bin'))
    for path in candidates:
        if (path / 'llvm-ar').is_file() and (path / 'llvm-nm').is_file():
            return path
    return None


def extended(name, data, pos, aligned=True):
    label = name.encode()
    if aligned:
        label += bytes(-(pos+60+len(label)) % 8)
    return member('#1/'+str(len(label)), label+data)


def archive(entries, label='__.SYMDEF', darwin=False, classic=False, order='<'):
    # A stale but structurally valid directory tests rebuilding directly
    # from definitions. Darwin can count terminal zeros in the string size.
    def directory(target):
        kind = 'Q' if '_64' in label else 'I'
        payload = struct.pack(order+kind*4, 16 if kind == 'Q' else 8, 0, target, 8)+b'old\0\0\0\0\0'
        return member(label, payload) if classic else extended(label, payload, 8)

    body = b''
    start = 8+(len(directory(0)) if label else 0)
    for name, data in entries:
        if darwin:
            data += b'\n'*(-len(data) % 8)
        if name == LONG:
            target = start+len(body)
        body += extended(name, data, start+len(body), aligned=not classic)
    return MAGIC+(directory(target) if label else b'')+body


def dual_length():
    # Both size fields are byte palindromes. The first LE target is a
    # real plain data member. Only the second name offset disambiguates
    # the table. That failed LE attempt must not leave 'memo' indexed.
    size = 0x10100
    target = 0x30800
    swapped, = struct.unpack('<I', struct.pack('>I', target))
    records = struct.pack('>II', 0, target) + struct.pack('>II', 2, target)*(size//8-1)
    field = struct.pack('>I', size)
    table = field + records + field + b'a\0b\0'.ljust(size, b'\0')
    data = MAGIC + extended('__.SYMDEF', table, 8)
    data += member('start', bytes(target-len(data)-60))
    assert len(data) == target
    data += extended(LONG, OBJ, target)
    data += member('gap', bytes(swapped-len(data)-60))
    assert len(data) == swapped
    return data + member('memo', b'not an object')


def mixed(work, tools, kind):
    if not tools:
        return archive(DATA, darwin=kind == 'darwin')
    args = []
    for i, (name, data) in enumerate(DATA):
        path = work / str(i) / name
        path.parent.mkdir(exist_ok=True)
        path.write_bytes(data)
        args.append(path)
    result = work / f'{kind}.a'
    subprocess.run([tools / 'llvm-ar', '--format='+kind, 'qcs', result, *args], check=True)
    return result.read_bytes()


def parse(data, darwin=False, order='<'):
    """Resolve each ranlib offset to the exact physical record independently."""
    assert data.startswith(MAGIC)
    pos, records, positions, label, table = 8, [], {}, None, None
    while pos < len(data):
        h = data[pos:pos+60]
        assert h[58:] == b'\x60\n' and pos % 2 == 0
        n = int(h[48:58])
        extra = int(h[3:16]) if h.startswith(b'#1/') else 0
        raw = data[pos+60:pos+60+extra] if extra else h[:16].rstrip(b' /')
        name = raw.rstrip(b'\0').decode()
        payload = pos+60+extra
        content = data[payload:pos+60+n]
        assert extra <= n and len(content) == n-extra and '\0' not in name
        assert not payload % 8, (name, payload)
        if darwin:
            assert not pos % 8 and not len(content) % 8
        if name.startswith('__.SYMDEF'):
            assert pos == 8
            label, table = name, content
        else:
            positions[pos] = len(records)
            records.append((name, content))
        pos += 60+n
        if n % 2:
            assert data[pos:pos+1] == b'\n'
            pos += 1
    assert pos == len(data)
    if label is None:
        return records, None, None
    field = struct.Struct(order + ('Q' if '_64' in label else 'I'))
    w = field.size
    size, = field.unpack_from(table)
    assert size % (2*w) == 0
    length, = field.unpack_from(table, w+size)
    names = table[2*w+size:2*w+size+length]
    assert len(names) == length and not any(table[2*w+size+length:])
    entries = []
    for offset in range(w, size+w, 2*w):
        idx, = field.unpack_from(table, offset)
        target, = field.unpack_from(table, offset+w)
        entries.append((names[idx:names.index(0, idx)].decode(), positions[target]))
    return records, label, entries


def verify_tools(work, tools, file, data, records, entries):
    if not tools:
        return
    path = work / file
    path.write_bytes(data)
    names = subprocess.check_output([tools / 'llvm-ar', 't', path], text=True).splitlines()
    assert names == [name for name, _ in records], (file, names)
    lines = subprocess.check_output([tools / 'llvm-nm', '--print-armap', path], text=True)
    expect = [f'{name} in {records[i][0]}' for name, i in entries]
    assert lines.splitlines()[1:1+len(expect)] == expect, (file, lines, expect)


def check(work, bin_dir, tools, link):
    files = fixture_manifest(builder, ROOT / 'user/desktop-manifest.json')
    manifest = {p: files[p] for p in ('/PROGRAMS/RUN.BIN', '/PROGRAMS/TERM.BIN',
                                      '/PROGRAMS/OBJCOPY.BIN', '/PROGRAMS/STRIP.BIN')}
    if link:
        manifest['/PROGRAMS/TCC.BIN'] = files['/PROGRAMS/TCC.BIN']
    fork = Path(os.environ.get('FASM2_DIR', ROOT.parent / 'fasm2')).resolve()
    assembler = os.environ.get('FASMG', fork / 'build/fasm2-bootstrap/fasmg-macos-x64')
    runner = work / 'bsd.bin'
    defines = ['-iLINK_TEST=1'] if link else []
    subprocess.run([assembler, "-iInclude 'fasm2.inc'", *defines, HERE / 'objcopy-bsd.asm', runner],
                   env=dict(os.environ, INCLUDE=str(fork / 'include')), check=True)
    manifest['/BSD.BIN'] = runner
    pair = [(LONG, OBJ), ('second member.o', OBJ)]
    narrow = archive(pair, '__.SYMDEF SORTED')
    wide = archive(pair, '__.SYMDEF_64 SORTED')
    empty = extended('__.SYMDEF', bytes(8), 8)
    gnu64 = MAGIC+member('/SYM64/', struct.pack('>QQ', 1, 88)+b'old\0')+member('test.o/', OBJ)

    def damaged(image, offset, value, order='<'):
        start = 8+60+int(image[11:24])+offset
        return image[:start]+struct.pack(order+'I', value)+image[start+4:]

    big = archive(pair, '__.SYMDEF SORTED', order='>')
    big64 = archive(pair, '__.SYMDEF_64 SORTED', order='>')

    sources = {
        '/BSD.A': mixed(work, tools, 'bsd'), '/DARWIN.A': mixed(work, tools, 'darwin'),
        '/SORT.A': narrow, '/SORT64.A': wide, '/WIDE.A': archive(pair, '__.SYMDEF_64'),
        '/CLASSIC.A': archive(pair, classic=True),
        '/BE32.A': archive(pair, classic=True, order='>'),
        '/BE64.A': archive(pair, '__.SYMDEF_64', order='>'),
        '/BES32.A': big, '/BES64.A': big64, '/DUAL.A': dual_length(),
        '/BADHIGH.A': damaged(big64, 16, 1, '>'),
        '/HIGHNAME.A': damaged(big64, 8, 1, '>'),
        '/HIGHSIZE.A': damaged(big64, 0, 1, '>'),
        '/HIGHSTR.A': damaged(big64, 24, 1, '>'),
        '/MIDSTR.A': damaged(big, 4, 1, '>'),
        '/SWAPPED.A': damaged(big, 12, 8),  # only the string size is little endian
        '/BADPOS.A': damaged(big, 8, 10, '>'),
        '/GNU64.A': gnu64,
        '/BADGNU.A': gnu64[:76]+struct.pack('>I', 1)+gnu64[80:],
        '/MAIN.C': b'''extern long very_visible, very_A;
long very_external=7;
int main(void) {
    return very_visible!=(long)&very_A-2 || very_A!=(long)&very_external-1;
}
''',
        '/OTHER.C': b'''extern long visible, zz;
long external=7;
int main(void) { return zz!=(long)&visible; }
''',
        '/PLAIN.A': archive(DATA, label=None, classic=True),
        '/EMPTY.A': MAGIC+empty, '/SAFE': b'unchanged',
        '/BADLEN.A': MAGIC+member('#1/500', b'bad'),
        '/BADPAD.A': MAGIC+member('#1/9', b'four\0junk'+OBJ),
        '/BADPATH.A': MAGIC+extended('../file', OBJ, 8),
        '/BADNAME.A': MAGIC+member('#1/0', OBJ),
        '/TWOMAP.A': MAGIC+empty+empty,
        '/BADOFF.A': damaged(narrow, 8, 8),
        '/BADSTR.A': damaged(narrow, 4, 12),
        '/BADSIZE.A': damaged(narrow, 0, 7),
        '/BAD64.A': damaged(wide, 20, 1),
        '/BADEND.A': damaged(narrow, 20, 123 << 24),
        '/BROKEN.A': narrow+extended('later.o', OBJ[:-11], len(narrow)),
    }
    for i, (name, data) in enumerate(sources.items()):
        path = work / f'source-{i}'
        path.write_bytes(data)
        manifest[name] = path
    disk = work / 'disk.img'
    disk.write_bytes(builder['build_image'](manifest=manifest, include_roms=False,
                                            writable_paths=('/SAFE', '/BADOFF.A', '/BADHIGH.A'))[0])
    art = work / 'vm'
    with setup['machine'](art, bin_dir, disk, pcie=True):
        _, run, line, _ = ktcc['compiler_session'](art, disk, timeout=65)
        run('term --exec /bsd.bin')
        line('[Program exited] Status 0')
    read = ktcc['Fat32'](disk.read_bytes(), long_names=True).read
    for name, orig in sources.items():
        assert read(name) == orig, name

    def renamed(name):
        return 'very_'+{'alpha': 'A', 'self': 'B'}.get(name, name)

    for path in ('BOUT.A', 'DOUT.A', 'BCLEAN.A', 'DCLEAN.A'):
        data = read('/'+path)
        darwin = path.startswith('D')
        records, label, entries = parse(data, darwin=darwin)
        assert label == '__.SYMDEF'
        assert [n for n, _ in records] == [n for n, _ in DATA]
        original = parse(sources['/DARWIN.A' if darwin else '/BSD.A'])[0]
        assert records[0] == original[0] and records[-1] == original[-1]
        assert entries == [(renamed(s), 1) for s in (
            'visible', 'alpha', 'hidden', 'weak', 'internal', 'pool', 'unused')]+[('very_B', 2)]
        assert elf(records[1][1])[1] == [
            (off, typ, renamed(n), add) for off, typ, n, add in elf(OBJ)[1]]
        verify_tools(work, tools, path, data, records, entries)
    assert read('/DONE.A') == read('/AGAIN.A')
    assert parse(read('/PLAINOUT.A'))[1] is None
    assert parse(read('/ALL.A'))[1] is None
    assert parse(read('/COPY.A')) == ([], '__.SYMDEF', [])
    print('PASS BSD and Darwin inline names, data and alignment, ELF/COFF maps, relocations and stripping')
    for path, expected in [('SO.A', '__.SYMDEF SORTED'), ('SO64.A', '__.SYMDEF_64 SORTED'),
                           ('WO.A', '__.SYMDEF_64'), ('CO.A', '__.SYMDEF')]:
        data = read('/'+path)
        records, label, entries = parse(data)
        assert label == expected and [n for n, _ in records] == [n for n, _ in pair]
        index = []
        for i, (_, obj) in enumerate(records):
            syms, refs = elf(obj)
            bindings = {s[0]: s[1] for s in syms}
            assert bindings['alpha'] == 0 and bindings['visible'] == 2 and 'zz' in bindings
            assert any(n == 'zz' for _, _, n, _ in refs)
            index.extend((name, i) for name, bind, typ, _, sec, _, _ in syms
                         if bind in (1, 2) and sec and typ not in (3, 4))
        if label.endswith(' SORTED'):
            index.sort(key=lambda item: item[0])
        assert entries == index, (path, entries, index)
        verify_tools(work, tools, path, data, records, entries)
        other = {'CO.A': 'B32.A', 'WO.A': 'B64.A', 'SO.A': 'BS32.A', 'SO64.A': 'BS64.A'}[path]
        # LLVM's ranlib reader on a little-endian host does not serve as
        # an endian-independent oracle. Decode each guest offset ourselves.
        assert parse(read('/'+other), order='>') == (records, label, entries), other
    print('PASS classic, sorted and 64-bit ranlib maps, stable duplicates, bad inputs and write protection')
    records, label, entries = parse(read('/RETRY.A'), order='>')
    assert label == '__.SYMDEF' and records[3] == ('memo', b'not an object')
    assert entries and {index for _, index in entries} == {1}
    assert parse(read('/BENONE.A'))[1] is None
    print('PASS big-endian BSD32/64 sorted and unsorted, ambiguous lengths and malformed map protection')
    data = read('/GO64.A')
    assert data[8:24].rstrip() == b'/SYM64/'
    length = int(data[56:66])
    n, = struct.unpack_from('>Q', data, 68)
    offsets = struct.unpack_from(f'>{n}Q', data, 76)
    start = 68+length+length % 2
    assert all(pos == start for pos in offsets) and data[start:start+7] == b'test.o/'
    names = data[76+8*n:68+length].split(b'\0')
    assert names == [b'visible', b'zz', b'weak', b'internal', b'pool', b'unused', b'']
    verify_tools(work, tools, 'GO64.A', data, [('test.o', data[start+60:])],
                 [(s.decode(), 0) for s in names[:-1]])
    print('PASS 64-bit GNU archive offsets and preserved map format')
    if link:
        assert read('/RUNME.BIN').startswith(b'K64APP01')
        print('PASS KTCC linked and ran relocated little/big-endian BSD, Darwin, sorted 64-bit and GNU64 members')
    if tools:
        print(f'PASS llvm-ar member lists and llvm-nm --print-armap ({tools})')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir', type=Path, default=ROOT / 'build/fasm2')
    parser.add_argument('--require-llvm', action='store_true')
    parser.add_argument('--link', action=argparse.BooleanOptionalAction, default=True,
                        help='link and run the rewritten libraries with KTCC (default enabled)')
    args = parser.parse_args()
    tools = llvm_tools()
    if args.require_llvm and not tools:
        parser.error('Set LLVM_BIN to a directory containing llvm-ar and llvm-nm')
    with tempfile.TemporaryDirectory(prefix='k64-objcopy-bsd.', dir='/tmp') as tmp:
        check(Path(tmp), args.bin_dir.resolve(), tools, args.link)
