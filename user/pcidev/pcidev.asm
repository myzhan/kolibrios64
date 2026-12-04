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

ROW_Y = 74
ROW_H = 17
ROWS = 13
LINE_CAP = 96
REPORT_ROWS = 32
INK = 0x172737
CLIENT_WHITE = 0xFFFFFF
STRIPE = 0xE4E9EE
BUTTON = 0xCFD8DF
SYS_MUTATE = 11
STREAM_BEGIN = 6
STREAM_APPEND = 7
STREAM_COMMIT = 8
STREAM_CANCEL = 9

virtual at 0x100600000
frame       rd CLIENT_W * CLIENT_H
devices     rb PCI_BDF_END * PCI_RECORD_SIZE
report      rb LINE_CAP * REPORT_ROWS
line        rb LINE_CAP
number      rb 24
count       rd 1
top         rd 1
status      rq 1
end virtual

start:
        cld
.rescan:
        mov     dword [top], 0
        mov     dword [count], 0
        lea     rax, [controls]
        mov     [status], rax
        xor     edx, edx
        lea     rsi, [devices]
.scan:
        mov     edi, SYSTEM_PCI_NEXT
        mov     eax, SYS_SYSTEM
        syscall
        test    rax, rax
        js      .scan_failed
        jz      .paint
        inc     dword [count]
        cmp     eax, PCI_BDF_END
        jae     .paint
        add     rsi, PCI_RECORD_SIZE
        mov     edx, eax
        jmp     .scan
.scan_failed:
        lea     rax, [scan_failed]
        mov     [status], rax
.paint:
        call    paint
.wait:
        mov     edi, EVENT_MASK
        mov     rsi, EVENT_FOREVER
        mov     eax, SYS_WAIT_EVENT
        syscall
        test    eax, EVENT_KEY
        jnz     .key
        mov     edi, POLL_CLIENT
        mov     eax, SYS_POLL
        syscall
        test    edx, POLL_PRESS
        jz      .wait
        movzx   ebx, ax
        shr     eax, 16
        sub     eax, 9
        cmp     eax, 29
        jae     .wait
        sub     ebx, 428
        cmp     ebx, 84
        jb      .save
        sub     ebx, 98
        cmp     ebx, 98
        jb      .rescan
        jmp     .wait
.key:
        mov     eax, SYS_READ_KEY
        syscall
        test    edx, 0x80
        jnz     .wait
        cmp     edx, 1
        je      .exit
        cmp     edx, 0x3c
        je      .save
        cmp     edx, 0x3f
        je      .rescan
        mov     eax, [top]
        mov     ebx, [count]
        xor     ecx, ecx
        sub     ebx, ROWS
        cmovs   ebx, ecx
        cmp     edx, 0x148
        je      .up
        cmp     edx, 0x150
        je      .down
        cmp     edx, 0x149
        je      .page_up
        cmp     edx, 0x151
        je      .page_down
        cmp     edx, 0x147
        je      .home
        cmp     edx, 0x14f
        je      .end
        jmp     .wait
.up:
        dec     eax
        jmp     .clamp
.down:
        inc     eax
        jmp     .clamp
.page_up:
        sub     eax, ROWS
        jmp     .clamp
.page_down:
        add     eax, ROWS
        jmp     .clamp
.home:
        xor     eax, eax
        jmp     .clamp
.end:
        mov     eax, ebx
.clamp:
        test    eax, eax
        cmovs   eax, ecx
        cmp     eax, ebx
        cmova   eax, ebx
        mov     [top], eax
        jmp     .paint
.save:
        call    save_report
        test    eax, eax
        lea     rax, [saved]
        lea     rdx, [save_failed]
        cmovnz  rax, rdx
        mov     [status], rax
        jmp     .paint
.exit:
        xor     edi, edi
        mov     eax, SYS_EXIT
        syscall
        ud2

paint:
        canvas_box 0, 0, CLIENT_W, CLIENT_H, CLIENT_WHITE
        canvas_text 16, 12, INK, heading
        canvas_text 16, 32, INK, counter_label
        mov     eax, [count]
        lea     rdi, [number]
        call    format_decimal
        canvas_text 104, 32, INK, number
        canvas_box 428, 9, 84, 29, BUTTON
        canvas_box 526, 9, 98, 29, BUTTON
        canvas_text 438, 15, INK, save_label
        canvas_text 532, 15, INK, rescan_label
        canvas_box 12, 54, 616, 19, BUTTON
        canvas_text 16, 55, INK, columns

        mov     r12d, [top]
        lea     r13d, [r12 + ROWS]
        cmp     r13d, [count]
        cmova   r13d, [count]
        mov     r14d, ROW_Y
