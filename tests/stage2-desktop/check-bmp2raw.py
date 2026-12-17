#!/usr/bin/env python3
"""Compare native zSea BMP conversion against exact RAW records."""
import argparse
from pathlib import Path
import runpy
import struct
import tempfile

plugin = runpy.run_path(str(Path(__file__).with_name('check-png2raw.py')))


def bmp(width, height, bits, payload, mode=0, palette=b'', masks=()):
    fields = b''.join(struct.pack('<I', value) for value in masks)
    start = 54 + len(fields) + len(palette)
    return (struct.pack('<2sI4xI', b'BM', start + len(payload), start)
            + struct.pack('<IiiHHIIiiII', 40, width, height, 1, bits, mode,
                          len(payload), 0, 0, len(palette)//4, 0)
            + fields + palette + payload)


def raw(width, height, bits, data, palette=b''):
    channels = 3 if bits >= 15 else 1
    depth = min(bits//3, 8) if channels == 3 else bits
    return (struct.pack('<4sIIIHH6I', b'RAW ', width, height, bits, depth, channels,
                        44 if palette else 0, len(palette), 44 + len(palette), len(data), 0, 0)
            + palette + data)


def fixtures():
    yield bmp(1, 2, 24, bytes(range(8))), raw(1, 2, 24, bytes([4, 5, 6, 0, 1, 2]))
    yield (bmp(1, -2, 32, bytes(range(8)), 3, masks=(0xff000000, 0xff0000, 0xff00)),
           raw(1, 2, 32, bytes([1, 2, 3, 0, 5, 6, 7, 0])))
    palette = bytes(range(16))
    # Odd x after an encoded run, absolute mode and EOL. Top row skips a pixel.
    runs = bytes([1, 0x10, 0, 3, 0x23, 0x10, 0, 0, 0, 2, 1, 0, 3, 0x23, 0, 1])
    yield (bmp(4, 2, 4, runs, 2, palette),
           raw(4, 2, 4, bytes([2, 0x32, 0x12, 0x31]), palette.ljust(64, bytes(1))))
    runs = bytes([2, 3, 0, 3, 1, 2, 3, 0, 0, 1])
    yield (bmp(5, 1, 8, runs, 1, palette),
           raw(5, 1, 8, bytes([3, 3, 1, 2, 3]), palette.ljust(1024, bytes(1))))
    yield (bmp(1, 1, 16, bytes([0x23, 1, 0, 0]), 3, masks=(0xf00, 0xf0, 15)),
           raw(1, 1, 15, bytes([0x86, 8])))
    yield (bmp(2, 1, 16, bytes(range(4)), 3, masks=(0xf800, 0x7e0, 31)),
           raw(2, 1, 16, bytes(range(4))))


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir', type=Path, required=True)
    args = parser.parse_args()
    with tempfile.TemporaryDirectory(prefix='k64-bmp2raw-', dir='/tmp') as folder:
        plugin['check'](Path(folder), args.bin_dir.resolve(), 'BMP', fixtures)
