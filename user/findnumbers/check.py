#!/usr/bin/env python3
from pathlib import Path
root=Path(__file__).parent
src=(root/'findnumbers.cmm').read_text(); core=(root/'core.inc').read_text()
for token in ('new_game()', 'DefineHiddenButton', 'GetButtonID', 'values[81]'):
    assert token in src
assert 'id>=500 && id<581' in src
assert 'cmm_entry:' in core and (root/'README.md').exists()
print('PASS: FindNumbers native source, README and generated entry')
