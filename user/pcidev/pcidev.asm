; Native port of the KolibriOS PCI Device Enumerator.
use64
APP_BASE = 0x100400000
org APP_BASE
        db 'K64APP01'
        dd 24, start - APP_BASE
        dq 0

include '../common/window.inc'
include '../common/events.inc'
include '../common/system.inc'
include '../common/pci.inc'

HW_ALT_SIZE = PCI_RES_SIZE
HW_RECORD_LIMIT = PCI_BDF_END
HW_RECORD_SIZE = PCI_RECORD_SIZE
macro report_title
        db 'PCI Device Enumerator'
end macro
macro report_columns
        db 'B:D.F    VEN:DEV    RV CL SC PI IRQ Vendor / class'
end macro
include '../common/hardware-report.inc'

scan_devices:
        xor     edx, edx
        lea     rsi, [devices]
.scan:
        cmp     byte [alternate],0
        jne     .resources
        mov     edi, SYSTEM_PCI_NEXT
        mov     eax, SYS_SYSTEM
        syscall
        test    rax, rax
        js      .scan_failed
        jz      .done
        inc     dword [count]
        cmp     eax, PCI_BDF_END
        jae     .done
        add     rsi, PCI_RECORD_SIZE
        mov     edx, eax
        jmp     .scan
.resources:
        cmp     dword [count], (HW_RECORD_LIMIT*HW_RECORD_SIZE)/PCI_RES_SIZE - PCI_DETAIL_MAX - PCI_EXT_MAX
        ja      .full
        mov     edi,SYSTEM_PCI_DETAILS
        mov     eax,SYS_SYSTEM
        syscall
        test    rax,rax
        js      .scan_failed
        jz      .done
        mov     ebx,eax
        movzx   ecx,byte [rsi+PCI_RES_COUNT]
        add     [count],ecx
        imul    ecx,PCI_RES_SIZE
        lea     r8,[rsi+rcx]
        ; Conventional PCI functions can alias the first 256 bytes.
        ; Only walk ECAM when a PCI Express capability was advertised.
.check_exp:
        cmp     byte [rsi+PCI_RES_KIND],PCI_RES_CAP
        jne     .advance
        cmp     byte [rsi+PCI_CAP_HEADER],0x10
        je      .extended
.advance:
        add     rsi,PCI_RES_SIZE
        cmp     rsi,r8
        jb      .check_exp
        jmp     .next
.extended:
        movzx   edx,word [rsi+PCI_RES_BDF]
        mov     rsi,r8
        mov     edi,SYSTEM_PCI_EXT_CAPS
        mov     eax,SYS_SYSTEM
        syscall
        cmp     rax,PCI_EXT_UNAVAILABLE
        je      .next
        test    rax,rax
        js      .scan_failed
        add     [count],eax
        imul    eax,PCI_RES_SIZE
        add     rsi,rax
.next:
        mov     edx,ebx
        cmp     edx,PCI_BDF_END
        jb      .resources
        ret
.full:
        lea     rax,[truncated]
        mov     [status],rax
        ret
.scan_failed:
        cmp     rax, PCI_ACCESS_DISABLED
        lea     rax, [scan_failed]
        lea     rcx, [access_disabled]
        cmove   rax, rcx
        mov     [status], rax
.done:
        ret

; Append one report row to RDI and leave RDI pointing at the terminator.
; RSI is the record. The screen and text report share the same columns.
format_record:
        mov     r10, rsi
        cmp     byte [alternate],0
        jne     format_resource
        call    format_bdf
        mov     eax, [r10 + PCI_RECORD_ID]
        call    hex_word

        mov     al, ':'
        stosb
        mov     eax, [r10 + PCI_RECORD_ID]
        shr     eax, 16
        call    hex_word
        call    two_spaces
        mov     eax, [r10 + PCI_RECORD_CLASS]
        call    hex_byte
        call    space
        mov     eax, [r10 + PCI_RECORD_CLASS]
        shr     eax, 24
        call    hex_byte
        call    space
        mov     eax, [r10 + PCI_RECORD_CLASS]
        shr     eax, 16
        call    hex_byte
        call    space
        mov     eax, [r10 + PCI_RECORD_CLASS]
        shr     eax, 8
        call    hex_byte
        call    space
        mov     eax, [r10 + PCI_RECORD_IRQ]
        cmp     al, 63
        jbe     .irq
        mov     ax, '--'
        stosw
        jmp     .vendor
.irq:
        call    hex_byte
.vendor:
        call    two_spaces
        movzx   eax, word [r10 + PCI_RECORD_ID]
        lea     rsi, [vendor_table]
        lea     r11, [vendor_table_end]
.vendor_next:
        cmp     rsi, r11
        jae     .class
        cmp     ax, [rsi]
        je      .vendor_found
        add     rsi, 6
        jmp     .vendor_next
.vendor_found:
        mov     esi, [rsi + 2]
        mov     r11, APP_BASE
        add     rsi, r11
        mov     ecx, 24
        call    copy_label
        call    space
        mov     al, '/'
        stosb
        call    space
.class:
        movzx   eax, byte [r10 + PCI_RECORD_CLASS + 3]
        cmp     eax, class_count
        jae     .unknown_class
        lea     rsi, [classes]
        mov     esi, [rsi + rax * 4]
        mov     r11, APP_BASE
        add     rsi, r11
        jmp     .class_name
.unknown_class:
        lea     rsi, [other_class]
.class_name:
        mov     ecx, 28
        call    copy_label
        mov     byte [rdi], 0
        ret

heading     db 'PCI Device Enumerator', 0
counter_label db 'Devices:', 0
scan_failed db 'PCI enumeration failed.', 0
access_disabled db 'PCI access is disabled in System Settings.', 0
saved       db 'Saved /PCI.TXT', 0
save_failed db 'Could not save /PCI.TXT', 0
report_path db '/PCI.TXT', 0
include 'names.inc'

include 'resources.inc'
toggle_label db 'Resources F3',0
alt_toggle_label db 'Devices F3',0
alt_counter_label db 'Rows:',0
alt_saved db 'Saved /PCIRES.TXT',0
alt_save_failed db 'Could not save /PCIRES.TXT',0
alt_report_path db '/PCIRES.TXT',0
truncated db 'Resource list full. Only the displayed rows can be saved.',0
alt_report_heading db 'PCI resources',13,10
db 'B:D.F    Function or resource   Base / inclusive bridge limit',13,10
alt_report_heading_end:
alt_columns db 'B:D.F    Function or resource   Base / inclusive bridge limit',0
