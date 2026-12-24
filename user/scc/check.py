#!/usr/bin/env python3
"""Host checks for the native Small-C workbench and compiler limits."""
from pathlib import Path

root = Path(__file__).parent
src = (root / "scc.cmm").read_text()
compiler = (root / "compiler.cmm").read_text()
asm = (root / "scc.asm").read_text()
core = (root / "core.inc").read_text()

assert "PATH_SIZE=512" in compiler
assert "SOURCE_MAX=256*1024" in compiler
assert "TEXT_MAX=SOURCE_MAX*2+2048" in compiler
assert "DECL_MAX=65536" in compiler
assert "unsupported #asm block" in compiler
assert "cmm_length(args)+cmm_length(prefix)>=sizeof(command)" in src
assert "include 'core.inc'" in asm
assert "cmm_entry:" in core
print("PASS: SCC source, staging and native entry checks")
