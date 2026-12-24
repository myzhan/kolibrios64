#!/usr/bin/env python3
"""Host checks for the native KolibriN10 theme installer."""
from pathlib import Path
root=Path(__file__).parent
src=(root/'nextinst.cmm').read_text(); core=(root/'core.inc').read_text()
for token in ('/SYS/@ICON','/SYS/@DOCKY','/SYS/MEDIA/KIV','TASKBAR','WALLPAPER'):
    assert token in src
assert 'cmm_file_op(0,(addr)"/SETTINGS/APP_PLUS.INI"' in src
assert 'cmm_file_op(0,(addr)"/SYS/SETTINGS/DOCKY.INI"' in src
assert 'cmm_ini.ini_set_int(TASKBAR,"Flags","Attachment",0)' in src
assert 'taskbar[1]|=2;' in src
assert 'restart("/SYS/@ICON","ini")' in src
assert 'restart("/SYS/@DOCKY","")' in src
assert 'restart("/SYS/MEDIA/KIV"' in src
assert 'cmm_entry:' in core
print('PASS: KolibriN10 installer native source and generated entry')
