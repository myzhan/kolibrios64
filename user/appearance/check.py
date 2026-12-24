#!/usr/bin/env python3
"""Static checks for the native Appearance settings app."""
from pathlib import Path
root=Path(__file__).parent
src=(root/'appearance.cmm').read_text(); core=(root/'core.inc').read_text()
for token in ('TAB_SKINS','TAB_WALLPAPERS','TAB_SCREENSAVERS','load_settings','ini_store','install_skin','pick_folder','commit()','saved()','key_event'):
    assert token in src, token
assert 'ROWS=16' in src and 'LIMIT=512' in src
assert 'cmm_entry:' in core
print('PASS: Appearance native source and generated entry')
