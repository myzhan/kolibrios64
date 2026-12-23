#!/usr/bin/env python3
"""Regenerate native board games from their freestanding C sources."""
import argparse
from pathlib import Path
import shutil
import tempfile

from native_fasm import compile_c, fasm_source

root = Path(__file__).resolve().parents[1]
parser = argparse.ArgumentParser(description=__doc__)
parser.add_argument('game', choices=['lines','freecell','classic','soko','solitare'])
parser.add_argument('--clang', default='clang')
args = parser.parse_args()
app = root / 'user' / ('freecell' if args.game == 'classic' else args.game)
output = 'classic-core.inc' if args.game == 'classic' else 'core.inc'
with tempfile.TemporaryDirectory() as work:
    source = Path(work) / (args.game + '.c')
    shutil.copyfile(app / source.name, source)
    for header in app.glob('*.h'):
        shutil.copyfile(header, source.with_name(header.name))
    assembly = compile_c(source, args.clang)
    (app / output).write_text(fasm_source(assembly, args.game, args.game+'_bss'))
