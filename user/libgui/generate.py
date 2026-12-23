"""Regenerate the libGUI module and its smoke client."""
import argparse
from pathlib import Path
import sys
import tempfile
import shutil

here = Path(__file__).resolve().parent
sys.path.insert(0, str(here.parents[1] / 'tools'))
from native_fasm import app_imports, compile_c, fasm_source

parser = argparse.ArgumentParser(description=__doc__)
parser.add_argument('--clang', default='clang')
parser.add_argument('--check', action='store_true')
args = parser.parse_args()
outputs = {}
with tempfile.TemporaryDirectory() as tmp:
    for target, prefix, address in [('library', 'gui', 'image_end'), ('demo', 'bcc', 'bcc_bss')]:
        src = Path(shutil.copy(here / (target+'.c'), tmp))
        asm = compile_c(src, args.clang, extra_flags=('-I',str(here),'-Wall','-Werror'))
        outputs[target+'.inc'] = fasm_source(asm, prefix, address, initialized_data=target=='demo')
outputs['imports.inc'] = app_imports([('LIBGUI', ' '.join(
    line.split()[1].split('-')[0] for line in (here/'library.asm').read_text().splitlines()
    if '-base,n_' in line))])
for filename, data in outputs.items():
    if args.check:
        if (here/filename).read_text() != data:
            raise SystemExit('Please regenerate '+filename)
    else:
        (here/filename).write_text(data)
