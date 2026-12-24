#!/usr/bin/env python3
from pathlib import Path
root=Path(__file__).parent
src=(root/'use_mb.cmm').read_text(); core=(root/'core.inc').read_text()
for token in ('DefineHiddenButton', 'GetButtonID', 'message', 'WaitEvent'):
    assert token in src
assert 'cmm_entry:' in core and (root/'README.md').exists()
print('PASS: message box demo source, README and generated entry')
