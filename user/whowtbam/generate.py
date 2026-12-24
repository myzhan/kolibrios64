"""Encode the original labels for the CP866 bitmap font and build the C++ core."""
from pathlib import Path
import re
import sys
import tempfile

here = Path(__file__).resolve().parent
sys.path.insert(0,str(here.parents[1]/'tools'))
from native_fasm import compile_c, fasm_source

with tempfile.TemporaryDirectory() as tmp:
    src=Path(tmp)/'quiz.cpp'
    code=(here/src.name).read_text()
    def literal(match):
        return '"'+''.join('\\%03o'%b for b in match[1].encode('cp866'))+'"'
    src.write_text(re.sub(r'CP\("([^"]*)"\)',literal,code))
    asm=compile_c(src,'clang',extra_flags=('-Wall','-Werror'))
    result=fasm_source(asm,'quiz','app_data',read_only_tables=True)
    (here/'core.inc').write_text(result.replace('end virtual','assert $ <= 0x1007ef000\nend virtual'))
