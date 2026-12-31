#!/usr/bin/env python3
"""Build the original KPack encoder, cross-test /SYS/KPACK and decode its streams independently."""
import argparse
import lzma
from pathlib import Path
import runpy
import struct
import tempfile

HERE = Path(__file__).resolve().parent
suite = runpy.run_path(str(HERE/'check-ktcc-upstream.py'))
stock = runpy.run_path(str(HERE/'check-kpack.py'))
ROOT, SDK = suite['ROOT'], suite['SDK']
SOURCE = SDK+'KPACK/'
RSP = SDK+'BUILD/KPACK.RSP'
LIB = SDK+'LIB/LIBBOX_LIB.A'
ORIGINALS = ('LZMAEncoder.c', 'MatchFinder.c', 'RangeCoder.c', 'LZMAEncoder.h', 'MatchFinder.h',
             'RangeCoder.h', 'RangeCoderBit.h', 'RangeCoderBitTree.h', 'common.h', 'lzma.h')


def branches(method):
    # Every relative displacement varies, yet the target offset is the same.
    opcode = b'\xe8' if method==65 else b'\x0f\x85'
    step = len(opcode)+4
    return b''.join(opcode+struct.pack('<i', 24-pos-step) for pos in range(0, step*4096, step))


def independent(blob, source, method):
    assert len(blob) < len(source)
    assert struct.unpack_from('<4sII', blob) == (b'KPCK', len(source), method)
    payload = blob[11:12]+blob[12:16][::-1]+blob[16:]
    if method!=1:
        count, tag = struct.unpack_from('<IB', payload, len(payload)-5)
        assert count==4096
        payload = payload[:-5]
    decoder = lzma.LZMADecompressor(format=lzma.FORMAT_RAW, filters=stock['filters'])
    raw = decoder.decompress(payload, max_length=len(source))
    if method==1:
        assert raw==source
    else:
        opcode = b'\xe8' if method==65 else b'\x0f\x85'
        # Compare all operands before reversal, independently of the guest filter.
        assert raw==(opcode+bytes([tag, 0, 0, 24]))*count
        assert source==branches(method)


def gui_cross_check(work, bin_dir, disk):
    def label(frame, text, y=128):
        for row in range(9):
            start = 3*((124+y+row)*1024+262)
            for col, ch in enumerate(text.encode()):
                mask = stock['font'][ch*9+row]
                for bit in range(5):
                    pos = start+3*(col*6+bit)
                    if frame[pos:pos+3] != (bytes(3) if mask&(1<<bit) else b'\xff'*3):
                        return False
        return True

    art = work/'desktop'
    with suite['setup']['machine'](art, bin_dir, disk, memory=256):
        ui, run, line, _ = suite['ktcc']['compiler_session'](art, disk)
        run('/sys/kpack')
        ui.wait('KPack', lambda f: label(f, 'KPack - Kolibri Packer', 89))

        def field(index, name):
            ui.click(361, 137+25*index)
            ui.key('delete')
            for c in name:
                ui.key(c)

        field(0, 'b')
        field(1, 'd')
        ui.key('f6')
        ui.wait('desktop unpack', lambda f: label(f, 'Unpacked successful'))
        field(0, 's')
        field(1, 'n')
        ui.key('f5')
        ui.wait('desktop pack', lambda f: label(f, 'OK! Compression ratio:'))
        ui.key('esc')
        ui.wait('desktop close', lambda f: not label(f, 'KPack - Kolibri Packer', 89))
        run('term --exec /p -d /n /u')
        line('Unpacked successful')
        line('[Program exited] Status 0')
        ui.key('esc')
    read = suite['fat']['Fat32'](disk.read_bytes(), long_names=True).read
    assert read('/D')==branches(129)
    assert read('/U')==stock['data']
    assert read('/N')==read('/G')
    independent(read('/N'), stock['data'], 1)
    print('PASS /SYS/KPACK F6 reads guest output, F5 output matches byte-for-byte and guest CLI extracts it')


