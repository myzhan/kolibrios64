#!/usr/bin/env python3
"""Prepare the original KolibriOS shared-resource images for the native daemon."""
import argparse
from pathlib import Path
import re
import zlib

from PIL import Image

ROOT = Path(__file__).resolve().parents[1]


def generate(source, dest):
    dest.mkdir(parents=True, exist_ok=True)
    for side, count in ((32, 131), (18, 75)):
        with Image.open(source / f'data/common/icons{side}.png') as image:
            if image.size != (side, side * count):
                raise ValueError(f'Unexpected geometry for {image.filename}: {image.size}')
            pixels = image.convert('RGBA').tobytes('raw', 'BGRA')
        (dest / f'icons{side}.bgra.z').write_bytes(zlib.compress(pixels, level=9))

    source_text = (source / 'programs/system/reshare/checkbox.inc').read_text()
    palette = [int(color, 16) for color in re.findall(r'^P\d+\s*=\s*0x([0-9a-fA-F]+)', source_text,
                                                      re.MULTILINE)]
    entries = re.findall(r'^\s*db\s+([^;\n]+)', source_text.split('cbox_indexed:', 1)[1],
                         re.MULTILINE)
    indices = [int(index) for row in entries for index in row.split(',')]
    if len(palette) != 16 or len(indices) != 13 * 13:
        raise ValueError('Unexpected checkbox geometry or palette')
    (dest / 'checkbox.bgr').write_bytes(b''.join(palette[i].to_bytes(3, 'little') for i in indices))


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--source', type=Path, default=ROOT.parent / 'kolibrios')
    parser.add_argument('--out', type=Path, default=ROOT / 'user/reshare/assets')
    opts = parser.parse_args()
    generate(opts.source, opts.out)
