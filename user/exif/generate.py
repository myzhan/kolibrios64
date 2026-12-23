"""Build the native EXIF library and viewer. --import-assets needs upstream KolibriOS and Pillow."""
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

    groups = ['gr_0', 'gr_8769', 'gr_a005', 'gr_8825', 'gr_927c_Ni', 'gr_927c_Pa', 'gr_927c_Ca', 'gr_927c_Sa']
    library = (source/'exif.asm').read_text(encoding='cp866')
    names = bytearray()
    for index, group in enumerate(groups):
        block = library.split(group+':')[1].split('\ndd 0')[0]
        records = re.findall(r"^db\s+0x(..),0x(..),'([^']+)',0", block, re.M)
        assert records and len(records) == block.count('db ')
        for hi, lo, name in records:
            names.extend((index, int(hi,16), int(lo,16)))
            names.extend(name.encode('cp866') + b'\0')
    (here/'tags.raw').write_bytes(names + b'\xff')
    toolbar = Image.open(source/'examples/toolbar.png').convert('RGB')
    assert toolbar.size == (16,112)
    (here/'toolbar.raw').write_bytes(toolbar.tobytes('raw','BGRX'))


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--import-assets', action='store_true')
    args = parser.parse_args()
    if args.import_assets:
        import_assets(here.parents[2] / 'kolibrios/programs/develop/libraries/exif')
    with tempfile.TemporaryDirectory() as tmp:
        for name in ('library', 'exif'):
            source = Path(shutil.copy(here/(name+'.c'), tmp))
            assembly = compile_c(source, os.getenv('CLANG','clang'),
                                 extra_flags=('-I',str(here),'-I',str(here.parent/'common')))
            if name=='library':
                if '.bss' in assembly or re.search(r'\.quad\s+[.A-Za-z_]',assembly):
                    raise ValueError('EXIF library must be position-independent and read-only')
                code = fasm_source(assembly,'exiflib','0').split('virtual at 0')[0]
                (here/'library.inc').write_text(code)
            else:
                (here/'core.inc').write_text(fasm_source(assembly,'exif','exif_bss',read_only_tables=True))
