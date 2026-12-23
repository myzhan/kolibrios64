#!/usr/bin/env python3
"""Rebuild Life 18.11.20 and extract its original vertical toolbar strip."""
import argparse
from pathlib import Path
import shutil
import tempfile
from PIL import Image
from native_fasm import compile_c, fasm_source

root = Path(__file__).resolve().parents[1]
parser = argparse.ArgumentParser(description=__doc__)
parser.add_argument('--clang', default='clang')
parser.add_argument('--original', type=Path, default=root.parent/'kolibrios')
args = parser.parse_args()
app = root/'user/life3'
with Image.open(args.original/'programs/games/life3/life3tb.png') as src:
    if src.size != (21, 210):
        raise ValueError('Expected ten 21x21 Life3 icons')
    icons = src.convert('RGB').tobytes('raw', 'BGRX')
with tempfile.TemporaryDirectory() as work:
    source = Path(shutil.copy(app/'life3.c', work))
    for header in app.glob('*.h'):
        shutil.copy(header, work)
    assembly = compile_c(source, args.clang, extra_flags=('-Wall', '-Wextra', '-Werror'))
    core = fasm_source(assembly, 'life3', 'life3_bss', read_only_tables=True)
(app/'core.inc').write_text(core)
(app/'toolbar.bgrx').write_bytes(icons)
