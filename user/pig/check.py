#!/usr/bin/env python3
from pathlib import Path
root=Path(__file__).parent
src=(root/'pig.cmm').read_text(); core=(root/'core.inc').read_text()
for token in ('void step()', 'reset_game()', 'WaitEventTimeout(1)', 'GetKeyScancode'):
    assert token in src
assert 'cmm_entry:' in core
assert (root/'README.md').exists()
print('PASS: Pig native source, README and generated entry')
