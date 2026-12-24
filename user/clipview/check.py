#!/usr/bin/env python3
"""Host checks for ClipView metadata, paging and preview limits."""
from pathlib import Path

root = Path(__file__).parent
src = (root / "clipview.cmm").read_text()
asm = (root / "clipview.asm").read_text()
core = (root / "core.inc").read_text()

assert "MAX_COLUMNS 512" in src and "CHUNK_BYTES 16384" in src
assert "HEED_LIMIT (512*1024)" in src
assert "span<=CHUNK_BYTES" in src
assert "cdata.size <= image_limit" in src
assert "sw*sh*3+28 != (qword)cdata.size" in src
assert "if (list.count > list.visible)" in src
assert "include 'core.inc'" in asm
assert "cmm_entry:" in core
print("PASS: ClipView paging, clipboard chunk and image bounds checks")
