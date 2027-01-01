#!/usr/bin/env python3
"""Exercise JBIG2 stream decoding with native KTCC and self-hosted TinyCC."""
import argparse
from pathlib import Path
import runpy
import struct
import sys
import tempfile

HERE = Path(__file__).resolve().parent
WIDTH, HEIGHT = 37, 29


def region(seed):
    # Encode MMR horizontal white/black pairs of 1..7 pixels, alternating
    # with vertical V(0) runs that duplicate the reference scanline.
    white = ('', '000111', '0111', '1000', '1011', '1100', '1110', '1111')
    black = ('', '010', '11', '10', '011', '0011', '0010', '00011')
    bits = ''
    pixels = bytearray()
    for y in range(HEIGHT):
        row = 0
        for i, size in enumerate((7, 8, 7, 8, 7)):
            light = 1 + (seed + 3*(y//2) + i*5) % (size-1)
            dark = size-light
            bits += '11' if y%2 else '001'+white[light]+black[dark]
            row = (row<<size) | ((1<<dark)-1)
        pixels += (row<<3).to_bytes(5,'big')
    bits += '000000000001'*2  # EOFB
    bits += '0'*(-len(bits)%8)
    mmr = int(bits,2).to_bytes(len(bits)//8,'big')
    data = struct.pack('>IIIIBB',WIDTH,HEIGHT,0,0,0,1)+mmr
    return data, f'P4\n{WIDTH} {HEIGHT}\n'.encode()+pixels


def segments(count):
    parts = []
    pages = []
    def add(kind,page,data):
        header = struct.pack('>IBBBI',len(parts),kind,0,page,len(data))
        parts.append((header,data))
    add(62,0,struct.pack('>I',0x20000000)+b'Source\0K64 MMR\0\0')
    for page in range(1,count+1):
        add(48,page,struct.pack('>IIIIBH',WIDTH,HEIGHT,0,0,0,0))
        data,pixels = region(page)
        add(39,page,data)
        add(49,page,b'')
        pages.append(pixels)
    add(51,0,b'')
    return parts,b''.join(pages)


def fixture(count=1, random_access=False):
    parts,pbm = segments(count)
    stream = b'\x97JB2\r\n\x1a\n'+struct.pack('>BI',not random_access,count)
    if random_access:
        stream += b''.join(h for h,d in parts)+b''.join(d for h,d in parts)
    else:
        stream += b''.join(h+d for h,d in parts)
    return stream,pbm


def embedded():
    parts,_ = segments(1)
    # A metadata global and a headerless page, without file/EOP markers.
    return b''.join(parts[0]), b''.join(h+d for h,d in parts[1:3])


def check(work,bin_dir):
    suite = runpy.run_path(str(HERE/'check-ktcc-upstream.py'))
    root,sdk = suite['ROOT'],suite['SDK']
    sys.path.insert(0,str(root/'tools'))
    try:
        lib = runpy.run_path(str(root/'tools/gen-ktcc-jbig2dec.py'))['JBIG2']
    finally:
        sys.path.pop(0)
    project = sdk+'LIBJBIG2DEC/'
    archive,maker = sdk+'LIB/LIBJBIG2DEC.A',sdk+'TINY_LIBMAKER.C'
    files = suite['fixture_manifest'](suite['builder'],root/'user/desktop-manifest.json')
    files = {name.upper():path for name,path in files.items()}
    extra = {p:f for p,f in files.items() if p.startswith((project,sdk+'TINYCC/')) or
             p in (archive,maker,sdk+'LIB/LIBC.A',sdk+'BUILD/TINYCC.RSP')}
    for original in lib.source.iterdir():
        directory = sdk+'INCLUDE/' if original.name in lib.public else project
        name = directory+original.name.upper()
        assert Path(files[name]).read_bytes()==original.read_bytes(),name
    lib.check_exports(Path(files[archive]).read_bytes())
    seq,multi = fixture(3)
    random,expected = fixture(3,True)
    assert expected == multi
    _,single = fixture()
    globals_,page = embedded()
    samples = {'seq.jb2':seq, 'random.jb2':random, 'multi.pbm':multi, 'one.pbm':single,
               'global.bin':globals_, 'page.bin':page, 'bad.bin':b'Not a JBIG2 header'}
    for name,data in samples.items():
        (work/name).write_bytes(data)
        extra['/'+name] = work/name

    commands = []
    def add(cmd, marker=b'', status=0):
        commands.append((cmd,marker,status))

    src = project.lower()
    add('@'+sdk.lower()+'build/tinycc.rsp -o /cc',b'TCC: /cc')
    compilers = [('k',''),('t','!/cc ')]
    for tag,prefix in compilers:
        add(prefix+maker.lower()+' -o /maker')
        add(f'{prefix}@{src}build.rsp -MD -o /{tag}.o')
        add(f'!/maker rcs /{tag}.a /{tag}.o')
        # Run upstream's own two decoder self-tests using the SDK archive.
        for unit,marker in [('arith',b''),('huffman',b'8 5 (oob) 8 ')]:
            add(f'{prefix}-Werror -DTEST -include {src}k64/compat.h {src}jbig2_{unit}.c -ljbig2dec -o /{tag}{unit}')
            add(f'!/{tag}{unit}',marker)
    variants = [('ksdk','','-ljbig2dec'), ('tsdk','!/cc ','-ljbig2dec'),
                ('kcross','','/t.a'), ('tcross','!/cc ','/k.a')]
    for tag,prefix,library in variants:
        add(f'{prefix}-Werror {src}selftest.c {library} -o /{tag}')
        for case in ('seq','random'):
            add(f'!/{tag} /{case}.jb2 /multi.pbm /{tag}{case}.pbm',b'JBIG2 verified 3 pages')
        add(f'!/{tag} /page.bin /one.pbm /{tag}page.pbm /global.bin',b'JBIG2 verified 1 pages')
        add(f'!/{tag} /bad.bin /one.pbm /{tag}bad.pbm',b'Not a JBIG2 file header',1)
    add('!/ksdk /seq.jb2 /multi.pbm /one.pbm',b'',2)
    results = suite['run_batch'](work,bin_dir,extra,[cmd for cmd,_,_ in commands],memory=256)
    for (cmd,marker,expected),(status,log) in zip(commands,results,strict=True):
        assert status==expected and marker in log,(cmd,status,log[-500:])
    fs = suite['fat']['Fat32']((work/'disk.img').read_bytes(),long_names=True)
    for tag,_ in compilers:
        lib.check_exports(fs.read('/'+tag+'.a'))
        deps = set(fs.read('/'+tag+'.d').upper().split())
        paths = [project+n.upper()+'.C' for n in lib.units()]
        paths += [sdk+'INCLUDE/'+n.upper() for n in lib.public]
        for name in paths+[project+'K64/COMPAT.H']:
            assert name.encode() in deps,(tag,name,deps)
    print('PASS KTCC and TinyCC JBIG2 archives, 24 public exports, original arithmetic and Huffman tests')
    entries = {e.name.upper() for e in fs.readdir('/')}
    for tag,_,_ in variants:
        for name,data in [('seq',multi),('random',multi),('page',single)]:
            assert fs.read('/'+tag+name+'.pbm') == data, (tag,name)
        assert (tag+'bad.pbm').upper() not in entries
    for name,data in samples.items():
        assert fs.read('/'+name) == data
    print('PASS 28 MMR pages, fragmented sequential/random input, embedded globals, PBM and error callback')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir',type=Path,default=HERE.parents[1]/'build/fasm2')
    args = parser.parse_args()
    with tempfile.TemporaryDirectory(prefix='k64-jbig2.',dir='/tmp') as tmp:
        check(Path(tmp),args.bin_dir.resolve())
