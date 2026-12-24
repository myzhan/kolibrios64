#!/usr/bin/env python3
"""Host checks for the native recursive Search application."""
from pathlib import Path

root = Path(__file__).parent
src = (root / "search.cmm").read_text()
asm = (root / "search.asm").read_text()
core = (root / "core.inc").read_text()

assert "PATH_SIZE 4096" in src
assert "FOLDER_LIMIT 4096" in src and "RESULT_LIMIT 512" in src
assert "length>65536-16" in src
assert "if (fd < 0) return 0;" in src
assert "publish(match_count,index+1)" in src
assert "publish(cancelled,1)" in src
assert "EnableWindowResize(370,226)" in src
assert "include 'core.inc'" in asm
assert "cmm_entry:" in core
print("PASS: Search path, result, cancellation and native entry checks")
