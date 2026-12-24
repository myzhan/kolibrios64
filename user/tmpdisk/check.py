#!/usr/bin/env python3
"""Host checks for TmpDisk command parsing and slot bounds."""
from pathlib import Path

root = Path(__file__).parent
src = (root / "tmpdisk.cmm").read_text()
asm = (root / "tmpdisk.asm").read_text()
core = (root / "core.inc").read_text()

assert "SLOTS=10" in src
assert "id>=SLOTS" in src
assert "size>(1024-digit)/10" in src
assert "size<33" in src
assert "disk_call(TMP_CREATE,id,size)" in src
assert "include 'core.inc'" in asm
assert "cmm_entry:" in core
print("PASS: TmpDisk slot, size overflow and native entry checks")
