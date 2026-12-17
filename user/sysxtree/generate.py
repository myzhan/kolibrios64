"""Regenerate the System X-Tree native FASM source."""
from pathlib import Path
import os
import shutil
import sys
import tempfile

here = Path(__file__).resolve().parent
sys.path.insert(0, str(here.parents[1] / 'tools'))
from native_fasm import compile_c, fasm_source

with tempfile.TemporaryDirectory() as tmp:
    source = Path(shutil.copy(here / 'sysxtree.c', tmp))
    asm = compile_c(source, os.getenv('CLANG', 'clang'), extra_flags=('-I', str(here.parent)))
    code = fasm_source(asm, 'xt', 'scratch')
    (here / 'sysxtree.inc').write_text(code.replace('end virtual', 'assert $ - scratch <= 65536\nend virtual'))

# Original getimgproc rectangles. Keep the packed BGR data in the build
# tree alongside the generated FASM so ordinary builds need no GIF decoder.
from PIL import Image

with Image.open(here / 'systr12.GIF') as source:
    rgb = source.convert('RGB')
    assert rgb.size == (350, 67)
    def tile(x, y, w, h):
        return rgb.crop((x, y, x+w, y+h)).tobytes('raw', 'BGR')
    icons = [tile(67+i*12, 16, 12, 9) for i in range(10)]
    tools = [tile(i*22, 0, 22, 16) for i in (0, 1, 3, 4, 5, 6, 7, 8, 12)]
    (here / 'xtree.bgr').write_bytes(b''.join(icons + tools + [tile(0, 16, 51, 51)]))
