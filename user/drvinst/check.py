#!/usr/bin/env python3
"""Host checks for the native driver installer."""
from pathlib import Path
root=Path(__file__).parent
src=(root/'drvinst.cmm').read_text(); native=(root/'native.cmm').read_text(); core=(root/'core.inc').read_text()
assert 'char ini_sections[128][64]' in src
assert 'if (select_list.count>=128) return 0;' in src
assert 'while (i<sizeof(digits)-1)' in native
assert 'ReadInventory()' in native and 'if (n<0) || (n>32)' in native
assert 'NativePackage' in src and '0x313050504134364b' in native
assert 'cmm_entry:' in core
print('PASS: Driver installer native source and generated entry')
