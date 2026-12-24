#!/usr/bin/env python3
"""Host checks for Liza EML/MIME parsing and native limits."""
from pathlib import Path

root = Path(__file__).parent
main = (root / "liza.cmm").read_text()
mail = (root / "mail.cmm").read_text()
asm = (root / "liza.asm").read_text()
core = (root / "core.inc").read_text()

assert "MAX_MAIL=2048" in main and "MAX_BYTES=2097152" in main
assert "info.size>=MAX_BYTES" in main
assert "used+1 < cap" in mail
assert "depth >= 4" in mail
assert "count <= 70" in mail
assert "include 'core.inc'" in asm
assert "cmm_entry:" in core
print("PASS: Liza EML size, MIME depth and native entry checks")
