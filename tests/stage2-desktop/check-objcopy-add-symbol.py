#!/usr/bin/env python3
"""Add ELF64 definitions in the guest, validate the resulting indices and link with KTCC."""
import argparse
from pathlib import Path
import runpy
import struct
import subprocess
import tempfile

HERE = Path(__file__).resolve().parent
tables = runpy.run_path(str(HERE/'check-objcopy-symbols.py'))
wide = runpy.run_path(str(HERE/'check-ktcc-sections.py'))
suite = wide['suite']
ar = runpy.run_path(str(HERE/'check-ar.py'))
COPY = '!/PROGRAMS/OBJCOPY.BIN '
STRIP = '!/PROGRAMS/STRIP.BIN '


def bare(section):
    """Build a stripped data object with no string table for symbols or SHNDX records."""
    count = section+1
    sh = tables['SECTION']
    data = bytearray(64)
    data.extend(struct.pack('<QQ', 11, 42))
    strings = b'\0.shstrtab\0.data\0.comment\0'
    data.extend(strings)
    data.extend(bytes(-len(data) % 8))
    wide = count >= 0xff00
    struct.pack_into('<16sHHIQQQIHHHHHH', data, 0, b'\x7fELF\x02\x01\x01',
                     1, 62, 1, 0, 0, len(data), 0, 64, 0, 0, 64, 0 if wide else count, 1)
    data += sh.pack(0, 0, 0, 0, 0, count if wide else 0, 0, 0, 0, 0)
    data += sh.pack(1, 3, 0, 0, 80, len(strings), 0, 0, 1, 0)
    # KTCC explicitly discards non-allocated .comment records. Anonymous
    # non-allocated PROGBITS would make the link invalid on its own.
    data += sh.pack(17, 1, 0, 0, 0, 0, 0, 0, 1, 0)*(section-2)
    data += sh.pack(11, 1, 3, 0, 64, 16, 0, 0, 8, 0)
    return bytes(data)


