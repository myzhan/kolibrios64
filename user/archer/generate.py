"""Regenerate the checked-in x64 archer from freestanding C."""
from pathlib import Path
import shutil
import sys
import tempfile

app = Path(__file__).resolve().parent
sys.path.insert(0, str(app.parents[1] / 'tools'))
from native_fasm import compile_c, fasm_source

with tempfile.TemporaryDirectory() as temp:
    source = Path(shutil.copy(app / 'archer.c', temp))
    assembly = compile_c(source, sys.argv[1] if len(sys.argv) > 1 else 'clang',
                         extra_flags=('-Wall', '-Wextra', '-Werror'))
    (app / 'archer.inc').write_text(fasm_source(assembly, 'archer', 'archer_bss', read_only_tables=True))
