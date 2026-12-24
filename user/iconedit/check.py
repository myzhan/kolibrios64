#!/usr/bin/env python3
"""Host checks for IconEdit image, selection and export limits."""
from pathlib import Path

root = Path(__file__).parent
src = (root / "iconedit.c").read_text()
tools = (root / "tools.cmm").read_text()
selection = (root / "selection.cmm").read_text()
asm = (root / "iconedit.asm").read_text()
core = (root / "core.inc").read_text()

assert "src->w<=256 && src->h<=256" in src
assert "width<=256 && height<=256" in src
assert "n<=9999" in src
assert "u>65535 || v>65535" in tools
assert "28+3UL*u*v!=(qword)n" in tools
assert "if (n>=0 && n<w*h" in tools
assert "include 'core.inc'" in asm
assert "cmm_entry:" in core
print("PASS: IconEdit image, clipboard and export bounds checks")
