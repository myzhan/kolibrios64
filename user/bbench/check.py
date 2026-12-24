#!/usr/bin/env python3
"""Host checks for BirdBench metric registration and score calculation."""
from pathlib import Path

root = Path(__file__).parent
src = (root / "bbench.cmm").read_text()
cpu = (root / "tests_cpu.cmm").read_text()
gpu = (root / "tests_gpu.cmm").read_text()
disk = (root / "tests_disk.cmm").read_text()
asm = (root / "bbench.asm").read_text()
core = (root / "core.inc").read_text()

assert "N=17" in src
assert "if (t_count>=N) return;" in src
assert "t_ref[i] ? raw*1000/t_ref[i] : 0" in src
assert cpu.count("RegisterTest(") == 6
assert gpu.count("RegisterTest(") == 6
assert disk.count("RegisterTest(") == 5
assert "include 'core.inc'" in asm
assert "cmm_entry:" in core
print("PASS: BirdBench metric count, zero-reference and native entry checks")
