#!/usr/bin/env python3
"""Build the Globe renderer and pack its original indexed map, toolbar and font."""
import argparse
from pathlib import Path
import tempfile
from PIL import Image
from native_fasm import compile_c, fasm_source

root = Path(__file__).resolve().parents[1]
parser = argparse.ArgumentParser(description=__doc__)
parser.add_argument('--programs', type=Path, default=root.parent/'kolibrios/programs')
parser.add_argument('--clang', default='clang')
args = parser.parse_args()
app = root/'user/textures1'
examples = args.programs/'develop/libraries/TinyGL/asm_fork/examples'
earth = Image.open(examples/'text_2.png')
icons = Image.open(examples/'toolb_1.png').convert('RGB')
font = Image.open(args.programs/'fs/kfar/font8x9.bmp').convert('1')
if (earth.size, earth.mode, icons.size, font.size) != ((1024,512),'P',(21,105),(128,144)):
    raise ValueError('unexpected TinyGL example assets')
palette = Image.new('P', (256,1))
palette.putpalette(earth.getpalette())
palette.putdata(range(256))
with tempfile.TemporaryDirectory() as tmp:
    source = Path(tmp)/'globe.c'
    source.write_bytes((app/'globe.c').read_bytes())
    code = fasm_source(compile_c(source, args.clang), 'globe', 'globe_bss')
    (app/'core.inc').write_text(code.replace('end virtual\n','assert $ <= 0x1007fc000\nend virtual\n'))
(app/'earth.raw').write_bytes(earth.tobytes()+palette.convert('RGB').tobytes('raw','BGRX')+
                              icons.crop((0,21,21,105)).tobytes('raw','BGRX')+font.tobytes())
