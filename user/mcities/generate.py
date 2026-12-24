"""Rebuild K64 code and optionally import the upstream CP866 dictionary."""
from pathlib import Path
import re
import sys
import tempfile

here = Path(__file__).resolve().parent
sys.path.insert(0,str(here.parents[1]/'tools'))
from native_fasm import compile_c, fasm_source

if '--import' in sys.argv:
    source = here.parents[2]/'kolibrios/programs/games/mcities/base.h'
    names = re.findall(r'"([^"]*)"',source.read_text('cp866'))
    assert len(names)==10716 and all(names)
    (here/'cities.dat').write_bytes(b''.join(name.encode()+b'\0' for name in names))
with tempfile.TemporaryDirectory() as tmp:
    src = Path(tmp)/'mcities.c'
    src.write_bytes((here/src.name).read_bytes())
    code = compile_c(src,'clang',extra_flags=('-Wall','-Werror'))
    (here/'core.inc').write_text(fasm_source(code,'mcities','tool_bss'))
