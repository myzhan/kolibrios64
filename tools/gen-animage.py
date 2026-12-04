#!/usr/bin/env python3
"""Regenerate ANIMAGE native code and its original toolbar and zoom artwork."""
import argparse
from pathlib import Path
import tempfile
import re
from PIL import Image
from native_fasm import compile_c, fasm_source

root=Path(__file__).resolve().parents[1]
app=root/'user/animage'

if __name__=='__main__':
    parser=argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--source',type=Path,default=root.parent/'kolibrios/programs/media/animage')
    parser.add_argument('--clang',default='clang')
    args=parser.parse_args()
    with tempfile.TemporaryDirectory() as tmp:
        source=Path(tmp)/'animage.c'
        source.write_text('\n'.join((app/name).read_text() for name in ('editor.c','files.c','ui.c')))
        assembly = compile_c(source, args.clang, extra_flags=('-I' + str(root / 'user/common'),))
        (app/'core.inc').write_text(fasm_source(assembly,'animage','editor_bss',read_only_tables=True))
    for name,target,size in [('panel_buttons','toolbar',(417,46)),('panel_zoom','zoom',(18,126))]:
        with Image.open(args.source/(name+'.png')) as im:
            if im.size!=size: raise ValueError(f'unexpected toolbar dimensions for {name}')
            (app/(target+'.bgrx')).write_bytes(im.convert('RGB').tobytes('raw','BGRX'))

    def mask_bytes(name):
        rows=re.findall(r'^db[ \t]+([0-9,]+)',(args.source/(name+'.inc')).read_text(),re.MULTILINE)
        return bytes(int(n) for row in rows for n in row.split(','))
    # The original indexes five consecutive 20x20 brushes and always uses
    # the first spray mask. Width tables have one 5x5 mask per line size.
    brushes=mask_bytes('brushes')[:2000]
    spray=mask_bytes('spray')[:400]
    widths=mask_bytes('width_lines')
    if len(brushes)!=2000 or len(spray)!=400 or len(widths)!=250:
        raise ValueError('unexpected ANIMAGE instrument mask layout')
    (app/'masks.bin').write_bytes(brushes+spray+widths)
