#!/usr/bin/env python3
"""Host checks for the native C and C++ SDK samples."""
from pathlib import Path
root = Path(__file__).parent
script = (root / 'generate.py').read_text()
asm = (root / 'sdkhello.asm').read_text()
cppasm = (root / 'cpphello.asm').read_text()
for name in ('hello_c.inc', 'hello_cpp.inc', 'console.inc'):
    assert (root / name).is_file(), name
    text = (root / name).read_text()
    assert ('sdk_main:' in text if name.startswith('hello_') else 'cmm_entry:' in text), name
assert "for ext in ('c', 'cpp')" in script
assert "linkage = 'extern \"C\" ' if ext=='cpp' else ''" in script
assert "include 'hello_c.inc'" in asm
assert "include 'hello_cpp.inc'" in cppasm
print('PASS: SDK C/C++ ABI and generated native entry checks')
