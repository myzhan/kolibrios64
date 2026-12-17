#!/usr/bin/env python3
"""Generate native LogEl and pack the original toolbar and cursors."""
from pathlib import Path
from tempfile import TemporaryDirectory
import argparse
from native_fasm import compile_c, fasm_source

root = Path(__file__).resolve().parents[1]
parser = argparse.ArgumentParser(description=__doc__)
parser.add_argument('--clang', default='clang')
parser.add_argument('--assets', type=Path, help='Original programs/media/log_el folder')
args = parser.parse_args()
name = 'log_el'
app = root/'user'/name
if args.assets:
    from PIL import Image
    src = args.assets
    atlas = bytearray()
    for filename,count in [('toolbar',25),('objects',5),('tl_sys_16',11)]:
        with Image.open(src/(filename+'.png')) as icons:
            assert icons.size == (16,16*count)
            atlas.extend(icons.convert('RGB').tobytes())
    (app/'toolbar.raw').write_bytes(atlas)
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
