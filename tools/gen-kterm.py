#!/usr/bin/env python3
"""Generate native kterm and the four stock ICONS18 toolbar tiles."""
import argparse
from pathlib import Path
import tempfile
from PIL import Image
from native_fasm import compile_c, fasm_source

root = Path(__file__).resolve().parents[1]
app = root/'user/kterm'
parser = argparse.ArgumentParser(description=__doc__)
parser.add_argument('--icons', type=Path, default=root.parent/'kolibrios/data/common/icons18.png')
parser.add_argument('--clang', default='clang')
parser.add_argument('--check', action='store_true')
args = parser.parse_args()
with Image.open(args.icons) as strip:
    if strip.width != 18 or strip.height < 64*18:
        raise ValueError('unexpected icons18 geometry')
    back = Image.new('RGBA', strip.size, 'white')
    back.alpha_composite(strip.convert('RGBA'))
    icons = b''.join(back.crop((0,i*18,18,(i+1)*18)).convert('RGB').tobytes('raw','BGRX')
                     for i in (60,4,63,49))
with tempfile.TemporaryDirectory() as d:
    src = Path(d)/'kterm.c'
    src.write_bytes((app/src.name).read_bytes())
    assembly = compile_c(src, args.clang, extra_flags=('-Wall','-Werror'))
    code = fasm_source(assembly, 'kt', 'kt_data', initialized_data=True)
for name, data in [('icons.raw', icons), ('core.inc', code.encode())]:
    if args.check:
        if (app/name).read_bytes() != data:
            raise SystemExit(f'stale kterm {name}')
    else:
        (app/name).write_bytes(data)
