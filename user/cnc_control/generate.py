"""Regenerate the native CNC Control code and original IgorA toolbar."""
from pathlib import Path
import sys
import tempfile
from PIL import Image

here = Path(__file__).resolve().parent
sys.path.insert(0,str(here.parents[1]/'tools'))
from native_fasm import compile_c, fasm_source

with Image.open(here/'original-toolbar.png') as image:
    assert image.size==(16,80)
    (here/'toolbar.raw').write_bytes(image.convert('RGB').tobytes('raw','BGRX'))
with tempfile.TemporaryDirectory() as temp:
    src=Path(temp)/'cnc_control.c'
    src.write_bytes((here/src.name).read_bytes())
    asm=compile_c(src,'clang',extra_flags=('-I'+str(here),'-Wall','-Werror'))
    code=fasm_source(asm,'control','app_data')
    (here/'core.inc').write_text(code.replace('end virtual','assert $ <= 0x1007ef000\nend virtual'))
