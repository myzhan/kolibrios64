#!/usr/bin/env python3
"""Byte-compare native zSea JPEG output to an independent Pillow decoder."""
import argparse
from io import BytesIO
from pathlib import Path
import runpy
import struct
import tempfile

from PIL import Image

plugin = runpy.run_path(str(Path(__file__).with_name('check-png2raw.py')))


def fixtures():
    for mode, color, progressive in [('RGB', (245, 64, 23), False),
                                     ('RGB', (67, 33, 126), True),
                                     ('CMYK', (18, 93, 221, 54), False),
                                     ('L', 127, True)]:
        image = Image.new(mode, (17, 9), color)
        if mode == 'RGB' and progressive:
            image.paste((25, 214, 193), (8, 0, 17, 9))
        stream = BytesIO()
        image.save(stream, 'JPEG', quality=95, progressive=progressive, subsampling=0)
        encoded = stream.getvalue()
        if not progressive:
            for n in (64000, 2048):
                encoded = (encoded[:2] + bytes([255, 254]) + struct.pack('>H', n+2) +
                           bytes(n) + encoded[2:])
        decoded = Image.open(BytesIO(encoded))
        if mode == 'L':
            palette = b''.join(bytes([i, i, i, 0]) for i in range(256))
            expected = plugin['raw'](*image.size, 8, 1, decoded.tobytes(), palette)
        else:
            pixels = decoded.convert('RGB').tobytes('raw', 'BGR')
            expected = plugin['raw'](*image.size, 8, 3, pixels)
        yield encoded, expected


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--bin-dir', type=Path, required=True)
    args = parser.parse_args()
    with tempfile.TemporaryDirectory(prefix='k64-jpeg2raw-', dir='/tmp') as folder:
        plugin['check'](Path(folder), args.bin_dir.resolve(), 'JPEG', fixtures)
