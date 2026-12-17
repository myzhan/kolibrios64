"""Compile the native WWORD library and its command line client."""
import os
from pathlib import Path
import shutil
import sys
import tempfile

here = Path(__file__).resolve().parent
sys.path.insert(0, str(here.parents[1] / 'tools'))
from native_fasm import compile_c, fasm_source

with tempfile.TemporaryDirectory() as tmp:
    # CP866 is the original wword output. Compressed Word text can also
    # carry Cyrillic or Western Windows characters instead of UTF-16LE.
    with (Path(tmp) / 'codecs.h').open('w') as f:
        for encoding in ('cp866', 'cp1251', 'cp1252'):
            table = [ord(bytes([i]).decode(encoding, errors='replace')) for i in range(128, 256)]
            f.write(f'static const unsigned short {encoding}[]={{'+','.join(map(str,table))+'};\n')
    clang = os.getenv('CLANG', 'clang')
    for name, dest in (('library', 'library'), ('doc2txt', 'core')):
        source = Path(shutil.copy(here / (name + '.c'), tmp))
        asm = compile_c(source, clang, extra_flags=('-I', str(here), '-I', str(here.parent / 'common')))
        if name == 'library':
            if '.quad' in asm or '.bss' in asm:
                raise ValueError('Expected read-only, position-independent code')
            code = fasm_source(asm, 'wword', '0').split('virtual at 0')[0]
        else:
            code = fasm_source(asm, 'cli', 'tool_bss')
        (here / (dest + '.inc')).write_text(code)
