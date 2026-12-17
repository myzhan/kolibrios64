#!/usr/bin/env python3
"""Regenerate the assembly for the native Pixie folder player."""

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
    app = Path(__file__).resolve().parents[1] / 'user/pixie'
    with tempfile.TemporaryDirectory() as temporary:
        source = Path(shutil.copy(app / 'pixie.c', temporary))
        assembly = compile_c(source, args.clang, extra_flags=('-std=c23', '-I', str(app.parent / 'common')))
    (app / 'core.inc').write_text(fasm_source(assembly, 'pixie', 'pixie_bss', read_only_tables=True))
    with Image.open(app / 'pixieskn.png') as skin:
        if skin.mode != 'P' or skin.size != (447, 75):
            raise ValueError('expected the original indexed 447×75 Pixie skin')
        palette = skin.getpalette()
        colors = bytearray(256 * 4)
        for index, (r, g, b) in enumerate(zip(palette[::3], palette[1::3], palette[2::3])):
            colors[index * 4:index * 4 + 4] = bytes((b, g, r, 0))
        (app / 'skin.bin').write_bytes(colors + skin.tobytes())


if __name__ == '__main__':
    main()
