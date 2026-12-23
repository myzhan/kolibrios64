"""Generate the standalone decoder and native CLI from the KolibriOS sources."""
import argparse
import os
from pathlib import Path
import shutil
import sys
import tempfile

HERE = Path(__file__).resolve().parent
sys.path.insert(0, str(HERE.parents[1] / 'tools'))
from native_fasm import compile_c, fasm_source

parser = argparse.ArgumentParser(description=__doc__)
parser.add_argument('--source', type=Path, default=HERE.parents[2] / 'kolibrios')
parser.add_argument('--check', action='store_true')
args = parser.parse_args()
with tempfile.TemporaryDirectory() as tmp:
    root = Path(tmp)
    shutil.copytree(args.source / 'contrib/other/udcli/libudis86', root, dirs_exist_ok=True)
    for header in ('stdio', 'string', 'stdlib', 'assert', 'inttypes'):
        (root / (header+'.h')).touch()
    # Bound the original unbounded mkasm writes and size the hex string
    # for inp_sess, including malformed overlength instructions.
    for name, old, new in (
        ('syn.h', 'vsprintf(', 'render(sizeof u->insn_buffer - u->insn_fill, '),
        ('types.h', 'insn_hexcode[32]', 'insn_hexcode[129]'),
        ('types.h', 'insn_buffer[64]', 'insn_buffer[192]'),
        ('decode.c', 'sprintf( src_hex, "%02x", *src_ptr & 0xFF );',
         'hex_byte(src_hex, *src_ptr);'),
    ):
        file = root / name
        text = file.read_text()
        if text.count(old) != 1:
            raise ValueError(old)
        file.write_text(text.replace(old, new))
    source = Path(shutil.copy(HERE / 'udcli.c', tmp))
    asm = compile_c(source, os.environ.get('CLANG', 'clang'), extra_flags=(
        '-I.', '-fno-strict-aliasing', '-Wno-unused-value'))
    result = ('; libudis86, Copyright (c) 2002-2007 Vivek Mohan. See udcli.c.\n'
              + fasm_source(asm, 'udis', '0x100600000', read_only_tables=True))
    target = HERE / 'udcli.inc'
    if args.check:
        if target.read_text() != result:
            raise SystemExit('Regenerate user/udcli/udcli.inc')
    else:
        target.write_text(result)
