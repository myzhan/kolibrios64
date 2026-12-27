"""Translate the shared INFINITY mixer to native fasm2."""
import argparse
from pathlib import Path
import shutil
import sys
import tempfile

here = Path(__file__).resolve().parent
root = here.parents[1]
sys.path.insert(0, str(root / 'tools'))
from native_fasm import compile_c, fasm_source

if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--clang', default='clang')
    parser.add_argument('--check', action='store_true')
    args = parser.parse_args()
    with tempfile.TemporaryDirectory() as tmp:
        source = Path(tmp) / 'infinity.c'
        shutil.copyfile(here / source.name, source)
        shutil.copyfile(root / 'user/ktcc/include/sound.h', source.with_name('sound.h'))
        assembly = compile_c(source, args.clang, extra_flags=('-Wall', '-Werror'))
        output = fasm_source(assembly, 'infinity', 'driver_bss')
        target = here / 'infinity.inc'
        if args.check:
            if output != target.read_text():
                raise SystemExit(f'{target} differs from generated output')
        else:
            target.write_text(output)
