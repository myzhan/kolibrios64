#!/usr/bin/env python3
"""Batch-convert mixed-size AMD64 archive members and run dependent KTCC clients."""
import argparse
from pathlib import Path
import runpy
import struct
import subprocess
import tempfile

from fixture_manifest import fixture_manifest

HERE = Path(__file__).resolve().parent
wide = runpy.run_path(str(HERE/'check-objconv-bigobj.py'))
archive = runpy.run_path(str(HERE/'check-ar.py'))
ROOT, CONV, suite = (wide[k] for k in ('ROOT', 'CONV', 'suite'))
member, MAGIC = archive['member'], archive['MAGIC']
clink = wide['legacy']['clink']
# -lib sorts additions by member name. Place the definition before its
# dependent so the KTCC link also exercises a backward archive reference.
LONG = 'a_very_long_defined_data'
DEFS = {'source', 'absolute', 'common', 'realabs', 'realcom'}


def bridge():
    # A normal COFF object refers to the second 64-bit integer in the
    # preceding BigObj. Keep the odd-size padding outside the payload.
    sym = clink['SYM']
    return clink['standard'](struct.pack('<Q', 8), [
        sym.pack(b'bridge', 0, 1, 0, 2, 0), sym.pack(b'source', 0, 0, 0, 2, 0)
    ], [(0, 1, 1)])+b'\0'


def windows(data):
    # Check both the BE address map and the sorted LE linker member.
    pos, records, maps, table = 8, {}, [], b''
    assert data[:8]==MAGIC
    while pos<len(data):
        raw = data[pos:pos+60]
        assert pos%2==0 and raw[58:]==b'\x60\n'
        key, size = raw[:16].decode().strip(), int(raw[48:58])
        item = data[pos+60:pos+60+size]
        assert len(item)==size
        if key=='/':
            maps.append(item)
        elif key=='//':
            assert not table
            table = item
        else:
            if key.startswith('/'):
                off = int(key[1:])
                assert off==0 or table[off-1]==0
                key = table[off:table.index(b'\0', off)].decode()
            else:
                assert key.endswith('/')
                key = key[:-1]
            records[pos]=(key, item)
        pos+=60+size
        if size&1:
            assert data[pos:pos+1]==b'\n'
            pos+=1
    assert pos==len(data) and len(maps)==2
    first, second = maps
    n, = struct.unpack_from('>I', first)
    names = first[4+4*n:].split(b'\0')
    assert len(names)==n+1 and names[-1]==b''
    offsets = struct.unpack_from(f'>{n}I', first, 4)
    unsorted = [(name.decode(), records[off][0]) for name, off in zip(names[:-1], offsets, strict=True)]
    m, = struct.unpack_from('<I', second)
    assert m==len(records) and struct.unpack_from(f'<{m}I', second, 4)==tuple(records)
    assert struct.unpack_from('<I', second, 4+4*m)==(n,)
    owners = struct.unpack_from(f'<{n}H', second, 8+4*m)
    assert all(1<=i<=m for i in owners)
    names = second[8+4*m+2*n:].split(b'\0')
    assert len(names)==n+1 and names[-1]==b''
    files = list(records.values())
    pairs = [(name.decode(), files[i-1][0]) for name, i in zip(names[:-1], owners, strict=True)]
    assert pairs==sorted(unsorted)
    return files, pairs


def broken():
    obj = bridge()
    record = member('bridge.obj/', obj)
    tail = MAGIC+record
    yield tail[:-1]
    yield tail[:-1]+b'!'
    yield tail[:66]+b'??'+tail[68:]
    yield tail[:56]+b'9999999999'+tail[66:]
    yield tail+member('short.obj/', b'bad')
    yield tail+member('imp.obj/', wide['coff']['short'](b'imported'))
    yield tail+member('index.obj/', bytes.fromhex('0000ffff02006486')+bytes(36)+struct.pack('<III', 65536, 0, 0))
    yield MAGIC+member('//', b'bad_name.obj')+member('/0', obj)
    yield MAGIC+member('//', b'one.obj/\n')+member('/1', obj)
    yield MAGIC+member('#1/999', obj)
    yield MAGIC+member('/', struct.pack('>II', 1, 9)+b'code\0')+record
    # The second linker member names a nonexistent member number.
    first = member('/', struct.pack('>I', 0))
    bad = struct.pack('<IIIH', 1, 8+len(first)+60+16, 1, 2)+b'a\0'
    yield MAGIC+first+member('/', bad)+record
    bad = bytearray(wide['synthetic'](32768))
    struct.pack_into('<I', bad, 56+40*32768+48+4, 1)  # relocation targets AUX record
    yield tail+member('late.obj/', bad)


