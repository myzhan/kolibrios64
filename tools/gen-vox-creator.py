#!/usr/bin/env python3
"""Generate the Voxel Creator or Image Transform and pack the original toolbar."""
from pathlib import Path
from tempfile import TemporaryDirectory
import argparse
from native_fasm import compile_c, fasm_source

root = Path(__file__).resolve().parents[1]
parser = argparse.ArgumentParser(description=__doc__)
parser.add_argument('--clang', default='clang')
parser.add_argument('--toolbar', type=Path, help='Original utilites/toolbar.png')
parser.add_argument('--transform', action='store_true', help='Build Image Transform')
args = parser.parse_args()
name = 'img_transform' if args.transform else 'vox_creator'
app = root/'user'/name
if args.toolbar:
    from PIL import Image
    with Image.open(args.toolbar) as icons:
        assert icons.size == (16,80 if args.transform else 160)
        (app/'toolbar.raw').write_bytes(icons.convert('RGB').tobytes())
with TemporaryDirectory() as tmp:
    src = Path(tmp)/(name+'.c')
    src.write_bytes((app/src.name).read_bytes())
    code = compile_c(src,args.clang,extra_flags=('-I'+str(app),'-fwrapv'))
    asm = fasm_source(code,'demo','demo_bss',initialized_data=True)
    (app/'core.inc').write_text(asm.replace('end virtual\n','assert $ <= 0x1007fc000\nend virtual\n'))
