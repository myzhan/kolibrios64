#!/usr/bin/env python3
"""Check the static source, generated call edges and bundled deal."""
from pathlib import Path
import re

here=Path(__file__).resolve().parent
core=(here/'core.inc').read_text()
entry=(here/'solitaire.asm').read_text()
assert "include 'core.inc'" in entry and 'call solitaire_main' in entry
assert "file 'upstream/solitaire.txt'" in entry and 'solitaire_main:' in core
for name in ('create','create_toplist','create_boardlists','create_foundlists',
             'addcardtolist','TopToFoundation','TopToBoard','BoardToBoard','BoardToFoundation'):
    symbol='_ZN4List'+str(len(name))+name+'E'
    assert re.search(r'^'+symbol+r'\w+:',core,re.M),name
    assert re.search(r'\b(?:call|jmp) '+symbol,core),name

groups=(here/'upstream/solitaire.txt').read_text().strip().split('******')
assert len(groups)==8
deck=set()
for index,group in enumerate(groups):
    lines=group.strip().splitlines()
    assert len(lines)==(index or 24)
    for i,record in enumerate(lines):
        color,suit,value,state=record.split()
        assert color==('R' if suit in ('H','D') else 'B')
        assert state==('Up' if not index or i==len(lines)-1 else 'Down')
        deck.add((suit,value))
assert deck=={(s,v) for s in 'SHDC' for v in 'A 2 3 4 5 6 7 8 9 10 J Q K'.split()}
print('PASS Solitaire C++ deal, 52 unique original cards and linked-list move calls')
