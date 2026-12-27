#!/usr/bin/env python3
"""Build, update, validate and materialize GNU thin archives in a K64 guest."""
import argparse
import os
from pathlib import Path
import runpy
import struct
import subprocess
import tempfile

from fixture_manifest import fixture_manifest

HERE = Path(__file__).resolve().parent
suite = runpy.run_path(str(HERE / 'check-ar-bsd.py'))
ROOT, setup, ktcc, builder, member, OBJ, llvm_tools, inspect, EXPORTS = (
    suite[key] for key in ('ROOT', 'setup', 'ktcc', 'builder', 'member', 'OBJ',
                           'llvm_tools', 'inspect', 'EXPORTS'))
MAGIC = b'!<thin>\n'


def thin(data):
    """Read proxy headers without ever advancing by an external file's size."""
    assert data.startswith(MAGIC)
    table = index = None
    records, headers = [], {}
    pos = 8
    while pos < len(data):
        head = data[pos:pos+60]
        assert len(head) == 60 and head[58:] == b'`\n' and not pos % 2
        name, size = head[:16].rstrip(), int(head[48:58])
        if name in (b'/', b'//'):
            body = data[pos+60:pos+60+size]
            assert len(body) == size
            if name == b'/':
                assert pos == 8
                index = body
            else:
                assert table is None and not records
                table = body
            pos += 60+size+size % 2
        else:
            assert name.startswith(b'/') and table
            off, _, origin = name[1:].partition(b':')
            start = int(off)
            assert not start or table[start-1] == 10
            name = table[start:table.index(b'/\n', start)].decode()
            headers[pos] = len(records)
            records.append((name, int(origin or 0), size))
            pos += 60
    assert pos == len(data)
    if index is None:
        return records, None
    n, = struct.unpack_from('>I', index)
    targets = struct.unpack_from(f'>{n}I', index, 4)
    symbols = index[4+4*n:].rstrip(b'\0').split(b'\0') if n else []
    assert len(symbols) == n
    return records, [(sym.decode(), headers[target]) for sym, target in zip(symbols, targets)]


def proxy(name=b'unit.o', ref='/0'):
    return MAGIC+member('//', name+b'/\n')+member(ref, b'')[:60]


