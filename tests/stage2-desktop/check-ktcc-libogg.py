#!/usr/bin/env python3
"""Build libogg twice in the guest and exchange synthetic streams with a reference encoder."""
import argparse
from pathlib import Path
import runpy
import struct
import sys
import tempfile

HERE = Path(__file__).resolve().parent
suite = runpy.run_path(str(HERE/'check-ktcc-upstream.py'))
ROOT, SDK = suite['ROOT'], suite['SDK']
sys.path.insert(0, str(ROOT/'tools'))
try:
    OGG = runpy.run_path(str(ROOT/'tools/gen-ktcc-libogg.py'))['OGG']
finally:
    sys.path.pop(0)
PROJECT, PUBLIC = SDK+'LIBOGG/', SDK+'INCLUDE/OGG/'
LIB, MAKER = SDK+'LIB/LIBOGG.A', SDK+'TINY_LIBMAKER.C'


def page(no, flags, position, lacing, data):
    # Ogg CRC starts at zero, runs MSb first, and covers the checksum
    # field itself with its four bytes set to zero.
    assert sum(lacing)==len(data)
    encoded = bytearray(struct.pack('<4sBBqIIIB', b'OggS', 0, flags, position, 0x24681357,
                                    no, 0, len(lacing)) + bytes(lacing) + data)
    crc = 0
    for byte in encoded:
        crc ^= byte<<24
        for _ in range(8):
            crc = ((crc<<1) ^ (0x04c11db7 if crc&0x80000000 else 0)) & 0xffffffff
    struct.pack_into('<I', encoded, 22, crc)
    return encoded


def fixtures():
    pos = 0x12345600000000
    a, empty, b, big, end = (bytes((i*33+j*73+(j>>6))&255 for j in range(n))
                             for i,n in enumerate((17,0,255,70000,37)))
    # A packet which ends on a 255-byte boundary has a zero terminator.
    # A page with no completed packet has granule position -1.
    pages = [page(0,2,0,[17],a), page(1,0,pos+255,[0,255,0],empty+b),
             page(2,0,-1,[255]*255,big[:65025]),
             page(3,1,pos+70255,[255]*19+[130],big[65025:]),
             page(4,4,pos+70292,[37],end)]
    good = b''.join(pages)
    pages[2][32768] ^= 0x40
    return good, b''.join(pages)


def check(work, bin_dir):
    manifest = suite['fixture_manifest'](suite['builder'],ROOT/'user/desktop-manifest.json')
    files = {k.upper():v for k,v in manifest.items()}
    extra = {p:f for p,f in files.items() if p.startswith((PROJECT,SDK+'TINYCC/')) or
             p in (LIB,MAKER,SDK+'LIB/LIBC.A',SDK+'BUILD/TINYCC.RSP')}
    # The public header tree is supplied under TCC/INCLUDE by run_batch.
    for name in OGG.public:
        assert Path(files[PUBLIC+name.upper()]).read_bytes()==(OGG.headers/name).read_bytes()
    units = OGG.units()
    for name in [n+'.c' for n in units]+['crctable.h']:
        path = files[PROJECT+'SRC/'+name.upper()]
        assert Path(path).read_bytes()==(OGG.source/name).read_bytes()
        # Reproduce the host builder's literal ELF STT_FILE paths for
        # byte equality. Both BUILD.RSP runs use the real SDK paths.
        extra['/libogg/'+name] = path
    assert Path(files[PROJECT+'COPYING']).read_bytes()==(OGG.port/'COPYING').read_bytes()
    good, damaged = fixtures()
    for name,data in [('input.ogg',good), ('bad.ogg',damaged), ('cut.ogg',good[:-1])]:
        (work/name).write_bytes(data)
        extra['/'+name] = work/name

    commands = []
    def add(cmd, marker=b'', code=0):
        commands.append((cmd,code,marker))

    add('@'+SDK.lower()+'build/tinycc.rsp -o /cc', b'TCC: /cc')
    root = PROJECT.lower()
    for tag, prefix in [('k',''), ('t','!/cc ')]:
        add(prefix+MAKER.lower()+' -o /maker')
        for name in units:
            directory = 'libogg/' if tag=='k' else root+'src/'
            add(f'{prefix}-Werror -c {directory}{name}.c -o /{name}.o')
        add(f'!/maker rcs /{tag}.a '+' '.join('/'+name+'.o' for name in units))
        add(f'{prefix}@{root}build.rsp -MD -o /{tag}.o')
        for name,marker in [('bitwise',b'Testing unaligned writecopies (MSb): ok.'),
                            ('framing',b'Testing recapture... ok.')]:
            add(f'{prefix}-Werror -D_V_SELFTEST -run {root}src/{name}.c',marker)
    # Both compilers must resolve -logg, raw combined objects, and
    # archives produced by the other compiler. Read the previous writer's
    # stream in addition to the independently created input.
    previous = 'input'
    variants = [('sdk','','-logg'), ('other','!/cc ','-logg'),
                ('kt','','/t.a'), ('tk','!/cc ','/k.a'), ('ko','','/k.o'), ('to','!/cc ','/t.o')]
    for tag,prefix,lib in variants:
        add(f'{prefix}-Werror {root}selftest.c {lib} -o /tool')
        add(f'!/tool write /{tag}.ogg', b'Ogg wrote 5 pages')
        add(f'!/tool read /{previous}.ogg', b'Ogg read 5 packets, 64-bit positions')
        add('!/tool recover /bad.ogg', b'Ogg CRC gap, recovered EOS')
        previous = tag
    add('!/tool read /cut.ogg', b'Ogg check failed', 1)
    add('!/tool read /bad.ogg', b'Ogg check failed', 1)
    add('!/tool write /input.ogg', b'', 2)
    results = suite['run_batch'](work,bin_dir,extra,[cmd for cmd,_,_ in commands],memory=256)
    for (cmd,expected,marker), (status,log) in zip(commands,results,strict=True):
        assert status==expected and marker in log, (cmd,status,log[-450:])
    fs = suite['fat']['Fat32']((work/'disk.img').read_bytes(),long_names=True)
    for tag in ('k','t'):
        OGG.check_exports(fs.read('/'+tag+'.a'))
        assert fs.read('/'+tag+'.o').startswith(b'\x7fELF\x02\x01')
        deps = set(fs.read('/'+tag+'.d').upper().split())
        for path in ([PROJECT+'SRC/'+name.upper()+'.C' for name in units]+
                     [PROJECT+'SRC/CRCTABLE.H']+[PUBLIC+name.upper() for name in OGG.public]):
            assert path.encode() in deps, (tag,path,deps)
    assert fs.read('/k.a') == fs.read(LIB)
    print('PASS KTCC and TinyCC libogg archives,',OGG.exports,'exports,',len(fs.read(LIB)),
          'identical SDK bytes and original bitwise/framing self-tests')
    assert fs.read('/input.ogg')==good and fs.read('/bad.ogg')==damaged
    for tag,_,_ in variants:
        assert fs.read('/'+tag+'.ogg')==good, tag
    print('PASS six guest links, packet and iovec input, 70000-byte continuation, 64-bit granule, CRC and recovery')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir',type=Path,default=ROOT/'build/fasm2')
    args = parser.parse_args()
    with tempfile.TemporaryDirectory(prefix='k64-ogg.',dir='/tmp') as tmp:
        check(Path(tmp),args.bin_dir.resolve())
