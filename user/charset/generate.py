"""Import the original charset.asm tables and prepare the native command."""
import argparse
import os
from pathlib import Path
import shutil
import sys
import tempfile

here = Path(__file__).resolve().parent
sys.path.insert(0, str(here.parents[1] / 'tools'))
from native_fasm import compile_c, fasm_source

parser = argparse.ArgumentParser(description=__doc__)
parser.add_argument('--source', type=Path, default=here.parents[2] /
                    'kolibrios/programs/develop/libraries/charset/charset.asm')
args = parser.parse_args()
source = args.source.read_text(encoding='ascii')
tables = source[source.index('d2w\t'):source.index("section '.data'")]
(here / 'tables.inc').write_text(
    '; From programs/develop/libraries/charset/charset.asm, Alexander Bogomaz.\n'
    + '\n'.join(line.rstrip() for line in tables.splitlines()).rstrip() + '\n')
with tempfile.TemporaryDirectory() as tmp:
    src = Path(shutil.copy(here / 'charset.c', tmp))
    assembly = compile_c(src, os.getenv('CLANG', 'clang'),
                         extra_flags=('-I',str(here),'-I',str(here.parent/'common')))
    (here / 'charset.inc').write_text(fasm_source(assembly, 'chars', 'tool_bss'))
