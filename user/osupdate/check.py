#!/usr/bin/env python3
"""Host checks for the Ventoy image updater verification path."""
from pathlib import Path

root = Path(__file__).parent
src = (root / "osupdate.cmm").read_text()
asm = (root / "osupdate.asm").read_text()
core = (root / "core.inc").read_text()

assert "CmmFileInfo info, sum" in src
assert "sum.size<65" in src
assert "sector[450]!=0xef" in src
assert "DSDWORD[(addr)sector+82]!=0x33544146" in src
assert "cmm_try_allocate(65536)" in src
assert "include 'core.inc'" in asm
assert "cmm_entry:" in core
print("PASS: OSUpdate checksum, FAT32 image and native entry checks")
