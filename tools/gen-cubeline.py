#!/usr/bin/env python3
"""Compile the stock Cubeline GL_LINES scene with its native software renderer."""
import argparse
from pathlib import Path
import tempfile

from native_fasm import compile_c, fasm_source

root = Path(__file__).resolve().parents[1]
p = argparse.ArgumentParser(description=__doc__)
p.add_argument('--source',type=Path,default=root.parent/'kolibrios/programs/demos/cubeline/main.cpp')
p.add_argument('--clang',default='clang')
args = p.parse_args()
app = root/'user/cubeline'
original = args.source.read_bytes().decode('cp1251')
step = next(line for line in original.splitlines() if line.startswith('#define CUBE_STEP '))
scene = original[original.index('static void draw_cube()'):original.index('static void DrawGL()')]
with tempfile.TemporaryDirectory() as tmp:
    unit = Path(tmp)/'cubeline.c'
    unit.write_text((app/'renderer.c').read_text()+'\n'+step+'\n'+scene)
    (app/'core.inc').write_text(fasm_source(compile_c(unit,args.clang),'cubeline','cubeline_bss'))
