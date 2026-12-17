#!/usr/bin/env python3
"""Regenerate the native Driver Installer assembly."""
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
    directory = Path(__file__).resolve().parents[1] / 'user/drvinst'
    common = directory.parents[2]/'kolibrios/data/common'
    atlas = Image.open(common/'icons32.png').convert('RGBA')
    # Only metadata and documentation belong in the native distribution.
    for name in ['drvinf.ini', *(d+'/readme.txt' for d in ('acpi', 'atikms', 'i915', 'vmware'))]:
        dest = directory/'catalog'/name
        dest.parent.mkdir(parents=True, exist_ok=True)
        dest.write_bytes((common/'drivers'/name).read_bytes().replace(b'\r\n', b'\n'))
    with (directory/'icons.bgrx').open('wb') as out:
        for index in (37, 38, 61, 64):
            tile = Image.new('RGBA', (32, 32), (240, 240, 240, 255))
            tile.alpha_composite(atlas.crop((0, index*32, 32, (index+1)*32)))
            out.write(tile.convert('RGB').tobytes('raw', 'BGRX'))
    with tempfile.TemporaryDirectory() as work:
        source = Path(shutil.copyfile(directory / 'drvinst.c', Path(work) / 'drvinst.c'))
        assembly = compile_c(source, args.clang)
    (directory / 'core.inc').write_text(fasm_source(assembly, 'drvinst', 'drvinst_bss', read_only_tables=True))


if __name__ == '__main__':
    main()
