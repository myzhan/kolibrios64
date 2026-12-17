#!/usr/bin/env python3
"""Generate the native VOX editor or mover and pack the original toolbar and cursors."""
from pathlib import Path
from tempfile import TemporaryDirectory
import argparse
from native_fasm import compile_c, fasm_source

root = Path(__file__).resolve().parents[1]
parser = argparse.ArgumentParser(description=__doc__)
parser.add_argument('--clang', default='clang')
parser.add_argument('--toolbar', type=Path, help='Original voxel_editor/toolbar.png')
parser.add_argument('--mover', action='store_true', help='Build Vox Mover with utilites/toolbar_m.png')
args = parser.parse_args()
name = 'vox_mover' if args.mover else 'voxel'
app = root/'user'/name
if args.toolbar:
    from PIL import Image
    with Image.open(args.toolbar) as icons:
        assert icons.size == (16, (18 if args.mover else 27)*16)
        (app/'toolbar.raw').write_bytes(icons.convert('RGB').tobytes())
if args.toolbar and not args.mover:
    src = args.toolbar.parent
    with Image.open(src/'cursors.png') as icons, Image.open(src/'cursors_gr.png') as alpha:
        assert icons.size == alpha.size == (32, 4*32)
        pixels = bytearray(4*32*32*4)
        rgb = icons.convert('RGB').tobytes()
        pixels[0::4],pixels[1::4],pixels[2::4] = rgb[2::3],rgb[1::3],rgb[0::3]
        pixels[3::4] = alpha.convert('L').tobytes()
        (app/'cursors.raw').write_bytes(pixels)
with TemporaryDirectory() as tmp:
    src = Path(tmp)/(name+'.c')
    src.write_bytes((app/(name+'.c')).read_bytes())
    code = compile_c(src,args.clang,extra_flags=('-I'+str(app),'-fwrapv'))
    asm = fasm_source(code,'demo','demo_bss',initialized_data=True)
    (app/'core.inc').write_text(asm.replace('end virtual\n','assert $ <= 0x1007fc000\nend virtual\n'))
