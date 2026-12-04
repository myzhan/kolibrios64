#!/usr/bin/env python3
"""Generate MidAMP's native fasm2 include from the MIDI parser and player."""
import argparse
from pathlib import Path
import shutil
import tempfile

from native_fasm import compile_c, fasm_source

APP = Path(__file__).resolve().parents[1] / 'user/midamp'

parser = argparse.ArgumentParser(description=__doc__)
parser.add_argument('--clang', default='clang')
args = parser.parse_args()
with tempfile.TemporaryDirectory() as directory:
    scratch = Path(directory)
    for name in ('midamp.c', 'midi.c'):
        shutil.copyfile(APP / name, scratch / name)
    code = fasm_source(compile_c(scratch / 'midamp.c', args.clang),
                       'midamp', 'midamp_bss', read_only_tables=True)
    (APP / 'core.inc').write_text(code.replace('\nend virtual\n', '\nmidamp_bss_end = $\nend virtual\n'))
