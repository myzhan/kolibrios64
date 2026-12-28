#!/usr/bin/env python3
"""Round-trip Intel HEX firmware records and validate sparse addresses under QEMU."""
import argparse
from pathlib import Path
import runpy
import subprocess
import tempfile

HERE = Path(__file__).resolve().parent
pad = runpy.run_path(str(HERE/'check-objcopy-padding.py'))
suite, COPY, STRIP = (pad[k] for k in ('suite', 'COPY', 'STRIP'))
HEX = COPY+'-O ihex '
RAW = HEX+'-I binary '
DECODE = COPY+'-I ihex -O binary '


def record(kind, offset=0, data=b''):
    body = bytes([len(data), offset>>8, offset&255, kind])+data
    return b':'+(body+bytes([-sum(body)&255])).hex().upper().encode()+b'\r\n'


def number(kind, value):
    return record(kind, 0, value.to_bytes(2 if kind in (2,4) else 4, 'big'))


def check(work, kernel, private, require):
    llvm = runpy.run_path(str(HERE/'check-objcopy-bsd.py'))['llvm_tools']()
    if require and not llvm:
        raise RuntimeError('LLVM tools not found')
    manifest = suite['fixture_manifest'](suite['builder'], suite['ROOT']/'user/desktop-manifest.json')
    extra = {p: private/Path(p).name.lower() if private else manifest[p]
             for p in ('/PROGRAMS/OBJCOPY.BIN', '/PROGRAMS/STRIP.BIN')}
    eof = record(1)
    blob = bytes(range(36))
    start = number(3, 0x10002345)
    data = record(0, 8, b'abc')
    unordered = data+record(0, 2, b'xyz')+start+eof
    inputs = {'blob':blob, 'guard':b'untouched', 'rom':pad['linked'](0xfffa, 0x100008),
              'pe.exe':pad['pe'](False, 0x400000), 'empty':b'',
              'mixed':unordered.lower().replace(b'\r\n', b'\n'),
              'last':number(4, 0xffff)+record(0, 0xffff, b'b')+eof,
              'long':record(0, 0x800, bytes(range(255)))+eof}
    cases = [
        (RAW+'--set-start 0x12345 --change-section-lma .data=0xfff8 /blob /low.hex', 0),
        # LLVM 18 rejects a BFD type-03 record with a nonzero CS as a
        # flat value above 20 bits. Check the original CS:IP form below
        # and exchange the same data with the entry suppressed as well.
        (RAW+'--change-section-lma .data=0xfff8 /blob /seg.hex', 0),
        (DECODE+'/low.hex /rest', 0),
        (HEX+'/rom /rom.hex', 0),
        (HEX+'--change-section-address .run=0xfffffff0 /rom /sparse', 0),
        (DECODE+'/sparse /guard', 1),
        (HEX+'--change-section-lma .boot=0x80000 --change-section-lma .run=0x100000 '
         '--set-start=0 /rom /both', 0),
        (HEX+'--gap-fill 0xff --pad-to=0x401017 /pe.exe /pe.hex', 0),
        (DECODE+'/pe.hex /image', 0),
        (RAW+'--reverse-bytes=4 -i2 -b0 /blob /part.hex', 0),
        (DECODE+'/part.hex /even', 0),
        (DECODE+'--gap-fill=0x55 --pad-to 12 /mixed /ordered', 0),
        (DECODE+'/last /top', 0),
        (DECODE+'/long /full', 0),
        (RAW+'/empty /none', 0),
        (RAW+'--set-start=0x100000000 /blob /guard', 1),
        (RAW+'--change-section-lma .data=0xfffffffe /blob /guard', 1),
        (HEX+'--change-section-lma .run=0xfffb /rom /guard', 1),
        (STRIP+'-O ihex -o /guard /rom', 1),
    ]
    bad = [data, data[:-4]+b'00\n'+eof, data[:-4]+b'G0\n'+eof, data+eof+data,
           data+data+eof, data+record(0,10,b'b')+eof, data+record(1,1),
           data+record(2,0,b'x')+eof, record(0,65535,b'ab')+eof, data+start+start+eof,
           data+record(6)+eof, data+number(4,65535)+number(2,65535)+data+eof,
           b':FF01', data+eof+eof]
    for i, badfile in enumerate(bad):
        inputs[f'bad{i}'] = badfile
        cases.append((DECODE+f'/bad{i} /guard',1))
    if llvm:
        tool = llvm/'llvm-objcopy'
        (work/'bytes').write_bytes(blob)
        subprocess.run([tool, '-I','binary', '-O','ihex', work/'bytes', work/'llvm.hex'], check=True)
        extra['/llvm.hex']=work/'llvm.hex'
        cases.append((DECODE+'/llvm.hex /foreign', 0))
    for name, content in inputs.items():
        path = work/name
        path.write_bytes(content)
        extra['/'+name] = path
    results = suite['run_batch'](work, kernel, extra, [c for c,_ in cases], memory=128, disk_mib=64)
    for (cmd, expected), (status, log) in zip(cases, results, strict=True):
        assert status==expected, (cmd, expected, status, log[:350])
    read = suite['fat']['Fat32']((work/'disk.img').read_bytes(), long_names=True).read
    boot = record(0, 0xfffb, b'ROM')
    entry = number(5,0x400001)
    for name, expected in {
        'low.hex':record(0,0xfff8,blob[:8])+number(2,4096)+record(0,0,blob[8:24])+
                  record(0,16,blob[24:])+start+eof,
        'rom.hex':boot+number(4,16)+record(0,8,b'RAM!')+entry+eof,
        'sparse':boot+number(4,65535)+record(0,0xfff0,b'RAM!')+entry+eof,
        'both':number(2,0x8000)+record(0,0,b'ROM')+number(2,0)+number(4,16)+record(0,0,b'RAM!')+eof,
        'rest':blob, 'ordered':b'xyzUUUabcU', 'top':b'b', 'full':bytes(range(255)), 'none':eof,
        'even':b''.join(blob[i:i+4][::-2] for i in range(0,len(blob),4)),
        'image':b'beg'+b'\xff'*13+b'end'+b'\xff'*4,
        'guard':inputs['guard'],
    }.items():
        actual = read('/'+name)
        assert actual==expected, (name, len(actual), actual[:128], expected)
    if llvm:
        assert read('/foreign')==blob
        for name, expected in [('seg.hex',blob), ('pe.hex',read('/image'))]:
            (work/name).write_bytes(read('/'+name))
            subprocess.run([tool, '-I','ihex','-O','binary',work/name,work/'fromhex'],check=True)
            assert (work/'fromhex').read_bytes()==expected
        print('PASS bidirectional LLVM Intel HEX exchange')
    print(f'PASS {len(cases)} guest commands, sparse HEX, checksums, windows, entry points and invalid input')


if __name__ == '__main__':
    parser = argparse.ArgumentParser()
    parser.add_argument('--bin-dir', type=Path, default=suite['ROOT']/'build/fasm2')
    parser.add_argument('--tools', type=Path, help='directory containing private objcopy.bin and strip.bin')
    parser.add_argument('--require-llvm', action='store_true')
    args = parser.parse_args()
    with tempfile.TemporaryDirectory(prefix='k64-objcopy-hex.', dir='/tmp') as tmp:
        check(Path(tmp), args.bin_dir.resolve(), args.tools.resolve() if args.tools else None, args.require_llvm)
