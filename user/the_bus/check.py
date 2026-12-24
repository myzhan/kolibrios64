#!/usr/bin/env python3
"""Host checks for the native The Bus game."""
from pathlib import Path

root = Path(__file__).parent
src = (root / 'the_bus.cmm').read_text()
asm = (root / 'the_bus.asm').read_text()
core = (root / 'core.inc').read_text()

assert '#define WIN_X 516' in src and '#define WIN_Y 382' in src
assert 'static const int don_h_mas[8]' in src
assert 'don_x=random_below_n(2);' in src
assert 'int type=random_below_n(7);' in src
assert 'if (don_x==bus_x && don_y+don_h>bus_y && don_y<bus_y+don_h)' in src
assert 'lifes--;' in src and 'if (!lifes)' in src
assert 'if (score%15==0)' in src and 'level++;' in src
assert 'SCAN_CODE_LEFT' in src and 'SCAN_CODE_RIGHT' in src
assert 'SCAN_CODE_SPACE' in src and 'SCAN_CODE_KEY_P' in src
assert 'if (key==SCAN_CODE_ESC) SetScreen(SCR_MENU_MAIN);' in src
assert 'case evButton: ExitProcess();' in src
assert "include 'core.inc'" in asm and 'png_decode_raster' in asm
for name in ('menu.png','road.png','objects.png'):
    assert (root / name).exists(), name
assert 'cmm_entry:' in core
print('PASS: The Bus native source and generated entry')
