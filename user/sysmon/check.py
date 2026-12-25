#!/usr/bin/env python3
"""Host checks for System Monitor CPU sampling and window placement."""
from pathlib import Path
import subprocess
import tempfile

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
assert "ICONS18W" in asm and "call cmm_icon_region" in core
assert "draw_icon_16w(" in src
assert "include 'core.inc'" in asm
assert "cmm_entry:" in core
# Run the actual C-- arithmetic as host C, including counters too large
# for a 64-bit intermediate product. Use Python integers as the oracle.
program = """
#include <assert.h>
typedef unsigned int dword;
typedef unsigned long long qword;
"""
program += src[src.index("dword percent("):src.index("// Total load")].replace(
    "qword used, total", "qword used, qword total")
program += src[src.index("dword used_percent("):src.index("void DrawIconWithText")]
program += "int main(void) {\n"
for total in (0, 1, 3, 100, 2**32, 2**63-1):
    for free in (0, 1, total//3, total//2, total, total+1):
        expected = 0 if free >= total else (total-free)*100//total
        program += f"assert(used_percent({free}ULL,{total}ULL)=={expected});\n"
program += "}\n"
with tempfile.TemporaryDirectory() as directory:
    binary = Path(directory) / "sysmon-check"
    subprocess.run(["cc", "-x", "c", "-", "-o", binary], input=program, text=True, check=True)
    subprocess.run([binary], check=True)
print("PASS: Sysmon CPU counter, resize, sensor percentages and native entry")
