#!/usr/bin/env python3
"""Host checks for native downloader argument and destination handling."""
from pathlib import Path

root = Path(__file__).parent
src = (root / "dl.cmm").read_text()
storage = (root / "storage.cmm").read_text()
asm = (root / "dl.asm").read_text()
core = (root / "core.inc").read_text()

assert "n==sizeof(url)-1" in src
assert "path_pointer[n]" in src
assert "InvisibleTimedOut()" in storage
assert "attempt<=65535" in storage
assert "DL_COMMIT_AS" in storage
assert "include 'core.inc'" in asm
assert "cmm_entry:" in core
print("PASS: DL argument, destination collision and native entry checks")
