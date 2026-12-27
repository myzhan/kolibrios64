#!/usr/bin/env python3
"""Rewrite extended ELF64 section indices in objcopy and strip and link with KTCC."""
import argparse
from pathlib import Path
import runpy
import struct
import subprocess
import tempfile

HERE = Path(__file__).resolve().parent
wide = runpy.run_path(str(HERE/'check-ktcc-sections.py'))
suite = wide['suite']
group = runpy.run_path(str(HERE/'check-objcopy-group.py'))
ar = runpy.run_path(str(HERE/'check-ar.py'))
Object, HEADER = group['Object'], group['SECTION']
COPY = '!/PROGRAMS/OBJCOPY.BIN '
STRIP = '!/PROGRAMS/STRIP.BIN '
LIMIT = wide['LIMIT']


def high_groups(unit):
    """Move complete COMDATs, signatures and relocation targets past 16 bits."""
    obj = Object(unit)
    data = bytearray(unit[:obj.start])
    shift = 65536
    count = len(obj.headers)+shift+1
    shstr, = struct.unpack_from('<H', data, 62)
    comment = obj.headers[obj.names.index('.comment')][0]
    sym = obj.names.index('.symtab')
    table = bytearray(HEADER.pack(0, 0, 0, 0, 0, count, shstr+shift, 0, 0, 0))
    table.extend(HEADER.pack(comment, 1, 0, 0, 0, 0, 0, 0, 1, 0)*shift)
    indices = bytearray()
    for old in obj.headers[1:]:
        h = list(old)
        if h[6]:
            h[6] += shift
        if h[1] == 4:
            h[7] += shift
        if h[1] == 2:
            for off in range(h[4]+6, h[4]+h[5], 24):
                i, = struct.unpack_from('<H', data, off)
                if 0 < i <= LIMIT:
                    struct.pack_into('<H', data, off, 0xffff)
                    indices.extend(struct.pack('<I', i+shift))
                else:
                    indices.extend(bytes(4))
        if h[1] == 17:
            for off in range(h[4]+4, h[4]+h[5], 4):
                i, = struct.unpack_from('<I', data, off)
                struct.pack_into('<I', data, off, i+shift)
        table.extend(HEADER.pack(*h))
    table.extend(HEADER.pack(0, 18, 0, 0, len(data), len(indices), sym+shift, 0, 4, 4))
    data.extend(indices)
    data.extend(bytes(-len(data) % 8))
    struct.pack_into('<Q', data, 40, len(data))
    struct.pack_into('<HH', data, 60, 0, 0xffff)
    return data+table


def invalid():
    yield from wide['malformed']()
    # Make a compact two-symbol object with a valid but all-zero SHNDX.
    # Both tables precede the section headers so every mutation is local.
    unit = wide['many_sections'](1, 'short')
    start, = struct.unpack_from('<Q', unit, 40)
    data = bytearray(unit[:start]+bytes(56)+unit[start:])
    data.extend(HEADER.pack(0, 18, 0, 0, start+48, 8, 2, 0, 4, 4))
    start += 56
    struct.pack_into('<Q', data, 40, start)
    struct.pack_into('<H', data, 60, 5)
    struct.pack_into('<QQ', data, start+2*64+24, start-56, 48)
    duplicate = data+data[-64:]
    struct.pack_into('<H', duplicate, 60, 6)
    yield 'twice', duplicate
    for name, offset, fmt, value in [
        ('lowcount', 60, 'H', 0), ('stale', start+32, 'Q', 5),
        ('stalelink', start+40, 'I', 1), ('flags', start+4*64+8, 'Q', 1),
        ('entsize', start+4*64+56, 'Q', 8), ('info', start+4*64+44, 'I', 1),
        ('unaligned', start+4*64+24, 'Q', start-7),
        ('extra', start-4, 'I', 65536), ('reserved', start-56+30, 'H', 0xff00),
    ]:
        broken = bytearray(data)
        struct.pack_into('<'+fmt, broken, offset, value)
        yield name, broken
    struct.pack_into('<H', data, start-56+30, 0xffff)
    for name, number in [('lowindex', 3), ('past', 65536), ('missing', 0)]:
        struct.pack_into('<I', data, start-4, number)
        yield name, bytes(data)