.row:
        cmp     r12d, r13d
        jae     .status
        test    r12b, 1
        jz      .text
        canvas_box 12, r14d, 616, ROW_H, STRIPE
.text:
        mov     eax, r12d
        imul    eax, PCI_RECORD_SIZE
        lea     rsi, [devices]
        add     rsi, rax
        lea     rdi, [line]
        call    format_record
        canvas_text 16, r14d, INK, line
        add     r14d, ROW_H
        inc     r12d
        jmp     .row
.status:
        mov     edi, 16
        mov     esi, 300
        mov     edx, INK
        mov     rcx, [status]
        call    draw_text
        jmp     present_canvas

; Append one report row to RDI and leave RDI pointing at the terminator.
; RSI is the record. The screen and text report share the same columns.
format_record:
        mov     r10, rsi
        mov     eax, [r10 + PCI_RECORD_BDF]
        shr     eax, 8
        call    hex_byte
        mov     al, ':'
        stosb
        mov     eax, [r10 + PCI_RECORD_BDF]
        shr     eax, 3
        and     eax, 31
        call    hex_byte
        mov     al, '.'
        stosb
        mov     eax, [r10 + PCI_RECORD_BDF]
        and     eax, 7
        call    hex_digit
        call    two_spaces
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

copy_label:
        lodsb
        test    al, al
        jz      .out
        stosb
        loop    copy_label
.out:
        ret

two_spaces:
        call    space
space:
        mov     al, ' '
        stosb
        ret

hex_word:
        push    rax
        shr     eax, 8
        call    hex_byte
        pop     rax
hex_byte:
        push    rax
        shr     eax, 4
        call    hex_digit
        pop     rax
hex_digit:
        and     eax, 15
        lea     r11, [digits]
        mov     al, [r11 + rax]
        stosb
        ret

save_report:
        mov     edi, STREAM_BEGIN
        lea     rsi, [report_path]
        xor     edx, edx
        call    mutate
        test    eax, eax
        jnz     .out
        mov     edi, STREAM_APPEND
        lea     rsi, [report_heading]
        mov     edx, report_heading_end - report_heading
        call    mutate
        test    eax, eax
        jnz     .cancel
        xor     r12d, r12d
.batch:
        lea     rdi, [report]
        lea     r13d, [r12 + REPORT_ROWS]
        cmp     r13d, [count]
        cmova   r13d, [count]
.row:
        cmp     r12d, r13d
        jae     .flush
        mov     eax, r12d
        imul    eax, PCI_RECORD_SIZE
        lea     rsi, [devices]
        add     rsi, rax
        call    format_record
        mov     ax, 0x0a0d
        stosw
        inc     r12d
        jmp     .row
.flush:
        lea     rsi, [report]
        sub     rdi, rsi
        test    edi, edi
        jz      .commit
        mov     edx, edi
        mov     edi, STREAM_APPEND
        call    mutate
        test    eax, eax
        jnz     .cancel
        cmp     r12d, [count]
        jb      .batch
.commit:
        mov     edi, STREAM_COMMIT
        call    mutate
        test    eax, eax
        jz      .out
.cancel:
        mov     ebx, eax
        mov     edi, STREAM_CANCEL
        call    mutate
        mov     eax, ebx
.out:
        ret
mutate:
        mov     eax, SYS_MUTATE
        syscall
        ret

heading     db 'PCI Device Enumerator', 0
counter_label db 'Devices:', 0
save_label  db 'Save F2', 0
rescan_label db 'Rescan F5', 0
controls    db 'Up/Down  Page Up/Down  Home/End', 0
scan_failed db 'PCI enumeration failed.', 0
saved       db 'Saved /PCI.TXT', 0
save_failed db 'Could not save /PCI.TXT', 0
report_path db '/PCI.TXT', 0
digits      db '0123456789ABCDEF'
macro report_columns
        db 'B:D.F    VEN:DEV    RV CL SC PI IRQ Vendor / class'
end macro
columns:
        report_columns
        db 0
report_heading:
        db 'PCI Device Enumerator', 13, 10
        report_columns
        db 13, 10
report_heading_end:

include 'names.inc'
include '../common/canvas.inc'
