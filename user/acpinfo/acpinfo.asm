; Native ACPI table and interrupt report, based on drivers/devman/acpinfo.
use64
APP_BASE = 0x100400000
org APP_BASE
        db 'K64APP01'
        dd 24,start-APP_BASE
        dq 0
include '../common/window.inc'
include '../common/events.inc'
include '../common/system.inc'
include '../common/acpi-info.inc'
HW_RECORD_LIMIT = ACPI_INFO_LIMIT
HW_RECORD_SIZE = ACPI_INFO_SIZE
macro report_title
        db 'ACPI firmware and interrupt controllers'
end macro
macro report_columns
        db 'Address   Type   Length    OEM     Table ID   Revision / interrupt details'
end macro
include '../common/hardware-report.inc'

scan_devices:
        lea     rsi,[devices]
        mov     edx,ACPI_INFO_SIZE*ACPI_INFO_LIMIT
        mov     edi,SYSTEM_ACPI_SNAPSHOT
        mov     eax,SYS_SYSTEM
        syscall
        cmp     rax,ACPI_INFO_LIMIT
        ja      .error
        mov     [count],eax
        test    eax,eax
        jnz     .done
        lea     rax,[empty_text]
        jmp     .message
.error:
        lea     rax,[error_text]
.message:
        mov     [status],rax
.done:
        ret

heading:
        report_title
        db 0
counter_label db 'Records:',0
empty_text db 'No validated ACPI root table.',0
error_text db 'ACPI snapshot unavailable.',0
saved db 'Saved /ACPI.LOG',0
save_failed db 'Could not save /ACPI.LOG',0
report_path db '/ACPI.LOG',0
include 'record.inc'
