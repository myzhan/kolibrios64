#!/usr/bin/env python3
"""Host-side invariants for the native Ataka game core."""

from pathlib import Path


ROOT = Path(__file__).resolve().parent
SOURCE = (ROOT / "attack.cmm").read_text()


def check() -> None:
    required = (
        'int running=0, health=24, level_delay=10, tick=0, shield=4;',
        'int bullet_pos[4]={1,2,3,4};',
        'int bullet_side[4]={1,2,3,4};',
        'if (health>=297)',
        'if (health<=0) running=0;',
        'if (key==1) ExitProcess();',
        'if (key==49 || key==78 || key==110) reset_game();',
    )
    for fragment in required:
        assert fragment in SOURCE, fragment
    assert 'DrawBar(0,0,W,H' in SOURCE
    assert 'if (health_bar>W) health_bar=W;' in SOURCE
    assert (ROOT / 'core.inc').stat().st_size > 4096


if __name__ == '__main__':
    check()
    print('attack host invariants: ok')