def verify_local(data):
    names, symbols = wide['inspect_extended'](data)
    assert names > 65536 and b'entry' in symbols and b'late' not in symbols
    for key, expected in [(b'a', 0xfff0), (b'b', 0xfff1), (b'c', 0xffff)]:
        assert symbols[key] == (0xffff, expected), (key, symbols[key])
    start, = struct.unpack_from('<Q', data, 40)
    headers = list(HEADER.iter_unpack(data[start:]))
    table, = (s for s in headers if s[1] == 2)
    strs = headers[table[6]]
    labels = []
    for i in range(table[5]//24):
        name, info = struct.unpack_from('<IB', data, table[4]+24*i)
        off = strs[4]+name
        labels.append(data[off:data.index(0, off)])
        assert (info >> 4 == 0) == (i < table[7])
    assert labels.index(b'c') < labels.index(b'a')
    rels, = (s for s in headers if s[1] == 4 and s[5])
    assert [labels[info >> 32] for _, info, _ in
            struct.iter_unpack('<QQq', data[rels[4]:rels[4]+rels[5]])] == [b'a', b'b', b'c', b'common']


def check(work, bin_dir, llvm):
    files = suite['fixture_manifest'](suite['builder'], suite['ROOT']/'user/desktop-manifest.json')
    extra = {p: files[p] for p in ('/PROGRAMS/OBJCOPY.BIN', '/PROGRAMS/STRIP.BIN')}
    ext = wide['extended_object']()
    wide['inspect_extended'](ext)
    unit = wide['compile_unit']('group_sum', 1, 8)
    source = ar['MAGIC']+ar['member']('/', bytes(4))+ar['member']('ext.o/', ext)+ar['member']('tiny.o/', unit)
    bad = {name+'.o': data for name, data in invalid()}
    for name, data in {
        'ext.o': ext, 'groups.o': high_groups(unit), 'source.a': source, **bad,
        'local.c': b'extern int a,b,common; int entry(void); int main(void){a=10;b=28;common=4;return entry();}\n',
        'run.c': b'extern int a,b,c,common; int entry(void); int main(void){a=10;b=20;c=8;common=4;return entry();}\n',
        'guard': b'untouched',
    }.items():
        path = work/name
        path.write_bytes(data)
        extra['/'+name] = path
    # The first KTCC link moves a and b onto the values used by ABS and
    # COMMON. Drop one unused section to place c on the XINDEX value itself.
    cases = [
        ('-r /ext.o -o /part.o', 0),
        (COPY+'-L c --redefine-sym late=entry -R .storage0 /part.o /local.o', 0),
        (STRIP+'-S -o /clean.o /local.o', 0),
        ('/local.c /clean.o -o /run.bin', 0), ('!/run.bin', 42),
        (COPY+'--globalize-symbol c -j .storage65515 -j .storage65516 -j .storage65530 '
              '-j .late /clean.o /compact.o', 0),
        ('/run.c /compact.o -o /run.bin', 0), ('!/run.bin', 42),
        (STRIP+'-s -o /stripped.o /ext.o', 0),
        (STRIP+'-S -R .comment -o /small.o /groups.o', 0),
        (COPY+'--redefine-sym late=entry /source.a /out.a', 0),
        ('/run.c /out.a -o /run.bin', 0), ('!/run.bin', 42),
        (COPY+'-I binary -O elf64-x86-64 /guard /marker.o', 0),
        (COPY+'-O binary /marker.o /safe', 0),
        *((STRIP+'-s -o /safe /'+name, 1) for name in bad),
        (COPY+'-O binary /past.o /safe', 1),
    ]
    results = suite['run_batch'](work, bin_dir, extra, [cmd for cmd, _ in cases],
                                 memory=256, disk_mib=64)
    for (cmd, expected), (status, log) in zip(cases, results, strict=True):
        assert status == expected, (cmd, expected, status, log[:300])
        if expected == 1:
            assert b'invalid or unsupported ELF64 input' in log, (cmd, log)
    read = suite['fat']['Fat32']((work/'disk.img').read_bytes(), long_names=True).read
    assert read('/safe') == b'untouched' and read('/ext.o') == ext
    verify_local(read('/local.o'))
    verify_local(read('/clean.o'))
    compact = Object(read('/compact.o'))
    assert compact.headers[0] == (0,)*10 and not any(h[1] == 18 for h in compact.headers)
    syms = {s[0]: s[4] for s in compact.syms}
    assert syms['absolute'] == 0xfff1 and syms['common'] == 0xfff2
    assert compact.names[syms['c']] == '.storage65530'
    raw = read('/stripped.o')
    start, = struct.unpack_from('<Q', raw, 40)
    assert struct.unpack_from('<H', raw, 60) == (0,)
    assert HEADER.unpack_from(raw, start)[5]*64 == len(raw)-start
    assert all(h[1] not in (2, 4, 18) for h in HEADER.iter_unpack(raw[start:]))
    original, small = Object(unit), Object(read('/small.o'))
    assert original.description() == small.description() and original.references() == small.references()
    entries, exports = ar['inspect'](read('/out.a'))
    assert ('entry', 'ext.o') in exports and ('late', 'ext.o') not in exports
    wide['inspect_extended'](entries[0][1])
    assert Object(entries[1][1]).description() == original.description()
    print(f'PASS {len(cases)} commands, extended ELF64, high COMDATs, mixed ar, KTCC links and protected outputs')
    if llvm:
        for name in ('clean.o', 'compact.o', 'small.o', 'stripped.o'):
            path = work/name
            path.write_bytes(read('/'+name))
            result = subprocess.run([llvm/'llvm-readelf', '-hWsr', path], capture_output=True, check=True)
            assert not result.stderr, result.stderr[:500]
            if name in ('clean.o', 'compact.o'):
                assert b'entry' in result.stdout and b'absolute' in result.stdout
        print('PASS llvm-readelf headers, symbols and relocations')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir', type=Path, default=suite['ROOT']/'build/fasm2')
    parser.add_argument('--require-llvm', action='store_true')
    args = parser.parse_args()
    tools = group['suite']['llvm_tools']()
    if tools and not (tools/'llvm-readelf').is_file():
        tools = None
    if args.require_llvm and not tools:
        parser.error('Set LLVM_BIN to a directory containing llvm-readelf')
    with tempfile.TemporaryDirectory(prefix='k64-obj-xindex.', dir='/tmp') as tmp:
        check(Path(tmp), args.bin_dir.resolve(), tools)
