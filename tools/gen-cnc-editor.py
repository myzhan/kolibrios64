#!/usr/bin/env python3
"""Generate the native CNC editor and pack the original toolbar and tree sprites."""
from pathlib import Path
from tempfile import TemporaryDirectory
import argparse
from native_fasm import compile_c, fasm_source

root = Path(__file__).resolve().parents[1]
app = root/'user/cnc_editor'
parser = argparse.ArgumentParser(description=__doc__)
parser.add_argument('--clang', default='clang')
parser.add_argument('--toolbar', type=Path, help='Original cnc_editor directory')
args = parser.parse_args()
if args.toolbar:
    from PIL import Image
    with (app/'toolbar.raw').open('wb') as file:
        for name, rows in [('toolbar',20), ('objects',3), ('tl_sys_16',11)]:
            with Image.open(args.toolbar / (name+'.png')) as icons:
                assert icons.size == (16, rows*16)
                file.write(icons.convert('RGB').tobytes('raw','BGRX'))
with TemporaryDirectory() as tmp:
    src = Path(tmp)/'cnc_editor.c'
    src.write_bytes((app/'cnc_editor.c').read_bytes())
    code = compile_c(src,args.clang,extra_flags=('-I'+str(app),'-fwrapv'))
    asm = fasm_source(code,'demo','demo_bss',initialized_data=True)
    (app/'core.inc').write_text(asm.replace('end virtual\n','assert $ <= 0x1007fc000\nend virtual\n'))
