#!/usr/bin/env python3
"""Regenerate the native BirdBench assembly."""
import argparse
from pathlib import Path

from PIL import Image

import cmm64


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--clang', default='clang')
    args = parser.parse_args()
    directory = Path(__file__).resolve().parents[1] / 'user/bbench'
    atlas = Image.open(directory.parents[2]/'kolibrios/data/common/icons32.png').convert('RGBA')
    with (directory/'icons.bgrx').open('wb') as out:
        for index in (37, 27, 50):
            tile = Image.new('RGBA', (32, 32), (240, 240, 240, 255))
            tile.alpha_composite(atlas.crop((0, index*32, 32, (index+1)*32)))
            out.write(tile.convert('RGB').tobytes('raw', 'BGRX'))
    code = cmm64.generate(cmm64.read_source(directory / 'bbench.cmm'), [], args.clang)
    (directory / 'core.inc').write_text(code)


if __name__ == '__main__':
    main()
