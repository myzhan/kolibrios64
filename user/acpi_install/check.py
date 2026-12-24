#!/usr/bin/env python3
"""Host checks for the native ACPI/APIC route exporter."""
from pathlib import Path
root=Path(__file__).parent
src=(root/'acpi_install.cmm').read_text(); core=(root/'core.inc').read_text()
assert '#define SYSTEM_PCI_RESOURCES 136' in src
assert '#define PCI_BDF_END 65536' in src
assert 'static_assert(sizeof(Resource)==24);' in src
assert 'static_assert(sizeof(DevInfo)==16);' in src
assert 'next<=cursor || next>PCI_BDF_END' in src
assert 'rows[0].bdf+1!=next' in src
assert 'if (!count) return 0;' in src
assert 'data[count].busaddr=0xffffffff;' in src
assert 'cmm_file_op(0,(addr)DEVICE_PATH' in src
assert 'cmm_entry:' in core
print('PASS: ACPI installer native source and generated entry')
