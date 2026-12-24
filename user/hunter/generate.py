"""Build Hunter's native core, optionally importing Trans's original sprites."""
from pathlib import Path
import re
import struct
import sys
import tempfile

here = Path(__file__).resolve().parent
sys.path.insert(0,str(here.parents[1]/'tools'))
from native_fasm import compile_c, fasm_source

if '--import' in sys.argv:
    source = here.parents[2]/'kolibrios/programs/games/hunter/inc'
    images = bytearray()
    offsets = []
    for path in sorted(source.glob('*.inc')):
        if path.stem in ('numbers','minus','plus','star'):
            continue
        header, body = path.read_text('cp866').split('\n',1)
        w,h = map(int,re.findall(r'\d+',header))
        pixels = bytes(int(c,16) for c in re.findall(r'0x([0-9a-fA-F]{1,2})',body))
        assert len(pixels)==3*w*h, (path,len(pixels),w,h)
        offsets.append(f'    IMG_{path.stem}={len(images)},')
        images += struct.pack('<HH',w,h)+pixels
    (here/'sprites.dat').write_bytes(images)
    (here/'sprites.h').write_text('enum {\n'+'\n'.join(offsets)+'\n};\n')
with tempfile.TemporaryDirectory() as tmp:
    src=Path(tmp)/'hunter.c'
    src.write_bytes((here/src.name).read_bytes())
    asm=compile_c(src,'clang',extra_flags=('-I'+str(here),'-Wall','-Werror'))
    code=fasm_source(asm,'hunter','app_data')
    (here/'core.inc').write_text(code.replace('end virtual','assert $ <= 0x1007ef000\nend virtual'))
