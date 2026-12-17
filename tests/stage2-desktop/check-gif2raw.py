#!/usr/bin/env python3
"""Verify zSea RAW1 frame tables and GIF-LZW on a private FAT32 disk."""
import argparse
from pathlib import Path
import runpy
import struct
import tempfile

plugin = runpy.run_path(str(Path(__file__).with_name('check-png2raw.py')))
GLOBAL = bytes.fromhex('010203 fe8040')
LOCAL = bytes.fromhex('4080fe 030201')


def screen(w, h, version=b'89a', palette=GLOBAL):
    return b'GIF' + version + struct.pack('<HHBBB', w, h, 128 if palette else 0, 0, 0) + palette


def frame(x, y, w, h, values, local=b'', interlaced=False):
    # Insert a clear before every literal and split codes across sub-blocks.
    bits = 5 << (6 * len(values))
    for i, value in enumerate(values):
        bits |= (4 + (value << 3)) << (6 * i)
    stream = bits.to_bytes((6 * len(values) + 10)//8, 'little')
    flags = (128 if local else 0) | (64 if interlaced else 0)
    return (b',' + struct.pack('<4HB', x, y, w, h, flags) + local + bytes([2]) +
            b''.join(bytes([1, b]) for b in stream) + bytes(1))


def raw1(width, height, frames):
    header = struct.pack('<4sIII', b'RAW1', len(frames), width, height)
    records = b''
    for w, h, pos, delay, flags, key, colors, indices in frames:
        records += bytes(-len(records) % 4)
        offset = 16 + 16*len(frames) + len(records)
        header += struct.pack('<IIIHBB', offset, *pos, delay, flags, key)
        palette = b''.join(colors[i:i+3][::-1] + bytes(1) for i in range(0, len(colors), 3))
        records += plugin['raw'](w, h, 8, 1, bytes(indices), palette.ljust(1024, bytes(1)))
    return header + records


def fixtures():
    single = screen(1, 1, b'87a') + frame(0, 0, 1, 1, [1]) + b';'
    yield single, raw1(1, 1, [(1, 1, (0, 0), 0, 0, 0, GLOBAL, [1])])
    gce = bytes([33, 249, 4, 9, 23, 1, 1, 0])
    src = (screen(4, 3) + bytes([33, 254, 2, 10, 1, 0]) + gce
           + frame(1, 1, 3, 1, [0, 1, 0]) + frame(0, 2, 2, 1, [1, 0], LOCAL) + b';')
    yield src, raw1(4, 3, [(3, 1, (1, 1), 279, 9, 1, GLOBAL, [0, 1, 0]),
                          (2, 1, (0, 2), 0, 0, 0, LOCAL, [1, 0])])
    values = [1, 0, 0, 1, 0, 1, 1, 0, 0]
    passes = [values[i] for i in (0, 8, 4, 2, 6, 1, 3, 5, 7)]
    src = screen(1, 9, palette=b'') + frame(0, 0, 1, 9, passes, LOCAL, True) + b';'
    yield src, raw1(1, 9, [(1, 9, (0, 0), 0, 0, 0, LOCAL, values)])
    # LZW clear, literal, next dictionary code (KwKwK), end.
    src = screen(3, 1) + b',' + struct.pack('<4HB', 0, 0, 3, 1, 0)
    yield src + bytes([2, 2, 0x8c, 0x0b, 0, 59]), raw1(3, 1, [(3, 1, (0, 0), 0, 0, 0, GLOBAL, [1]*3)])


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir', type=Path, required=True)
    args = parser.parse_args()
    with tempfile.TemporaryDirectory(prefix='k64-gif2raw-', dir='/tmp') as folder:
        plugin['check'](Path(folder), args.bin_dir.resolve(), 'GIF', fixtures)
