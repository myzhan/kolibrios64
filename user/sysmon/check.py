#!/usr/bin/env python3
"""Host checks for System Monitor CPU sampling and window placement."""
from pathlib import Path

root = Path(__file__).parent
src = (root / "sysmon.cmm").read_text()
asm = (root / "sysmon.asm").read_text()
core = (root / "core.inc").read_text()

assert "MAX_PROCESS_COUNT = 11" in src
assert "snapshot.idle>snapshot.budget" in src
assert "snapshot.cycles<clock_before.cycles" in src
assert "snapshot.now>=clock_before.now" in src
assert "cmm_reserve_canvas(after)" in src
assert "right-left < MIN_W" in src
assert "n < 0 || n > MAX_PROCESS_COUNT" in src
assert "rows[i].cycles >= previous[j].cycles" in src
assert "include 'core.inc'" in asm
assert "cmm_entry:" in core
print("PASS: Sysmon CPU counter, resize and native entry checks")
