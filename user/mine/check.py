#!/usr/bin/env python3
"""Static host checks for the native Minesweeper port."""
from pathlib import Path
root=Path(__file__).parent
src=(root/'mine.cmm').read_text(); core=(root/'core.inc').read_text()
for token in ('SLOTS (PITCH * 18)','stdmodes[]','set_mines','open_square','open_near_squares','RUNNING','LOST','WON','MINE','FLAG','sqclosed == 0'):
    assert token in src, token
assert 'matrix[] = {-33,-32,-31,-1,1,31,32,33}' in src
assert 'cmm_entry:' in core
print('PASS: native Minesweeper source and generated entry')
