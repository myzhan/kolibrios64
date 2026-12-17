"""Regenerate the C example for the native x86-64 service ABI."""
import argparse
from pathlib import Path
import shutil
import sys
import tempfile

HERE = Path(__file__).resolve().parent
sys.path.insert(0, str(HERE.parents[1] / 'tools'))
from native_fasm import compile_c, fasm_source

if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--clang', default='clang')
    with tempfile.TemporaryDirectory() as temp:
        source = Path(temp) / 'c_drv.c'
        shutil.copyfile(HERE / source.name, source)
        text = compile_c(source, parser.parse_args().clang)
        (HERE / 'c_drv.inc').write_text(fasm_source(text, 'c_drv', 'driver_bss'))
