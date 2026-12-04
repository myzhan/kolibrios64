#!/usr/bin/env python3
"""Regenerate the native PlayNote PCM file reader and player."""
from pathlib import Path
import argparse
import shutil
import tempfile
from native_fasm import compile_c, fasm_source

app=Path(__file__).resolve().parents[1]/'user/playnote'
if __name__=='__main__':
    p=argparse.ArgumentParser(description=__doc__)
    p.add_argument('--clang',default='clang')
    args=p.parse_args()
    with tempfile.TemporaryDirectory() as tmp:
        src=Path(tmp)/'playnote.c';shutil.copyfile(app/'playnote.c',src)
        (app/'client.inc').write_text(fasm_source(compile_c(src,args.clang),'playnote','playnote_bss').replace('\nend virtual\n','\nplaynote_bss_end = $\nend virtual\n'))
