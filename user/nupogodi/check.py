#!/usr/bin/env python3
from pathlib import Path
root=Path(__file__).parent
src=(root/'nupogodi.cmm').read_text(); core=(root/'core.inc').read_text()
for token in ('void step()', 'new_egg()', 'WaitEventTimeout(1)', 'GetKeyScancode', 'WriteText(220,30,0x80,0x203040,\"Score\")', 'itoa(score)'):
    assert token in src
assert 'cmm_entry:' in core
print('PASS: Nu Pogodi native source and generated entry')
