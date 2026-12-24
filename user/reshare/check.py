#!/usr/bin/env python3
"""Host checks for the native shared-resource publisher."""
from pathlib import Path

root = Path(__file__).parent
src = (root / "reshare.cmm").read_text()
asm = (root / "reshare.asm").read_text()
core = (root / "core.inc").read_text()

assert "ICONS32_COUNT 131" in src
assert "ICONS18_COUNT 75" in src
assert "actual!=(dword)bytes" in src
assert "memclose(base)" in src
assert "actual==sizeof(metadata)" in src
assert "include 'core.inc'" in asm
assert "cmm_entry:" in core
print("PASS: Reshare region sizes, readiness metadata and native entry checks")
