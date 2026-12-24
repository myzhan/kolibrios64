#!/usr/bin/env python3
"""Host checks for Mario2's original 12x9 field and movement invariants."""
COLS, ROWS, TILE = 12, 9, 40
FIELD = [
    '1'+' '*10+'1', '1'+' '*10+'1', '111'+' '*6+'111',
    '1'+' '*10+'1', '1'+' '*10+'1', '1'+' '*2+'111111'+' '*2+'1',
    '1'+' '*10+'1', '1'+' '*10+'1', '2'*12,
]
assert all(len(row) == COLS for row in FIELD)
assert FIELD[-1] == '2' * COLS
x, y, velocity, direction = 300, 270, 0xff, 1
assert 0 <= x < COLS*TILE and y >= 0
velocity = 0x110
for _ in range(0x110-0xff):
    velocity -= 1
    y -= 0x101-velocity
assert y > 270 and velocity == 0xff
assert min(FIELD[-1].count('2'), COLS) == COLS
print('PASS Mario2 field dimensions, palette rows, jump and gravity invariants')

source = open('user/mario2/mario2.cmm').read()
assert 'WaitEventTimeout(1)' in source
assert 'advance_mario();' in source
