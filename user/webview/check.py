#!/usr/bin/env python3
"""Host checks for WebView history storage and native entry generation."""
from pathlib import Path

root = Path(__file__).parent
storage = (root / "history-storage.cmm").read_text()
history = (root / "history.cmm").read_text()
asm = (root / "webview.asm").read_text()
core = (root / "core.inc").read_text()

assert "n>(0x10000000/sizeof(Visit))" in storage
assert "next<=capacity" in storage
assert "history_resize(data, next*sizeof(Visit))" in storage
assert "page.used<=capacity ? page.used : 0" in history
assert "include 'core.inc'" in asm
assert "cmm_entry:" in core
print("PASS: WebView history growth, render truncation and native entry checks")