def check(work, bin_dir, require, tools):
    llvm = runpy.run_path(str(HERE/'check-objcopy-bsd.py'))['llvm_tools']()
    if llvm and not (llvm/'llvm-readobj').is_file():
        llvm = None
    if require and not llvm:
        raise RuntimeError('LLVM tools not found')
    files = suite['fixture_manifest'](suite['builder'], suite['ROOT']/'user/desktop-manifest.json')
    extra = {p: tools/Path(p).name.lower() if tools else files[p]
             for p in ('/PROGRAMS/OBJCOPY.BIN', '/PROGRAMS/STRIP.BIN')}
    archive = ar['MAGIC']+ar['member']('/', bytes(4))+ar['member']('base.o/', bare(2))
    client = b'extern long long answer; int main(void){return answer;}'
    for name, content in {
        'base.o': bare(2), 'high.o': bare(65536), 'none.a': archive,
        'ref.o': tables['fixture'](), 'ref.obj': tables['coff_fixture'](),
        'client.c': client, 'answer': struct.pack('<Q', 42), 'keep': b'untouched',
    }.items():
        path = work/name
        path.write_bytes(content)
        extra['/'+name] = path
    cases = [
        (COPY+'--add-symbol marker=.data:010,local,object,before=slot '
              '--add-symbol=entry=.data:0x10,weak,function,before=visible '
              '--add-symbol max=0xffffffffffffffff --add-symbol neg=-2,object '
              '--prefix-symbols p_ --redefine-sym visible=renamed /ref.o /ordered.o', 0),
        (COPY+'--rename-section .data=.numbers --prefix-alloc-sections .p '
              '--add-symbol answer=.p.numbers:8,global,object /base.o /new.o', 0),
        ('/client.c /new.o -o /new.bin', 0), ('!/new.bin', 42),
        (COPY+'--add-symbol answer=.data:8,global,object /high.o /hi.o', 0),
        ('/client.c /hi.o -o /hi.bin', 0), ('!/hi.bin', 42),
        (COPY+'-S --add-symbol answer=.data:8,export,object /none.a /out.a', 0),
        ('/client.c /out.a -o /lib.bin', 0), ('!/lib.bin', 42),
        (COPY+'-I binary -O elf64-x86-64 --add-symbol answer=.data:0 /answer /raw.o', 0),
        ('/client.c /raw.o -o /raw.bin', 0), ('!/raw.bin', 42),
        (COPY+'-S --add-section .asset=/answer --set-section-flags .asset=alloc,data '
              '--add-symbol answer=.asset:0 /ref.o /asset.o', 0),
        ('/client.c /asset.o -o /asset.bin', 0), ('!/asset.bin', 42),
        (STRIP+'-s -o /stripped.o /ref.o', 0),
        (COPY+'--add-symbol restored=.data:8 /stripped.o /restored.o', 0),
        (STRIP+'--add-symbol entry=4 -o /keep /ref.o', 1),
        (COPY+'--add-symbol entry=0x100000000 /ref.obj /keep', 1),
        (COPY+'--add-symbol entry=4 -O binary /ref.o /keep', 1),
    ]
    bad = ['=3', 'missing=', 'x=0x', 'x=0xz', 'x=09', 'x=18446744073709551616',
           'x=-9223372036854775809', 'x=.data:49', 'x=:0', 'x=.other:0',
           'x=.data:0 -R .data', 'x=1,local,weak', 'x=0,function,object',
           'x=1,unknown', 'x=0,before=', 'x=0,before=missing', 'x=1 --add-symbol x=2',
           'visible=1', 'p_alpha=2 --prefix-symbols p_', 'x=1 --redefine-sym alpha=x']
    cases.extend((COPY+'--add-symbol '+spec+' /ref.o /keep', 1) for spec in bad)
    results = suite['run_batch'](work, bin_dir, extra, [cmd for cmd, _ in cases], memory=192, disk_mib=64)
    for (cmd, expected), (status, log) in zip(cases, results, strict=True):
        assert status == expected, (cmd, expected, status, log[:500])
    read = suite['fat']['Fat32']((work/'disk.img').read_bytes(), long_names=True).read
    assert read('/keep') == b'untouched' and read('/ref.o') == tables['fixture']()
    restored, fixups = tables['inspect'](read('/restored.o'))
    assert not fixups and restored[1:] == [('restored', 1, 0, 0, 1, 8, 0)]
    entries, refs = tables['inspect'](read('/ordered.o'))
    keys = [s[0] for s in entries]
    assert keys.index('marker')+1 == keys.index('p_slot')
    assert keys.index('entry')+1 == keys.index('p_renamed')
    assert ('marker', 0, 1, 0, 1, 8, 0) in entries
    assert ('entry', 2, 2, 0, 1, 16, 0) in entries
    assert ('neg', 0, 1, 0, 0xfff1, 2**64-2, 0) in entries
    assert ('max', 1, 0, 0, 0xfff1, 2**64-1, 0) in entries
    original = tables['inspect'](tables['fixture']())[1]
    assert refs == [(p, t, 'p_'+('renamed' if n=='visible' else n), d) for p,t,n,d in original]
    print('PASS insertion before existing symbols, local partition, absolute values and relocation remap')
    high = read('/hi.o')
    start, = struct.unpack_from('<Q', high, 40)
    section = tables['SECTION']
    count = section.unpack_from(high, start)[5]
    assert count == 65540 and start+count*64 == len(high)
    table, strings, indices = section.iter_unpack(high[start+65537*64:])
    assert table[1] == 2 and table[5:8] == (48, 65538, 1) and strings[1] == 3
    assert indices[1] == 18 and indices[5:7] == (8, 65537)
    assert struct.unpack_from('<II', high, indices[4]) == (0, 65536)
    assert tables['SYMBOL'].unpack_from(high, table[4]+24) == (1, 17, 0, 0xffff, 8, 0)
    assert high[strings[4]:strings[4]+strings[5]] == b'\0answer\0'
    members, index = ar['inspect'](read('/out.a'))
    assert len(members)==1 and index == [('answer', 'base.o')]
    if llvm:
        for name in ('ordered.o', 'hi.o', 'out.a'):
            path = work/name
            path.write_bytes(read('/'+name))
            listing = subprocess.run([llvm/'llvm-readobj', '--symbols', '--relocations', path],
                                     check=True, capture_output=True)
            assert not listing.stderr, listing.stderr[:300]
            assert (b'p_renamed' if name=='ordered.o' else b'answer') in listing.stdout
        print('PASS LLVM section and symbol references')
    print('PASS five KTCC links and executions, including new SHNDX metadata and an indexed archive')
    print(f'PASS {len(bad)+3} invalid operations rejected without replacing output')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir', type=Path, default=suite['ROOT']/'build/fasm2')
    parser.add_argument('--tools', type=Path, help='directory containing private objcopy.bin and strip.bin')
    parser.add_argument('--require-llvm', action='store_true')
    args = parser.parse_args()
    with tempfile.TemporaryDirectory(prefix='k64-objcopy-add.', dir='/tmp') as tmp:
        check(Path(tmp), args.bin_dir.resolve(), args.require_llvm, args.tools.resolve() if args.tools else None)
