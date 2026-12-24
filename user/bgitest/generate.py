"""Compile the BGIFONT demo and its native Libs-Dev dependency."""
from pathlib import Path
import argparse
import os
import shutil
import sys
import tempfile

here = Path(__file__).resolve().parent
sys.path.insert(0, str(here.parents[1] / 'tools'))
from native_fasm import compile_c, fasm_source

parser = argparse.ArgumentParser(description=__doc__)
parser.add_argument('--app-only', action='store_true', help='leave the shared LIBGFX include untouched')
args = parser.parse_args()

with tempfile.TemporaryDirectory() as tmp:
    for name, base in [('libgfx', 'image_end'), ('bgitest', 'scratch')]:
        if args.app_only and name == 'libgfx':
            continue
        directory = here.parent / name
        source = Path(shutil.copy(directory / (name + '.c'), tmp))
        assembly = compile_c(source, os.getenv('CLANG', 'clang'),
                             extra_flags=('-I', str(here.parent / 'libgfx')))
        if name == 'libgfx' and '.quad' in assembly:
            raise ValueError('LIBGFX must remain position independent')
        code = fasm_source(assembly, 'bgi', base)
        limit = 0 if name == 'libgfx' else 65536
        code = code.replace('end virtual', f'assert $ - {base} <= {limit}\nend virtual')
        (directory / (name+'.inc')).write_text(code)
