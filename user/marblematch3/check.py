#!/usr/bin/env python3
from pathlib import Path
root=Path(__file__).parent
src=(root/'marblematch3.cmm').read_text(); core=(root/'core.inc').read_text()
for token in ('clear_matches()', 'swap_sel', 'seed_board', 'GetKeyScancode'):
    assert token in src
assert 'cmm_entry:' in core
print('PASS: Marble Match 3 native source and generated entry')
