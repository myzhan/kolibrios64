#!/usr/bin/env python3
from pathlib import Path
root=Path(__file__).parent
src=(root/'jumpbump.cmm').read_text(); core=(root/'core.inc').read_text()
for token in ('void step()', 'restart()', 'WaitEventTimeout(1)', 'GetKeyScancode'):
    assert token in src
assert 'cmm_entry:' in core and (root/'README.md').exists()
print('PASS: JumpBump native source, README and generated entry')
