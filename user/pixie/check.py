#!/usr/bin/env python3
"""Host checks for the native Pixie audio browser."""
from pathlib import Path
root=Path(__file__).parent
src=(root/'pixie.cmm').read_text(); files=(root/'get_files_list.cmm').read_text(); core=(root/'core.inc').read_text()
assert 'enum { PATH = 4096, NAME_BYTES = 984 }' in src
assert 'word files_mas[CAPACITY]' in src
assert 'IF (size>=NAME_BYTES) return 0;' in files
assert 'IF (list.count == slots)' in files
assert 'WHILE (list.count < CAPACITY)' in files
assert 'supported(name)' in files
assert 'cmm_entry:' in core
print('PASS: Pixie native source and generated entry')
