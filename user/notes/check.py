#!/usr/bin/env python3
"""Host checks for Notes file loading and native entry generation."""
from pathlib import Path

root = Path(__file__).parent
engine = (root / "engine.cmm").read_text()
src = (root / "notes.cmm").read_text()
asm = (root / "notes.asm").read_text()
core = (root / "core.inc").read_text()

assert "if (size == -3 || size == 0)" in engine
assert "if (size < 0)" in engine
assert "locked=true" in engine
assert "MAX_LINE_CHARS 128" in src
assert "load_bounded" in engine
assert "include 'core.inc'" in asm
assert "cmm_entry:" in core
print("PASS: Notes missing-file, I/O-error and native entry checks")
