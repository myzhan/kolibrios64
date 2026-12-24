"""Regenerate the HTTP deflate example."""
from pathlib import Path
import shutil
import sys
import tempfile

here = Path(__file__).resolve().parent
sys.path.insert(0, str(here.parents[1]/'tools'))
from native_fasm import compile_c, fasm_source, app_imports

with tempfile.TemporaryDirectory() as tmp:
    src = Path(shutil.copy(here/'download.c',tmp))
    asm = compile_c(src,'clang',extra_flags=('-Wall','-Werror','-I',str(here)))
    code = fasm_source(asm,'deflater','app_data')
    (here/'core.inc').write_text(code.replace('end virtual','assert $ <= 0x1007ef000\nend virtual'))
    (here/'imports.inc').write_text(app_imports([('HTTP','prepare start receive stop')], long_arguments=True))
