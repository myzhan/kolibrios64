; SYS_SYSTEM. RSI = destination, RDX = capacity in bytes. Two zeroes
; query the record count. Firmware addresses are physical, never kernel VAs.
SYSTEM_ACPI_SNAPSHOT = 135
ACPI_INFO_LIMIT = 2048
ACPI_INFO_SIZE = 48
ACPI_INFO_KIND = 0
ACPI_INFO_ADDRESS = 4         ; validated low-4-GiB table location
ACPI_INFO_DATA = 8
ACPI_INFO_RSDP = 1            ; first 20 bytes
ACPI_INFO_TABLE = 2           ; standard 36-byte header
ACPI_INFO_MADT = 3            ; local APIC address and MADT flags
ACPI_INFO_ENTRY = 4           ; fixed fields of one MADT subtable
ACPI_INFO_TRUNCATED = 5
ACPI_INFO_INVALID = 6
