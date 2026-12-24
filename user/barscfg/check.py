#!/usr/bin/env python3
"""Host checks for the native taskbar and Docky configuration app."""
from pathlib import Path
root=Path(__file__).parent
src=(root/'barscfg.cmm').read_text(); core=(root/'core.inc').read_text()
assert 'MAX_PINS = 16' in src and 'LIST_ROWS = 11' in src
assert 'struct Pin' in src and 'char name[32], path[4096], args[4096]' in src
assert 'if (dock_config.count == MAX_PINS) return;' in src
assert 'if (index >= dock_config.count) return;' in src
assert 'while (n < sizeof(dock_config.pins[0].path)-1 && dialog_path[n])' in src
assert 'for (dword i = selected; i < dock_config.count; ++i)' in src
assert 'cmm_entry:' in core
print('PASS: BarsCfg native source and generated entry')
