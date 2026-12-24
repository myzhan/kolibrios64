#!/usr/bin/env python3
"""Host-side invariants for the native FindNumbers port."""
from pathlib import Path
import re
root = Path(__file__).parent
src = (root / 'numbers.cmm').read_text()
core = (root / 'core.inc').read_text()
assert 'box[81]' in src
assert 'BUTTON_NEW_GAME 582' in src
assert 'button-501' in src
assert 'find=10' in src and 'find++' in src
assert 'find==91' in src
assert 'random(i+1)' in src
assert 'cmm_entry:' in core
print('PASS: numbers native source and generated entry')
