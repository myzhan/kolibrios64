#!/usr/bin/env python3
"""Exercise objcopy byte transforms on binary, ELF, COFF and linked PE input."""
import argparse
from pathlib import Path
import runpy
import struct
import subprocess
import tempfile

HERE = Path(__file__).resolve().parent
coff = runpy.run_path(str(HERE/'check-objcopy-coff.py'))
elf = runpy.run_path(str(HERE/'check-objcopy-symbols.py'))
suite, COPY, STRIP = (coff[k] for k in ('suite', 'COPY', 'STRIP'))
RAW = COPY+'-I binary -O binary '


def reverse(data, group):
    return b''.join(data[i:i+group][::-1] for i in range(0, len(data), group))


def extract(data, stride, start, width):
    return b''.join(data[i:i+width] for i in range(start, len(data), stride))


def check(work, kernel, private, require):
    llvm = runpy.run_path(str(HERE/'check-objcopy-bsd.py'))['llvm_tools']()
    if require and not llvm:
        raise RuntimeError('LLVM tools not found')
    manifest = suite['fixture_manifest'](suite['builder'], suite['ROOT']/'user/desktop-manifest.json')
    extra = {p: private/Path(p).name.lower() if private else manifest[p]
             for p in ('/PROGRAMS/OBJCOPY.BIN', '/PROGRAMS/STRIP.BIN')}
    data = bytes(range(24))
    swapped = reverse(data, 6)
    selected = extract(swapped, 5, 2, 3)
    # A partial last lane must stop at EOF. Reversal and stride cross
    # one another so reversing each lane independently would be wrong.
    client = b'''extern unsigned char _binary__blob_start[], _binary__blob_end[];
int main(void) {
    unsigned char expect[] = {''' + b','.join(str(v).encode() for v in selected) + b'''};
    if (_binary__blob_end-_binary__blob_start != sizeof expect) return 1;
    for (int i=0;i<sizeof expect;i++)
        if (_binary__blob_start[i]!=expect[i]) return 2;
    return 42;
}
'''
    obj = bytearray(elf['coff_fixture']())
    obj[60:68] = data[:8]
    pe = coff['pe'](2, True)
    overlap = bytearray(pe)
    struct.pack_into('<I', overlap, 64+4+20+240+12, 0x1003)
    for name, raw in {'blob':data, 'rel.o':elf['fixture'](), 'rel.obj':obj, 'test.exe':pe,
                      'ovl.exe':overlap, 'client.c':client, 'guard':b'unchanged'}.items():
        path = work/name
        path.write_bytes(raw)
        extra['/'+name] = path
    cases = [
        (RAW+'--reverse-bytes=6 /blob /swap', 0),
        (RAW+'--interleave --byte 3 /blob /four', 0),
        (RAW+'-i 7 -b0 --interleave-width=2 /blob /seven', 0),
        (RAW+'-i5 -b 2 --interleave-width 3 --reverse-bytes 6 /blob /both', 0),
        (RAW+'-b24 -i25 /blob /empty', 0),
        (COPY+'-I binary -O elf64-x86-64 --reverse-bytes=6 --interleave=5 --byte=2 '
         '--interleave-width=3 /blob /lane.o', 0),
        ('/client.c /lane.o -o /go.bin', 0), ('!/go.bin', 42),
        (COPY+'-j .data -O binary --reverse-bytes=2 /lane.o /rev', 0),
        (COPY+'--dump-section .data=/orig --reverse-bytes=2 /lane.o /sw.o', 0),
        (COPY+'-S -b1 -i2 /sw.o /small.o', 0),
        (COPY+'-O binary /small.o /half', 0),
        (COPY+'-j .data -O binary -i2 -b0 /rel.obj /even', 0),
        (COPY+'-S --reverse-bytes=4 -b0 -i2 /rel.obj /flat.obj', 0),
        (COPY+'-O binary /flat.obj /back', 0),
        (COPY+'-O binary -i2 -b1 /test.exe /sparse', 0),
        (COPY+'-O binary -i4 -b0 --interleave-width=2 /ovl.exe /guard', 1),
        (COPY+'--reverse-bytes=4 /rel.o /guard', 1),
        (COPY+'--reverse-bytes=4 /rel.obj /guard', 1),
        (COPY+'-i2 -b0 /lane.o /guard', 1),
        (COPY+'--reverse-bytes=6 --dump-section .data=/guard /lane.o /fail.o', 1),
        (STRIP+'-i2 -b1 -o /guard /lane.o', 1),
    ]
    for args in ('-b 0', '-i 2', '-i0 -b0', '--byte=-1 -i4', '--byte=4 --interleave',
                 '--interleave-width=1', '-i4 -b3 --interleave-width=2', '-i4 -b1 --interleave-width=0',
                 '-i2x -b0', '-i4294967300 -b1', '--reverse-bytes=0', '--reverse-bytes=3',
                 '--reverse-bytes=10', '--reverse-bytes=4294967300'):
        cases.append((RAW+args+' /blob /guard', 1))
    results = suite['run_batch'](work, kernel, extra, [c for c,_ in cases], memory=128, disk_mib=64)
    for (cmd, expected), (status, log) in zip(cases, results, strict=True):
        assert status==expected, (cmd, expected, status, log[:350])
    read = suite['fat']['Fat32']((work/'disk.img').read_bytes(), long_names=True).read
    for name, expected in {'swap':swapped, 'four':data[3::4], 'seven':extract(data, 7, 0, 2),
                           'both':selected, 'empty':b'', 'rev':reverse(selected, 2),
                           'orig':selected, 'half':selected[::2], 'even':data[:8:2],
                           'back':reverse(data[:8], 4)[::2], 'sparse':b'e'+bytes(7)+b'n',
                           'guard':b'unchanged', 'blob':data}.items():
        assert read('/'+name)==expected, (name, read('/'+name), expected)
    symbols, refs = elf['inspect'](read('/lane.o'))
    assert not refs and [(s[0],s[4],s[5]) for s in symbols[1:]]==[
        ('_binary__blob_start',1,0), ('_binary__blob_end',1,len(selected)),
        ('_binary__blob_size',0xfff1,len(selected))]
    if llvm:
        for name in ('lane.o', 'small.o', 'flat.obj'):
            path = work/name
            path.write_bytes(read('/'+name))
            subprocess.run([llvm/'llvm-readobj', '--sections', '--symbols', path],
                           check=True, stdout=subprocess.DEVNULL)
        print('PASS LLVM parsed transformed ELF64 and AMD64 COFF objects')
    print(f'PASS {len(cases)} guest commands, byte reversal, interleave, PE layout, KTCC link and guards')


if __name__ == '__main__':
    parser = argparse.ArgumentParser()
    parser.add_argument('--bin-dir', type=Path, default=suite['ROOT']/'build/fasm2')
    parser.add_argument('--tools', type=Path, help='directory containing private objcopy.bin and strip.bin')
    parser.add_argument('--require-llvm', action='store_true')
    args = parser.parse_args()
    with tempfile.TemporaryDirectory(prefix='k64-objcopy-bytes.', dir='/tmp') as tmp:
        check(Path(tmp), args.bin_dir.resolve(), args.tools.resolve() if args.tools else None, args.require_llvm)
