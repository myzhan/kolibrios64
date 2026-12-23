"""Build the native NNP library and points demo. --import-assets needs upstream KolibriOS and Pillow."""
import argparse
import os
from pathlib import Path
import re
import shutil
import sys
import tempfile

here = Path(__file__).resolve().parent
sys.path.insert(0, str(here.parents[1] / 'tools'))
from native_fasm import compile_c, fasm_source


def import_assets(source):
    from PIL import Image

    toolbar = Image.open(source/'examples/toolbar.png').convert('RGB')
    assert toolbar.size == (16,80)
    (here/'toolbar.raw').write_bytes(toolbar.tobytes('raw','BGRX'))


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--import-assets', action='store_true')
    args = parser.parse_args()
    if args.import_assets:
        import_assets(here.parents[2] / 'kolibrios/programs/develop/libraries/nnp')
    with tempfile.TemporaryDirectory() as tmp:
        for name in ('library', 'points'):
            source = Path(shutil.copy(here/(name+'.c'), tmp))
            assembly = compile_c(source, os.getenv('CLANG','clang'),
                                 extra_flags=('-I',str(here),'-I',str(here.parent/'common')))
            if name=='library':
                if '.bss' in assembly or re.search(r'\.quad\s+[.A-Za-z_]',assembly):
                    raise ValueError('NNP library must be position-independent and read-only')
                code = fasm_source(assembly,'pointslib','0').split('virtual at 0')[0]
                (here/'library.inc').write_text(code)
            else:
                (here/'core.inc').write_text(fasm_source(assembly,'points','points_bss',read_only_tables=True))
