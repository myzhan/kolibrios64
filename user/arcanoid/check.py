#!/usr/bin/env python3
"""Static host check for the native Arkanoid core."""
from pathlib import Path
root=Path(__file__).parent
src=(root/'arcanoid.cmm').read_text()
core=(root/'core.inc').read_text()
for token in ('void step()', 'map[ROWS*COLS]', 'WaitEventTimeout(1)', 'GetKeyScancode'):
    assert token in src
assert 'cmm_entry:' in core
print('PASS: Arkanoid native source and generated entry')
