#!/usr/bin/env python3
"""Host checks for the native Appearance settings app."""
from pathlib import Path
root=Path(__file__).parent
src=(root/'appearance.cmm').read_text(); core=(root/'core.inc').read_text()
assert 'char filename_buf[31];' in src
assert 'dword extension=strrchr(filename,\'.\');' in src
assert 'IF (extension>0 && extension<31) filename_buf[extension]=0;' in src
assert 'strcpy(#suffix,name+dot);' in src
assert 'TAB_SKINS' in src and 'TAB_WALLPAPERS' in src and 'TAB_SCREENSAVERS' in src
assert 'cmm_entry:' in core
print('PASS: Appearance native source and generated entry')
