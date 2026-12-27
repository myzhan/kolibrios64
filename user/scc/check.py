#!/usr/bin/env python3
"""Host checks for the native Small-C workbench and compiler limits."""
from pathlib import Path
import subprocess
import sys

root = Path(__file__).parent
src = (root / "scc.c").read_text()
compiler = (root / "compiler.c").read_text()
asm = (root / "scc.asm").read_text()
core = (root / "core.inc").read_text()

assert "PATH_SIZE=512" in compiler
assert "SOURCE_MAX=256*1024" in compiler
assert "TEXT_MAX=SOURCE_MAX*2+2048" in compiler
assert "DECL_MAX=65536" in compiler
assert "unsupported #asm block" in compiler
assert "length(args)+length(prefix)>=sizeof(command)" in src
assert "include 'core.inc'" in asm
assert "scc_main:" in core
subprocess.run([sys.executable, "-B", root / "build-native.py", "--verify"], check=True)
print("PASS: SCC source, staging and native entry checks")