def verify(work, read, llvm, source):
    files, pairs = windows(read('/direct.lib'))
    assert files==[(LONG+'.obj', source), ('bridge.obj', bridge())]
    assert pairs==sorted([(k, LONG+'.obj') for k in DEFS|{'linkptr'}]+[('bridge', 'bridge.obj')])
    for name in ('map64', 'bsd'):
        files, pairs = archive['inspect'](read('/'+name+'.a'))
        assert len(files)==1 and pairs==[('bridge', LONG+'.o')]
    for name in ('lib/libone.a', 'two.lib', 'lib/libthree.a'):
        data = read('/'+name)
        coff = name.endswith('lib')
        suffix = '.obj' if coff else '.o'
        files, pairs = (windows if coff else archive['inspect'])(data)
        assert [key for key, _ in files]==[LONG+suffix, 'bridge'+suffix]
        assert sorted(pairs)==sorted([(k, LONG+suffix) for k in DEFS|{'exposed'}]+[('bridge', 'bridge'+suffix)]), pairs
        if coff:
            assert wide['BIG'].unpack_from(files[0][1])[6]==65537
        else:
            sections, _, symbols, rels = wide['inspect'](files[0][1])
            assert symbols['exposed'][1]==sections['.refs'][0]>65535
            assert rels['.rela.refs'][0]==(0, 'source', 1, 8)
        if llvm:
            path = work/Path(name).name
            path.write_bytes(data)
            listing = subprocess.check_output([llvm/'llvm-ar', 't', path]).decode().splitlines()
            assert listing==[item[0] for item in files]
            result = subprocess.run([llvm/'llvm-nm', '--print-armap', '--extern-only', path],
                                    capture_output=True, check=True)
            assert not result.stderr and ('source in '+LONG+suffix).encode() in result.stdout
            assert ('bridge in bridge'+suffix).encode() in result.stdout
    if llvm:
        print('PASS LLVM archive listings and public symbol indices for GNU and COFF')
    print('PASS BigObj and ordinary COFF members, byte-exact insertion, long names and both Windows indexes')


def check(work, bin_dir, require):
    llvm = runpy.run_path(str(HERE/'check-objcopy-bsd.py'))['llvm_tools']()
    if require and not llvm:
        raise RuntimeError('LLVM tools not found')
    manifest = fixture_manifest(suite['builder'], ROOT/'user/desktop-manifest.json')
    extra = {'/PROGRAMS/OBJCONV.BIN': manifest['/PROGRAMS/OBJCONV.BIN']}
    source = wide['synthetic'](65537)
    label = (LONG+'.obj').encode()
    longtable = member('//', label+b'/\n')
    address = 8+60+24+len(longtable)
    directory = member('/SYM64/', struct.pack('>QQ', 1, address)+b'bridge\0\0')
    inline = b'folder/'+label+b'\0\0'
    inputs = {LONG+'.obj': source, 'bridge.obj': bridge(), 'guard.a': b'original',
              'map64.lib': MAGIC+directory+longtable+member('/0', bridge()),
              'bsd.lib': MAGIC+member('#1/'+str(len(inline)), inline+bridge()),
              'main.c': b'extern long long *bridge; int main(void){return *bridge;}'}
    cases = [
        (CONV+f'-fcoff64 -lib /direct.lib /{LONG}.obj /bridge.obj', 0),
        (CONV+'-felf64 -nr:linkptr:exposed /direct.lib /lib/libone.a', 0),
        ('/main.c -L/lib -lone -o /first.bin', 0), ('!/first.bin', 42),
        (CONV+'-fcoff64 /lib/libone.a /two.lib', 0),
        (CONV+'-felf64 /two.lib /lib/libthree.a', 0),
        ('/main.c -L/lib -lthree -o /third.bin', 0), ('!/third.bin', 42),
        (CONV+'-felf64 /map64.lib /map64.a', 0),
        (CONV+'-felf64 /bsd.lib /bsd.a', 0),
    ]
    for i, bad in enumerate(broken()):
        inputs[f'bad{i}.lib'] = bad
        cases.append((CONV+f'-felf64 /bad{i}.lib /guard.a', None))
    for name, data in inputs.items():
        path = work/name
        path.write_bytes(data)
        extra['/'+name] = path
    extra['/LIB/KEEP'] = work/'guard.a'
    results = suite['run_batch'](work, bin_dir, extra, [cmd for cmd, _ in cases], memory=512, disk_mib=96)
    for (cmd, expected), (status, log) in zip(cases, results, strict=True):
        ok = status and b'Error ' in log if expected is None else status==expected
        assert ok, (cmd, status, log[:400])
    read = suite['fat']['Fat32']((work/'disk.img').read_bytes(), long_names=True).read
    assert read('/guard.a')==b'original' and read('/'+LONG+'.obj')==source
    print('PASS Objconv LIB to GNU ar to LIB to GNU ar, KTCC lazy cross-member links and execution')
    print(f'PASS {sum(expected is None for _, expected in cases)} bad archives rejected without replacing output')
    verify(work, read, llvm, source)


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir', type=Path, default=ROOT/'build/fasm2')
    parser.add_argument('--require-llvm', action='store_true')
    args = parser.parse_args()
    with tempfile.TemporaryDirectory(prefix='k64-objconv-archive.', dir='/tmp') as tmp:
        check(Path(tmp), args.bin_dir.resolve(), args.require_llvm)
