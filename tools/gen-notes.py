#!/usr/bin/env python3
"""Regenerate the native Notes frontend and the stock notebook artwork."""
import argparse
from pathlib import Path
import shutil
import cmm64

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
    (app/'core.inc').write_text(cmm64.generate(cmm64.read_source(app/'notes.cmm'), [], args.clang))
