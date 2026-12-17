#!/usr/bin/env python3
"""Regenerate the native BirdBench assembly."""
import argparse
from pathlib import Path
import shutil
import tempfile

from PIL import Image

from native_fasm import compile_c, fasm_source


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
    with tempfile.TemporaryDirectory() as work:
        source = Path(shutil.copyfile(directory / 'bbench.c', Path(work) / 'bbench.c'))
        assembly = compile_c(source, args.clang)
    (directory / 'core.inc').write_text(fasm_source(assembly, 'bbench', 'bbench_bss', read_only_tables=True))


if __name__ == '__main__':
    main()
