acpi_reset_port  dw 0
acpi_pm1_port    dw 0
acpi_sleep_type  dw 0
acpi_reset_value db 0
align 8
platform_efi_reset_system dq 0
acpi_ec_bus db 0,0                 ; transaction owner and synchronization fault
