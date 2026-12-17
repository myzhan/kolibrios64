#!/usr/bin/env python3
"""Regenerate Files, CopyR and UnImg native x86-64 sources."""
import argparse
from tempfile import TemporaryDirectory
from pathlib import Path
from native_fasm import compile_c, fasm_source

parser = argparse.ArgumentParser(description=__doc__)
parser.add_argument('--clang', default='clang')
args = parser.parse_args()
for name in ('copyr','unimg','files'):
    app = Path(__file__).resolve().parents[1]/'user'/name
    with TemporaryDirectory() as tmp:
        src = Path(tmp)/(name+'.c')
        src.write_bytes((app/src.name).read_bytes())
        code = compile_c(src, args.clang, extra_flags=('-I'+str(app),))
    asm = fasm_source(code, 'demo', 'demo_bss', initialized_data=True)
    (app/'core.inc').write_text(asm.replace('end virtual\n', 'assert $ <= 0x1007fc000\nend virtual\n'))
