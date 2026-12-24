"""Translate the original game and K64 runtime as one native compilation unit."""
import os
from pathlib import Path
import re
import sys
import tempfile

here = Path(__file__).resolve().parent
sys.path.insert(0, str(here.parents[1] / 'tools'))
from native_fasm import compile_c, fasm_source

with tempfile.TemporaryDirectory() as tmp:
    source = Path(tmp) / 'sstartrek.c'
    source.write_bytes((here / source.name).read_bytes())
    assembly = compile_c(source, os.environ.get('CLANG', 'clang'),
                         extra_flags=('-I', str(here), '-Wall', '-Werror', '-fwrapv'))
    code = fasm_source(assembly, 'sst', 'tool_bss', initialized_data=True)
    # The game has globals such as "a", "d", "line" and "pause". Prefix
    # definitions and references together to avoid assembler keyword collisions.
    labels = re.findall(r'^([a-zA-Z_]\w*)(?=:)|^ +([a-zA-Z_]\w*) = sst_rw', code, re.M)
    names = [left or right for left, right in labels if not (left or right).startswith('sst_')]
    symbol = re.compile(r'\b(?:' + '|'.join(names) + r')\b')
    def rename(line):
        # "ja" is also a branch opcode. Never prefix an instruction mnemonic.
        part = len(line) - len(line.lstrip())
        if part and ' = ' not in line:
            part += len(line.strip().split()[0])
        return line[:part] + symbol.sub(lambda m: 'game_' + m[0], line[part:])
    code = ''.join(rename(line) for line in code.splitlines(keepends=True))
    (here / 'core.inc').write_text(code)
