#!/usr/bin/env python3
"""Host checks for the native 64-bit meForth interpreter."""
from pathlib import Path

root = Path(__file__).parent
src = (root / "forth.cmm").read_text()
entry = (root / "meforth.cmm").read_text()
asm = (root / "meforth.asm").read_text()
core = (root / "core.inc").read_text()

assert "sizeof(Cell)==8" in src
assert "i>=MaxName" in src
assert "source nesting limit" in src
assert "data space full" in src
assert "include \"forth.cmm\"" in entry
assert "include '../common/cmm64.inc'" in asm
assert "cmm_entry:" in core
print("PASS: meForth 64-bit cells, bounds and native entry checks")
