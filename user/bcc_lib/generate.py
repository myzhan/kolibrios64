"""Compile the native KolibriOS.lib and C library examples."""
from pathlib import Path
import sys
import shutil
import tempfile

here = Path(__file__).resolve().parent
sys.path.insert(0, str(here.parents[1]/'tools'))
from native_fasm import compile_c, fasm_source

for app in ('kolibrios_lib', 'bcc_hello', 'binclock', 'menuet_clock'):
    with tempfile.TemporaryDirectory() as temp:
        menuet = app=='menuet_clock'
        src = Path(shutil.copy(here/('binclock.c' if menuet else app+'.c'),temp))
        flags = ('-Wall', '-Wextra', '-Werror') + (('-DMENUETLIBC',) if menuet else ())
        assembly = compile_c(src,sys.argv[1] if len(sys.argv)>1 else 'clang',extra_flags=flags)
        base = 'tool_bss' if app=='bcc_hello' else 'example_bss'
        (here/(app+'.inc')).write_text(fasm_source(assembly,app,base,read_only_tables=True))
