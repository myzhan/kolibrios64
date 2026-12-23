"""Build native TrueType library and viewer from the checked-in sources."""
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
    fonts = source/'data/common/fonts'
    for font in ('DroidSansMono.ttf','IstokWeb.ttf'):
        shutil.copyfile(fonts/font,here/font)
    for src,dst in [('Google Android License.txt','Droid-LICENSE.txt'),
                    ('Istok SIL OFL Font License 1.1.txt','Istok-OFL.txt'),
                    ('../../../programs/develop/libraries/truetype/stb_truetype.h','stb_truetype.h')]:
        text=(fonts/src).read_text()
        (here/dst).write_text('\n'.join(line.rstrip() for line in text.rstrip().splitlines())+'\n')


if __name__ == '__main__':
    parser=argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--import-assets',action='store_true')
    args=parser.parse_args()
    if args.import_assets:
        import_assets(here.parents[2]/'kolibrios')
    with tempfile.TemporaryDirectory() as tmp:
        for name in ('library','viewer'):
            source=Path(shutil.copy(here/(name+'.c'),tmp))
            assembly=compile_c(source,os.getenv('CLANG','clang'),
                               extra_flags=('-I',str(here),'-I',str(here.parent/'ktcc/include'),
                                            '-fwrapv','-fno-strict-aliasing'))
            if name=='library':
                if '.bss' in assembly or re.search(r'\.quad\s+[.A-Za-z_]',assembly):
                    raise ValueError('TrueType library must be position-independent and read-only')
                code=fasm_source(assembly,'ttlib','0').split('virtual at 0')[0]
                (here/'library.inc').write_text(code)
            else:
                (here/'core.inc').write_text(fasm_source(assembly,'ttview','viewer_bss'))