def check(work, bin_dir):
    files = suite['fixture_manifest'](suite['builder'], ROOT/'user/desktop-manifest.json')
    manifest = {p: f for p, f in files.items() if p.startswith(SOURCE) or p in
                (RSP, LIB, '/SYS/KPACK', '/PROGRAMS/TERM.BIN')}
    for name in ORIGINALS:
        source = Path(manifest[SOURCE+name.upper()]).read_bytes()
        assert source==(ROOT/'user/kpack/upstream'/name).read_bytes()
        ref = ROOT.parent/'kolibrios/programs/other/kpack/kerpack_linux/lzma_c'/name
        if ref.is_file():
            assert source==ref.read_bytes(), name
    font = (HERE/'fixtures/tahoma.kp').read_bytes()
    inputs = {'S': stock['data'], 'F': font, 'BAD': font[:30], 'TINY': b'short',
              'R65': branches(65), 'R129': branches(129),
              'HELLO.C': b'#include <stdio.h>\nint main(void){puts("Packed KTCC");return 42;}\n'}
    for method in (65,129):
        inputs[f'X{method}'] = stock['branch_fixture'](method)[0]
    for name, data in inputs.items():
        path = work/name
        path.write_bytes(data)
        manifest['/'+name] = path
    cases = [
        ('@'+RSP.lower()+' -MD -o /p', 0, b'TCC: /p'),
        ('!/p /s /g', 0, b'OK! Compression ratio:'),
        ('!/p --nologo r65 a', 0, b'OK! Compression ratio:'),
        ('!/p /r129 --nologo /b', 0, b'OK! Compression ratio:'),
        ('!/p -d /a /d65', 0, b'Unpacked successful'),
        ('!/p --unpack /f "/stock font"', 0, b'Unpacked successful'),
        ('!/p -d /x65 /out65', 0, b'Unpacked successful'),
        ('!/p -d /x129 /out129', 0, b'Unpacked successful'),
        ('!/p -d /bad /out129', 1, b'File is damaged.'),
        ('!/p /tiny /out129', 1, b'Packed file would be larger.'),
        ('!/p -d /s /out129', 1, b'File is not packed.'),
        ('!/p /s /f', 1, b'Cannot save output file.'),
        ('!/p --unknown', 2, b'Usage: kpack'),
        ('!/p --help', 0, b'Usage: kpack'),
        ('-o /hello /hello.c', 0, b'TCC: /hello'),
        ('!/p --nologo /hello', 0, b'OK! Compression ratio:'),
        ('!/hello', 42, b'Packed KTCC'),
        ('!/p --nologo -d /hello', 0, b'Unpacked successful'),
        ('!/hello', 42, b'Packed KTCC'),
    ]
    results = suite['run_batch'](work, bin_dir, manifest, [c[0] for c in cases], memory=256)
    for (cmd, expect, message), (status, output) in zip(cases, results, strict=True):
        assert status==expect and message in output, (cmd, status, output[:500])
        if '--nologo' in cmd:
            assert b'Kolibri Packer' not in output, output
    disk = work/'disk.img'
    read = suite['fat']['Fat32'](disk.read_bytes(), long_names=True).read
    deps = read('/P.D').upper().split()
    for path in (LIB, RSP)+tuple(SOURCE+n.upper() for n in ORIGINALS):
        assert path.encode() in deps, (path, deps)
    assert read('/P').startswith(b'K64APP01') and read('/HELLO').startswith(b'K64APP01')
    assert read('/F')==font and read('/STOCK FONT')==stock['unpack'](font)
    assert read('/D65')==inputs['R65']
    for method in (65,129):
        assert read(f'/OUT{method}')==stock['branch_fixture'](method)[1]
    independent(read('/G'), inputs['S'], 1)
    independent(read('/A'), inputs['R65'], 65)
    independent(read('/B'), inputs['R129'], 129)
    print('PASS KTCC KPack, standalone LZMA methods 1/65/129, original font, bad input protection and in-place executable')
    gui_cross_check(work, bin_dir, disk)


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir', type=Path, default=ROOT/'build/fasm2')
    args = parser.parse_args()
    with tempfile.TemporaryDirectory(prefix='k64-ktcc-kpack.', dir='/tmp') as tmp:
        check(Path(tmp), args.bin_dir.resolve())
