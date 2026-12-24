#!/usr/bin/env python3
from pathlib import Path
root=Path(__file__).parent
src=(root/'solitaire.cmm').read_text(); core=(root/'core.inc').read_text()
for token in ('restart()', 'move_card()', 'tableau[7][13]', 'stock[52]', 'stock_suit[52]', 'waste[52]', 'faceup[7][13]', 'GetKeyScancode'):
    assert token in src
assert 'faceup[p][counts[p]-1]' in src
assert 'held_source==-2&&waste_count' in src
assert 'cmm_entry:' in core and (root/'README.md').exists()
print('PASS: Solitaire native source, README and generated entry')
