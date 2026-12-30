#!/usr/bin/env python3
"""Host checks for the native Mouse Configuration utility."""
from pathlib import Path

root = Path(__file__).parent
src = (root / "mousecfg.cmm").read_text()
resident = (root / "resident.cmm").read_text()
asm = (root / "mousecfg.asm").read_text()
core = (root / "core.inc").read_text()

assert "enum { SPEED, ACCELERATION, DOUBLE_CLICK, EMULATION, MADMOUSE, COMMOUSE, SETTINGS };" in src
assert "check_order[] = { EMULATION, COMMOUSE, MADMOUSE };" in src
assert "#define INI_CAP 65536" in src
assert src.index('"/SYS/SETTINGS/SYSTEM.INI"') < src.index('"/SETTINGS/SYSTEM.INI"')
assert "load_bounded(ini_path,ini_data,INI_CAP)" in src
assert "IF (x<53 || x>=88" in src
assert "if (RefreshHelpers()<0)" in src
assert "request_close(pid)" in src
assert "PointerState pointer_owner" in resident
assert "include 'core.inc'" in asm
assert "cmm_entry:" in core
print("PASS: MouseCfg settings, helper lifecycle and native entry checks")
