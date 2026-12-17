#!/usr/bin/env python3
"""Generate the native Kolibri Graphical Benchmark assembly."""
import argparse
from pathlib import Path
import shutil
import tempfile
from native_fasm import compile_c, fasm_source

parser = argparse.ArgumentParser(description=__doc__)
parser.add_argument('--clang', default='clang')
args = parser.parse_args()
app = Path(__file__).resolve().parents[1] / 'user/mgb'
with tempfile.TemporaryDirectory() as work:
    source = Path(shutil.copy(app/'mgb.c', work))
    assembly = compile_c(source, args.clang, extra_flags=('-fvisibility=hidden',))
    code = fasm_source(assembly, 'mgb', 'mgb_bss', read_only_tables=True)
    (app/'core.inc').write_text(code.replace('end virtual\n','assert $ <= 0x1007fc000\nend virtual\n'))
