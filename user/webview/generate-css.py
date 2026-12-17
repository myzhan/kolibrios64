"""Regenerate WebView CSS expression code."""
import os
from pathlib import Path
import shutil
import sys
import tempfile

here = Path(__file__).resolve().parent
sys.path.insert(0, str(here.parents[1] / 'tools'))
from native_fasm import compile_c, fasm_source

for name,prefix in [('css-values','wvc'), ('css-selectors','wvs'), ('css-background','wvb'), ('css-flex','wvf')]:
    with tempfile.TemporaryDirectory() as tmp:
        source = Path(shutil.copy(here / (name+'.c'), tmp))
        if name == "css-flex":
            shutil.copy(here / "css-grid.h", tmp)
            shutil.copy(here / "css-position.h", tmp)
        assembly = compile_c(source, os.getenv('CLANG','clang'), extra_flags=('-mno-sse','-mno-sse2'))
        (here / (name+'.inc')).write_text(fasm_source(assembly,prefix,'0'))
