#!/usr/bin/env python3
"""Check original zSea rotation loops, all four directions and RAW1 frame offsets."""
import argparse
from pathlib import Path
import runpy
import struct
import tempfile

from fixture_manifest import fixture_manifest

HERE = Path(__file__).resolve().parent
gif = runpy.run_path(str(HERE / 'check-gif2raw.py'))
plugin = gif['plugin']
raw1 = gif['raw1']
ROOT, HW = plugin['ROOT'], plugin['HW']


def image(width, height, bits, order):
    pixel = (bits+7)//8
    colors = bytes((n*8+i for n in order for i in range(pixel)))
    header = struct.pack('<4sIIIHH6I', b'RAW ', width, height, bits, 5 if bits==15 else 8,
                         3, 0, 0, 44, len(colors), 0, 0)
    return header+colors


def indexed(bits, rows, padding='0'):
    width = len(rows[0])
    palette = b''.join(bytes([v, v, v, 0]) for v in range(1 << bits))
    values = [''.join(format(i, f'0{bits}b') for i in row) for row in rows]
    pitch = (width*bits+7)//8
    pixels = b''.join(int(line.ljust(8*pitch, padding), 2).to_bytes(pitch, 'big') for line in values)
    return plugin['raw'](width, len(rows), bits, 1, pixels, palette)


def pair(width, height, first, second):
    frame1, x1, y1 = first
    frame2, x2, y2 = second
    pad = bytes(-len(frame1) % 4)
    return (struct.pack('<4sIII', b'RAW1', 2, width, height)
            + struct.pack('<IIIHBB', 48, x1, y1, 11, 9, 1)
            + struct.pack('<IIIHBB', 48 + len(frame1) + len(pad), x2, y2, 29, 3, 0)
            + frame1 + pad + frame2)


def cases():
    for i, bits in enumerate((15, 24, 32, 64, 16, 48)):
        order = ((3, 0, 4, 1, 5, 2), (2, 5, 1, 4, 0, 3),
                 (2, 1, 0, 5, 4, 3), (3, 4, 5, 0, 1, 2))[i%4]
        w, h = (2, 3) if i%4 < 2 else (3, 2)
        yield 1+i%4, image(3, 2, bits, range(6)), image(w, h, bits, order)
    p, q = gif['GLOBAL'], gif['LOCAL']
    yield (1, raw1(6, 4, [(2, 1, (1, 2), 23, 9, 1, p, [0, 1]),
                          (1, 2, (4, 1), 10, 0, 0, q, [1, 0])]),
           raw1(4, 6, [(1, 2, (1, 1), 23, 9, 1, p, [0, 1]),
                       (2, 1, (1, 4), 10, 0, 0, q, [0, 1])]))


    # Odd widths with nonzero padding ensure only actual indices are used.
    binary = [[0, 0, 1, 1, 0, 1, 0], [1, 1, 0, 1, 0, 1, 1]]
    turned = list(zip(*binary[::-1]))
    yield 1, indexed(1, binary, '1'), indexed(1, turned)
    yield 2, indexed(2, turned, '1'), indexed(2, binary)
    colors = [[i % 4 for i in range(9)], [2, 2, 3, 1, 0, 1, 3, 2, 1]]
    yield 3, indexed(2, colors, '1'), indexed(2, [row[::-1] for row in colors])
    four = [[4, 10, 15], [3, 14, 1]]
    yield 4, indexed(4, four, '1'), indexed(4, four[::-1])
    # First payload grows from 2 to 7 bytes, moving the second frame.
    yield (1, pair(9, 4, (indexed(1, binary, '1'), 2, 1), (indexed(4, four), 1, 2)),
           pair(4, 9, (indexed(1, turned), 1, 2), (indexed(4, list(zip(*four[::-1]))), 0, 1)))


def check(work, bin_dir):
    builder = runpy.run_path(str(ROOT / 'tools/build-fat32-image.py'))
    disk, serial = work / 'desktop.img', work / 'serial.log'
    files = fixture_manifest(builder, ROOT / 'user/desktop-manifest.json')
    paths = ('/PROGRAMS/RUN.BIN', '/PROGRAMS/TERM.BIN', '/PROGRAMS/RAWROT.BIN', '/LIB/ROTATE.K64')
    manifest = {path: files[path] for path in paths}
    samples = list(cases())
    commands = []
    for i, (direction, data, _) in enumerate(samples):
        manifest[f'/A{i}'] = src = work / f'a{i}.raw'
        src.write_bytes(data)
        commands.append(f' {direction} /a{i} /r{i}')
    manifest['/BAD'] = bad = work / 'bad.raw'
    bad.write_bytes(samples[-1][1][:-1])
    disk.write_bytes(builder['build_image'](manifest=manifest)[0])
    drive = f'if=none,id=desktop,format=raw,file={disk}'
    with HW['machine'](work, bin_dir, serial=f'file:{serial}', memory=256,
                       devices=('virtio-blk-pci,drive=desktop',), drives=(drive,)):
        ui = plugin['Desktop'](work)
        ui.wait('boot', lambda _: serial.is_file() and b'K64-FOUNDATION-OK' in serial.read_bytes())
        for start in range(0, len(commands), 6):
            ui.click(32, 754)
            ui.click(100, 699)
            last = start+6 >= len(commands)
            line = 'rawrot' + ''.join(commands[start:start+6]) + (' 2 /bad /r0 5 /a1 /r1' if last else '')
            for ch in line:
                ui.key({' ': 'spc', '/': 'slash'}.get(ch, ch))
            ui.key('ret')
            messages = ['Transformed RAW']
            if last:
                messages += ['Invalid or unsupported RAW', 'Invalid direction']
            for text in messages:
                ui.wait(text, plugin['terminal_text'](text))
            exited = plugin['terminal_text'](f'[Program exited] Status {int(last)}')
            ui.wait('exit', exited)
            ui.key('esc')
            ui.wait('terminal closed', lambda rgb: not exited(rgb))
    fs = plugin['Fat32'](disk.read_bytes())
    for i, (_, _, expected) in enumerate(samples):
        actual = fs.read(f'/R{i}')
        assert actual == expected, (i, actual[:64], expected[:64])
    print('PASS ROTATE.K64 and RAWROT, four directions, ten bit depths including packed 1/2/4-bit rows, RAW1 and invalid input')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir', type=Path, required=True)
    args = parser.parse_args()
    with tempfile.TemporaryDirectory(prefix='k64-rawrot-', dir='/tmp') as folder:
        check(Path(folder), args.bin_dir.resolve())
