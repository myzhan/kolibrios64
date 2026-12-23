"""Rebuild native x64 includes from the clipboard sources."""
from pathlib import Path
import shutil
import sys
import tempfile

app = Path(__file__).resolve().parent
sys.path.insert(0, str(app.parents[1] / 'tools'))
from native_fasm import compile_c, fasm_source

for name in ('daemon', 'client', 'cliptest', 'test2'):
    with tempfile.TemporaryDirectory() as temp:
        source = Path(shutil.copy(app / (name+'.c'), temp))
        assembly = compile_c(source, sys.argv[1] if len(sys.argv)>1 else 'clang',
                             extra_flags=('-I', str(app), '-Wall', '-Wextra', '-Werror'))
        (app / (name+'.inc')).write_text(fasm_source(assembly, name, name+'_bss', read_only_tables=True))
