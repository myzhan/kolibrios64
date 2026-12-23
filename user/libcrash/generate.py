import os, shutil, sys, tempfile
from pathlib import Path
here=Path(__file__).resolve().parent
sys.path.insert(0,str(here.parents[1]/'tools'))
from native_fasm import compile_c, fasm_source
with tempfile.TemporaryDirectory() as tmp:
    src=Path(shutil.copy(here/'library.c',tmp))
    asm=compile_c(src,os.getenv('CLANG','clang'))
    code=fasm_source(asm,'crash','image_end',read_only_tables=True)
    (here/'library.inc').write_text(code)
