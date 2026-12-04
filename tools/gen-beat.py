#!/usr/bin/env python3
"""Compile Beat's original drawing, tempo lookup and controls against native K64 services."""
import argparse
from pathlib import Path
import tempfile
from native_fasm import compile_c, fasm_source
root=Path(__file__).resolve().parents[1]
app=root/'user/beat'

def port(src):
    program=(src/'Beat.c').read_bytes().decode('cp866').replace('\r','')
    header=(src/'Beat_lib.h').read_bytes().decode('cp866').replace('\r','')
    data=program[program.index('char header[]'):program.index('#include "Beat_lang.h"')].replace('counterIndicatorFlag =','int counterIndicatorFlag =')
    data=data.replace('short tempo =','unsigned short tempo =').replace('char tempoSelector =','unsigned char tempoSelector =').replace('char accentBeatFlags[','unsigned char accentBeatFlags[')
    keys=program[program.index('#define  KEY_ARROW_UP'):program.index('#define SMPL_NAME1')]
    draw=header[header.index('static inline void showNamedButton'):header.index('void drawWindow()')]
    controls=program[program.index('case EVENT_KEY:',program.index('int main(')):]
    controls=controls[:controls.rindex('return 0;')] if controls.rstrip().endswith('return 0;\n}') else controls
    # Keep only the stock switch cases, not the old toolchain's entry-point epilogue.
    controls=controls[:controls.rindex('break;')+6]
    return '\n'.join([data,keys,'#define lang_en 1',(app/'platform.c').read_text(),draw,
                       (app/'window.c').read_text(),controls,'}\n}\n}\n'])

if __name__=='__main__':
    p=argparse.ArgumentParser(description=__doc__);p.add_argument('--clang',default='clang')
    p.add_argument('--source',type=Path,default=root.parent/'kolibrios/programs/media/Beat')
    args=p.parse_args()
    with tempfile.TemporaryDirectory() as tmp:
        c=Path(tmp)/'beat.c';c.write_text(port(args.source))
        (app/'core.inc').write_text(fasm_source(compile_c(c,args.clang),'beat','beat_bss',initialized_data=True))
