#!/usr/bin/env python3
"""Regenerate C4's native code and original lossless stone artwork."""
from pathlib import Path
import argparse
import tempfile
from PIL import Image
from native_fasm import compile_c, fasm_source

root=Path(__file__).resolve().parents[1]
app=root/'user/c4'
parser=argparse.ArgumentParser(description=__doc__)
parser.add_argument('--source',type=Path,default=root.parent/'kolibrios/programs/games/c4')
parser.add_argument('--clang',default='clang')

if __name__=='__main__':
    args=parser.parse_args()
    with tempfile.TemporaryDirectory() as tmp:
        source=Path(tmp)/'c4.c'
        source.write_bytes((app/'c4.c').read_bytes())
        (app/'core.inc').write_text(fasm_source(compile_c(source,args.clang),'c4','c4_bss'))
    with (app/'stones.bgrx').open('wb') as out:
        for name in ('red','blue'):
            with Image.open(args.source/(name+'.pcx')) as stone:
                assert stone.size==(32,32)
                out.write(stone.convert('RGB').tobytes('raw','BGRX'))
