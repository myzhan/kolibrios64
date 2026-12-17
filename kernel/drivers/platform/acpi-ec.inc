; Private ACPI embedded controller. The AML reader accepts only PNP0C09
; devices whose static resource template declares this exact port pair.
; No burst mode, query commands, firmware writes or shared interfaces.
battery_ec_byte:
        lea     rsi,[acpi_ec_bus]
        mov     r8,[irq_tsc_hz]
        jmp     acpi_ec_read

acpi_ec_status:
        in      al,0x66
        ret
acpi_ec_command:
        out     0x66,al
        ret
acpi_ec_address:
        out     0x62,al
        ret
acpi_ec_data:
        in      al,0x62
        ret
include 'acpi-ec-read.inc'
