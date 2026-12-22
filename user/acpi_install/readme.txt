ACPI/APIC on KolibriOS64

The kernel discovers interrupt controllers and resolves PCI INTx routes
during startup. The installer exports a snapshot without changing interrupt
delivery. No reboot is required. Use ACPINFO to inspect the firmware tables
and PCIDEV to inspect individual functions.

Each record in /SYS/DRIVERS/DEVICES.DAT contains four little-endian
32-bit words giving PCI BDF, vendor/device ID, global system interrupt and
zero. A single 0xffffffff word ends the file. Functions without a resolved
ACPI route are omitted. An empty scan leaves any previous export untouched.
