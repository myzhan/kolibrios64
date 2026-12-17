#!/usr/bin/env python3
"""Measure one read/write row against a disposable file and verify the actual writes."""
import argparse
from pathlib import Path
import runpy
import tempfile

from fixture_manifest import fixture_manifest

image = runpy.run_path(str(Path(__file__).with_name('check-virtdisk.py')))
runtime = image['desktop']['runtime']
root = image['ROOT']
BENCH = '/BENCH.BIN'
ORIGINAL = b'U' * 512 + b'Z'


def prepare(disk):
    builder = image['builder']
    manifest = fixture_manifest(builder, root / 'user/desktop-manifest.json')
    with tempfile.TemporaryDirectory() as folder:
        sample = Path(folder) / 'bench.bin'
        sample.write_bytes(ORIGINAL)
        manifest[BENCH] = sample
        disk.write_bytes(builder['build_image'](manifest=manifest,
                                               writable_paths=(BENCH,))[0])


def check(art, disk):
    ui = image['ImageDesktop'](art)
    font = (root / 'user/charsets/fonts/cp866-6x9.raw').read_bytes()

    def label(value, x, y):
        expected = tuple(bytes.fromhex('111111' if font[9*ord(ch)+j] & (1 << i) else 'eeeeee')
                         for j in range(9) for ch in value for i in range(6))
        points = [(x+i, y+j) for j in range(9) for i in range(6*len(value))]
        return lambda frame: all(frame[3*(1024*py+px):3*(1024*py+px)+3] == rgb
                                 for (px, py), rgb in zip(points, expected))

    title = 'Open a program'
    glyphs = runtime['glyph_line'](title, bytes.fromhex('ade8f4'), bytes.fromhex('182532'))
    width = len(title) * 24

    def run_dialog(frame):
        for x, y in ((214, 252), (342, 372)):
            offset = (y * 1024 + x) * 3
            if all(frame[offset + row*3072:offset + row*3072+width] ==
                   glyphs[row*width:(row+1)*width] for row in range(16)):
                return x, y
        return None

    def file_contents():
        return image['Fat32'](disk.read_bytes()).read(BENCH)

    ui.key('meta_l-r')
    x, y = ui.wait('Run dialog', run_dialog)
    ui.type_line('fspeed')
    ui.text('File Speed command', x+2, y+73, 'fspeed', 'e9edf2', '263b4c')
    ui.key('ret')
    ui.wait('File Speed window', label('Select a file to benchmark.', 109, 424))
    ui.click(140, 160)

    entries = image['Fat32'](disk.read_bytes()).root()
    index = next(i for i, entry in enumerate(entries) if entry.name == BENCH[1:])
    ui.keys(*(['right'] * (index // 11)), *(['down'] * (index % 11)), 'ret')
    ui.wait('selected file returned by Files', label('Ready', 109, 424))
    ui.click(478, 160)
    ui.wait('read measurement started', label('Measuring read...', 109, 424))
    assert file_contents() == ORIGINAL
    ui.key('esc')
    ui.wait('Escape stops the benchmark', label('Stopped', 109, 424))
    assert file_contents() == ORIGINAL

    ui.click(207, 159)
    ui.click(478, 160)
    ui.wait('write measurement follows read', label('Measuring write...', 109, 424), timeout=50)
    ui.wait('all applicable rows completed', label('Done', 109, 424), timeout=50)
    assert file_contents() == bytes(512) + b'Z'

    def rates(frame):
        fields = [(124, 80), (252, 80)]
        for x, y in fields:
            pixels = range(3*((124+y)*1024+100+x), 3*((124+y)*1024+100+x+100), 3)
            if not any(frame[p+r*3072:p+r*3072+3] == bytes.fromhex('214a22')
                       for p in pixels for r in range(9)):
                return False
        return True

    ui.wait('read and write display measured KiB/s', rates)
    print('PASS: File Speed picker, cancellable read, measured write and exact preserved file length')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('path', type=Path)
    parser.add_argument('disk', type=Path, nargs='?')
    parser.add_argument('--prepare', action='store_true')
    args = parser.parse_args()
    if args.prepare:
        prepare(args.path.resolve())
    else:
        check(args.path.resolve(), args.disk.resolve())
