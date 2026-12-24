#!/usr/bin/env python3
from pathlib import Path
root=Path(__file__).parent
src=(root/'knight.cmm').read_text(); core=(root/'core.inc').read_text()
for token in ('legal(int x,int y)', 'move_knight', 'seen[64]', 'GetKeyScancode'):
    assert token in src
assert 'move_knight(-2,-1)' in src and 'move_knight(1,-2)' in src
assert 'cmm_entry:' in core and (root/'README.md').exists()
print('PASS: Knight native source, README and generated entry')
