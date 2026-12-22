#!/usr/bin/env python3
"""Generate fasm2 code for the native dictionary and Marat speech player."""
import argparse
import runpy
from pathlib import Path
from tempfile import TemporaryDirectory
from native_fasm import compile_c, fasm_source

parser = argparse.ArgumentParser(description=__doc__)
parser.add_argument('--clang', default='clang')
args = parser.parse_args()
for name in ('dicty','speech'):
    app = Path(__file__).resolve().parents[1]/'user'/name
    if name=='dicty':
        code = runpy.run_path(str(app/'generate.py'))['generate'](args.clang)
        (app/'core.inc').write_text(code)
        continue
    with TemporaryDirectory() as directory:
        src = Path(directory)/(name+'.c')
        src.write_bytes((app/src.name).read_bytes())
        code = compile_c(src,args.clang,extra_flags=('-I'+str(app),))
        asm = fasm_source(code,name,name+'_bss',read_only_tables=True)
        (app/'core.inc').write_text(asm.replace('end virtual\n','assert $ <= 0x1007fc000\nend virtual\n'))
