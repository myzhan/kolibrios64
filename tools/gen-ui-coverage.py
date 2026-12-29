#!/usr/bin/env python3
"""Regenerate optional fixed-cell coverage maps using Pillow and fontTools."""
import argparse
from pathlib import Path

from fontTools.ttLib import TTFont
from PIL import Image, ImageDraw, ImageFont

ROOT = Path(__file__).resolve().parents[1]
FONTS = ROOT / 'user/charsets/fonts'


def render(source, start, end, width, size, baseline, name):
    cmap = TTFont(source).getBestCmap()
    factor = 4
    font = ImageFont.truetype(str(source), size*factor, layout_engine=ImageFont.Layout.BASIC)
    if width == 16:
        font.set_variation_by_axes([450])
    out = bytearray(b'K4A1')
    for code in range(start, end):
        # An all-FF tile signals a missing glyph, which uses Unifont.
        if code not in cmap:
            out.extend(b'\xff' * (width * 8))
            continue
        img = Image.new('L', (width*factor, 16*factor))
        ImageDraw.Draw(img).text((width*factor//2, baseline*factor), chr(code),
                                 font=font, anchor='ms', fill=255)
        data = img.resize((width, 16), Image.Resampling.BOX).tobytes()
        values = [(v*15 + 127)//255 for v in data]
        out.extend(a | b << 4 for a, b in zip(values[::2], values[1::2]))
    (FONTS/name).write_bytes(out)
    print(name, len(out), 'bytes')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('noto_sc', type=Path, help='NotoSansSC[wght].ttf')
    args = parser.parse_args()
    render(ROOT/'user/truetype/DroidSansMono.ttf', 32, 127, 8, 13, 13, 'UI8.A4')
    render(args.noto_sc, 0x3000, 0xa000, 16, 16, 14, 'UI16.A4')