def check(work, bin_dir, tools):
    files = fixture_manifest(builder, ROOT / 'user/desktop-manifest.json')
    manifest = {p: files[p] for p in ('/PROGRAMS/RUN.BIN', '/PROGRAMS/TERM.BIN',
                                      '/PROGRAMS/AR.BIN', '/PROGRAMS/TCC.BIN')}
    host = proxy(b'src/demo.o')
    if tools:
        (work / 'src').mkdir(exist_ok=True)
        (work / 'src/demo.o').write_bytes(OBJ)
        subprocess.run([tools / 'llvm-ar', 'rcsT', 'host.a', 'src/demo.o'], cwd=work, check=True)
        host = (work / 'host.a').read_bytes()
    broken = [
        proxy(b'missing.o'), proxy(b'bad02.a'), proxy(b'/normal.a', '/0:8'),
        proxy(b'/normal.a', '/0:99'), proxy(b'/nested.a', '/0:8'), proxy(b'unit.o', '/0:0'),
        proxy(b'unit.o', '/1'), proxy(b'unit.o', '/0:bad'), proxy(b'../unit.o'),
        proxy(b'unit.o\0tail'), proxy(b'unit.o', 'unit.o/'), proxy()[:-1],
        proxy()+b'garbage', MAGIC+member('/', struct.pack('>II', 1, 8)+b'a\0')+proxy()[8:],
        proxy(b'bad.o'), proxy(b'/normal.a', '/0:99999999999'),
    ]
    bad = {f'/BAD{i:02}.A': data for i, data in enumerate(broken, 1)}
    sources = {
        '/LIB/KEEP': b'lib', '/SRC/DEMO.O': OBJ, '/HOST.A': host, '/BAD.O': OBJ[:-11],
        '/A/NOTE FILE': b'first\n', '/B/NOTE FILE': b'second\n', '/NOTE FILE': b'unchanged',
        '/OLD.C': b'int stale(void){return 1;}\n',
        '/UNIT.C': b'int seed(void); int answer(void){return seed()+2;}\n',
        '/SEED.C': b'int seed(void){return 40;}\n',
        '/MAIN.C': b'int answer(void); int main(void){return answer()!=42;}\n',
        '/MIX.MRI': (b'CREATE /mix.a\nADDLIB /nested.a (seed.o)\nADDLIB /lib/rel.a (unit.o)\n'
                     b'DIRECTORY /edit.a /list.txt\nSAVE\nOPEN /flat.a\nSAVE\nEND\n'),
        '/BAD.MRI': b'OPEN /edit.a\nEXTRACT "note file"\nEND\n',
        **bad,
    }
    fork = Path(os.environ.get('FASM2_DIR', ROOT.parent / 'fasm2')).resolve()
    assembler = os.environ.get('FASMG', fork / 'build/fasm2-bootstrap/fasmg-macos-x64')
    runner = work / 'thin.bin'
    subprocess.run([assembler, "-iInclude 'fasm2.inc'", f'-iBAD_COUNT = {len(bad)}',
                    HERE / 'ar-thin.asm', runner], env=dict(os.environ, INCLUDE=str(fork / 'include')),
                   check=True)
    manifest['/THIN.BIN'] = runner
    for i, (name, data) in enumerate(sources.items()):
        path = work / f'source-{i}'
        path.write_bytes(data)
        manifest[name] = path
    disk = work / 'disk.img'
    writable = ['/NOTE FILE', '/HOST.A', *bad]
    disk.write_bytes(builder['build_image'](manifest=manifest, include_roms=False,
                                            writable_paths=writable)[0])
    art = work / 'vm'
    with setup['machine'](art, bin_dir, disk, pcie=True):
        _, run, line, _ = ktcc['compiler_session'](art, disk, timeout=75)
        run('term --exec /thin.bin')
        line('[Program exited] Status 0')
        line('/b/note file')
        line('second')
    read = ktcc['Fat32'](disk.read_bytes(), long_names=True).read
    for path, orig in sources.items():
        if path != '/HOST.A':
            assert read(path) == orig, path
    unit, seed = read('/UNIT.O'), read('/SEED.O')
    rel = read('/LIB/REL.A')
    exports = [('answer', 0), ('seed', 1)]
    assert thin(rel) == ([('../unit.o', 0, len(unit)), ('../seed.o', 0, len(seed))], exports)
    assert thin(read('/RAW.A')) == ([('/unit.o', 0, len(unit)), ('/a/note file', 0, 6)], None)
    assert thin(read('/EDIT.A')) == ([('/unit.o', 0, len(unit)), ('/b/note file', 0, 7),
                                     ('/seed.o', 0, len(seed))], [('answer', 0), ('seed', 2)])
    assert read('/LIST.TXT').splitlines() == [b'/unit.o', b'/b/note file', b'/seed.o']
    assert thin(read('/REPLACE.A')) == ([('/b/note file', 0, 7)], [])
    assert thin(read('/HOST.A')) == ([('src/demo.o', 0, len(OBJ))], [(s, 0) for s in EXPORTS])
    print('PASS thin paths, duplicate basenames, changed external symbols, extraction refusal and invalid inputs')
    normal = read('/NORMAL.A')
    first = normal.index(b'unit.o/ ')
    second = normal.index(b'seed.o/ ')
    assert thin(read('/NESTED.A')) == ([('/normal.a', first, len(unit)),
                                       ('/normal.a', second, len(seed))], exports)
    flat, _ = inspect(read('/FLAT.A'))
    assert flat == [('seed.o', seed), ('unit.o', unit), ('unit.o', unit)]
    assert inspect(read('/MIX.A')) == ([('unit.o', unit), ('seed.o', seed)],
                                      [('answer', 'unit.o'), ('seed', 'seed.o')])
    assert read('/GO.BIN').startswith(b'K64APP01')
    print('PASS nested header origins, thin flattening, MRI materialization, KTCC link and execution')
    if tools:
        (work / 'lib').mkdir(exist_ok=True)
        (work / 'lib/rel.a').write_bytes(rel)
        (work / 'unit.o').write_bytes(unit)
        (work / 'seed.o').write_bytes(seed)
        listing = subprocess.check_output([tools / 'llvm-ar', 't', 'lib/rel.a'], cwd=work, text=True)
        assert [Path(p).name for p in listing.splitlines()] == ['unit.o', 'seed.o']
        directory = subprocess.check_output([tools / 'llvm-nm', '--print-armap', 'lib/rel.a'],
                                            cwd=work, text=True)
        assert [s.split(' in ')[0] for s in directory.splitlines()[1:3]] == ['answer', 'seed']
        print(f'PASS llvm-ar and llvm-nm thin archive interoperability ({tools})')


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
    with tempfile.TemporaryDirectory(prefix='k64-ar-thin.', dir='/tmp') as tmp:
        check(Path(tmp), args.bin_dir.resolve(), tools)
