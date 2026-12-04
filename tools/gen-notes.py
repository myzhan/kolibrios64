#!/usr/bin/env python3
"""Regenerate the native Notes frontend and the stock notebook artwork."""
import argparse
from pathlib import Path
import shutil
import tempfile
from native_fasm import compile_c, fasm_source

root=Path(__file__).resolve().parents[1]
app=root/'user/notes'
if __name__=='__main__':
    p=argparse.ArgumentParser(description=__doc__)
    p.add_argument('--stock',type=Path,help="optional stock C-- notes directory")
    p.add_argument('--clang',default='clang')
    args=p.parse_args()
    if args.stock:
        for name in ('edge','checkbox'):
            shutil.copyfile(args.stock/'img'/(name+'.raw'),app/(name+'.bgr'))
        shutil.copyfile(args.stock/'notes.txt',app/'notes.txt')
    with tempfile.TemporaryDirectory() as tmp:
        src=Path(tmp)/'notes.c';shutil.copyfile(app/'notes.c',src)
        (app/'core.inc').write_text(fasm_source(compile_c(src,args.clang),'notes','notes_bss'))
