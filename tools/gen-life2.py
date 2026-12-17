#!/usr/bin/env python3
"""Regenerate the native Life2 renderer and original toolbar assets."""
import argparse
from pathlib import Path
import shutil
import tempfile

from PIL import Image

from native_fasm import compile_c, fasm_source

ROOT = Path(__file__).resolve().parents[1]


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--clang', default='clang')
    parser.add_argument('--original', type=Path, default=ROOT.parent / 'kolibrios')
    args = parser.parse_args()
    app = ROOT / 'user/life2'
    bmp = args.original / 'programs/demos/life2/life_bmp'
    names = ('hidemenu', 'clear', 'open', 'about', 'exit', 'generate', 'random',
             'v_circle', 'h_circle', 'line', 'scroll', 'winsize', 'size', 'speed')
    packed = bytearray()
    for name in names:
        with Image.open(bmp / (name + '.bmp')) as source:
            icon = source.convert('RGBA')
        tile = Image.new('RGBA', (14, 14), (255, 255, 255, 255))
        tile.paste(icon, (0, (14-icon.height)//2))
        pixels = bytearray(tile.tobytes('raw', 'BGRA'))
        for offset in range(0, len(pixels), 4):
            if pixels[offset:offset+3] != b'\xff\xff\xff':
                pixels[offset+3] = 0
        packed.extend(pixels)
    (app / 'toolbar.bgrx').write_bytes(packed)
    shutil.copyfile(bmp / 'pict_about.bmp', app / 'about.bmp')
    with tempfile.TemporaryDirectory() as work:
        source = Path(shutil.copy(app / 'life2.c', work))
        shutil.copy(app / 'pattern.h', work)
        assembly = compile_c(source, args.clang, extra_flags=('-Wall', '-Wextra', '-Werror'))
    (app / 'core.inc').write_text(fasm_source(assembly, 'life2', 'life2_bss', read_only_tables=True))


if __name__ == '__main__':
    main()
