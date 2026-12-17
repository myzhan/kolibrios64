"""Compile the NETWORK library and its nslookup sample."""
from pathlib import Path
import os
import shutil
import sys
import tempfile

here = Path(__file__).resolve().parent
sys.path.insert(0, str(here.parents[1] / 'tools'))
from native_fasm import compile_c, fasm_source

with tempfile.TemporaryDirectory() as tmp:
    for name, base in [('network', 'image_end'), ('lookup', 'tool_bss')]:
        directory = here
        source = Path(shutil.copy(directory / (name + '.c'), tmp))
        assembly = compile_c(source, os.getenv('CLANG', 'clang'),
                             extra_flags=('-I', str(here), '-I', str(here.parent/'common')))
        if name == 'network' and '.quad' in assembly:
            raise ValueError('NETWORK must remain position independent')
        code = fasm_source(assembly, 'net', base)
        limit = 4096 if name == 'network' else 65536
        code = code.replace('end virtual', f'assert $ - {base} <= {limit}\nend virtual')
        (directory / (name+'.inc')).write_text(code)
