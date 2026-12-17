#!/usr/bin/env python3
"""Check XCF composition, directory navigation, and rollback in native viewers."""

import argparse
from pathlib import Path
import runpy
import struct
import tempfile

from fixture_manifest import fixture_manifest

HERE = Path(__file__).resolve().parent
desktop = runpy.run_path(str(HERE / 'demo-session.py'))
hardware = runpy.run_path(str(HERE / 'check-hardware-boot.py'))
run_command = runpy.run_path(str(HERE / 'check-ac97snd.py'))['run_command']
ROOT = desktop['ROOT']


def words(*values):
    return struct.pack('>' + 'I' * len(values), *(n & 0xffffffff for n in values))


def properties(entries):
    return b''.join(words(tag, len(payload)) + payload for tag, payload in entries) + words(0, 0)


def rle_plane(plane):
    if len(set(plane)) == 1 and len(plane) > 127:
        return b'\x7f' + struct.pack('>H', len(plane)) + plane[:1]
    if len(plane) > 127 and plane[0] != plane[-1]:
        return b'\x80' + struct.pack('>H', len(plane)) + plane
    return b''.join(bytes((256 - len(plane[i:i+127]),)) + plane[i:i+127]
                    for i in range(0, len(plane), 127))


class Fixture:
    def __init__(self, width, height, color_type=0, *, compressed=True, palette=None):
        self.compressed = compressed
        entries = [(17, bytes((compressed,)))]
        if palette:
            entries.append((1, words(len(palette) // 3) + palette))
        self.data = bytearray(b'gimp xcf ' + (b'v001\0' if palette else b'file\0') +
                              words(width, height, color_type) + properties(entries))

    def reserve(self, count):
        offset = len(self.data)
        self.data.extend(bytes(count * 4))
        return offset

    def patch(self, offset, value):
        self.data[offset:offset+4] = words(value)

    def image(self, width, height, channels, pixel):
        hierarchy = len(self.data)
        self.data.extend(words(width, height, channels, hierarchy + 20, 0))
        self.data.extend(words(width, height))
        positions = [(x, y) for y in range(0, height, 64) for x in range(0, width, 64)]
        table = self.reserve(len(positions) + 1)
        for index, (x, y) in enumerate(positions):
            self.patch(table + index * 4, len(self.data))
            raw = bytes(value for row in range(y, min(y + 64, height))
                        for col in range(x, min(x + 64, width))
                        for value in pixel(col, row))
            if self.compressed:
                raw = b''.join(rle_plane(raw[i::channels]) for i in range(channels))
            self.data.extend(raw)
        return hierarchy

    def layer(self, width, height, dtype, channels, pixel, *, mask=None, props=()):
        layer = len(self.data)
        self.data.extend(words(width, height, dtype, 2) + b'L\0')
        self.data.extend(properties(props))
        refs = self.reserve(2)
        self.patch(refs, self.image(width, height, channels, pixel))
        if mask:
            self.patch(refs + 4, len(self.data))
            self.data.extend(words(width, height, 2) + b'M\0' + properties(()))
            ref = self.reserve(1)
            self.patch(ref, self.image(width, height, 1, mask))
        return layer


def make_fixtures():
    layered = Fixture(128, 128)
    table = layered.reserve(6)  # four layers, end of layers, end of channels
    layered.patch(table, layered.layer(128, 128, 1, 4, lambda x,y: (255, 0, 255, 255),
                                      props=((8, words(0)),)))
    layered.patch(table + 4, layered.layer(
        110, 128, 1, 4, lambda x,y: (224, 32, 48, 255),
        props=((6, words(128)), (15, words(-8, 0))),
        mask=lambda x,y: (255 if y < 64 else x % 256,)))
    layered.patch(table + 8, layered.layer(
        48, 48, 1, 4, lambda x,y: (128, 255, 128, 255),
        props=((7, words(3)), (15, words(74, 74)))))
    layered.patch(table + 12, layered.layer(128, 128, 0, 3, lambda x,y: (32, 96, 192)))

    indexed = Fixture(128, 128, 2, compressed=False, palette=bytes((23, 50, 94, 80, 210, 115)))
    indexed_table = indexed.reserve(3)
    indexed.patch(indexed_table, indexed.layer(128, 128, 5, 2,
                                               lambda x,y: (y >= 64, 255 if x < 64 else 0)))

    gray = Fixture(128, 128, 1)
    gray_table = gray.reserve(3)
    gray.patch(gray_table, gray.layer(128, 128, 2, 1, lambda x,y: ((x + y) & 255,)))

    broken = bytearray(layered.data)
    first_layer, = struct.unpack_from('>I', broken, table + 4)
    # Jump into the end of the file where a layer header cannot fit.
    struct.pack_into('>I', broken, table + 4, len(broken) - 1)
    assert first_layer > table
    truncated = bytes(gray.data[:-4])
    return {
        '/XCF/A.XCF': bytes(layered.data), '/XCF/B.XCF': bytes(indexed.data),
        '/GRAY.XCF': bytes(gray.data), '/BROKEN.XCF': bytes(broken), '/SHORT.XCF': truncated,
    }


def prepare(disk):
    builder = runpy.run_path(str(ROOT / 'tools/build-fat32-image.py'))
    manifest = fixture_manifest(builder, ROOT / 'user/desktop-manifest.json')
    with tempfile.TemporaryDirectory() as folder:
        for number, (name, data) in enumerate(make_fixtures().items()):
            path = Path(folder) / str(number)
            path.write_bytes(data)
            manifest[name] = path
        disk.write_bytes(builder['build_image'](manifest=manifest)[0])


def check(bin_dir):
    with tempfile.TemporaryDirectory(prefix='k64-xcf-', dir='/tmp') as folder:
        case = Path(folder)
        disk = case / 'disk.img'
        prepare(disk)
        art = case / 'qemu'
        # Leave RAM for the decoder heap alongside the RAM disk and the 2x scanout.
        with hardware['machine'](art, bin_dir, disk, serial=f'file:{art / "serial.log"}',
                                 memory=256, vga='none',
                                 devices=('virtio-vga,xres=2048,yres=1536',)):
            ui = desktop['Desktop'](art)
            points = ((425,305), (575,305), (425,452), (575,452))
            origins = ((0,0), (128,120))  # desktop and generic launch paths
            layered = ((128,64,120), (128,64,120), (41,93,185), (60,82,86))
            indexed = ((23,50,94), (255,255,255), (80,210,115), (255,255,255))
            error = desktop['runtime']['glyph_line']('Could not open', bytes.fromhex('acbccd'),
                                                    bytes.fromhex('182532'))

            def screen(expected, current=points, tolerance=2):
                def matches(frame):
                    for dx, dy in origins:
                        points_at_origin = tuple((x+dx, y+dy) for x,y in current)
                        if all(abs(a-b) <= tolerance for actual, target in
                               zip(desktop['pixels'](frame, points_at_origin), expected)
                               for a,b in zip(actual, target)):
                            return True
                    return False
                return matches

            def enter_path(path):
                ui.key('f3')
                for ch in path.lower():
                    ui.key({'/': 'slash', '.': 'dot'}.get(ch, ch))
                ui.key('ret')
                ui.move(960, 640)

            def rejected(frame):
                return screen(indexed)(frame) and any(b''.join(
                    frame[(y*1024+208+dx)*3:(y*1024+320+dx)*3]
                    for y in range(525+dy,541+dy)) == error for dx,dy in origins)

            ui.wait('desktop', lambda _: 'K64-FOUNDATION-OK' in (art/'serial.log').read_text())
            run_command(ui, 'open /xcf/a.xcf')
            ui.move(960, 640)
            ui.wait('XCF association, masks, RLE tiles and Multiply', screen(layered))
            ui.key('right')
            ui.wait('indexed raw XCF from directory navigation', screen(indexed))
            enter_path('/BROKEN.XCF')
            ui.wait('bad layer offset preserves previous canvas', rejected)
            enter_path('/SHORT.XCF')
            ui.wait('truncated RLE tile preserves previous canvas', rejected)
            enter_path('/GRAY.XCF')
            ui.wait('grayscale literal runs crossing tile boundaries',
                    screen(((34,)*3, (118,)*3, (117,)*3, (201,)*3)))
            ui.key('esc')
            run_command(ui, 'zsea /xcf/b.xcf')
            ui.move(960, 640)
            ui.wait('zSea shares the XCF raster decoder',
                    screen(((23,50,94), (80,210,115)), ((450,340),(450,420))))
    print('PASS: XCF layers, masks, RGB/gray/indexed tiles, Files routing, browsing, rollback and zSea')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir', required=True, type=Path)
    args = parser.parse_args()
    check(args.bin_dir.resolve())
