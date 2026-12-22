; python3 tools/cmm64.py user/diff/diff.cmm --emit asm -o user/diff/core.inc
use64
APP_BASE = 0x100400000
org APP_BASE
        db 'K64APP01'
        dd 24, start - APP_BASE
        dq 0

include '../common/window.inc'
include '../common/events.inc'

virtual at 0x100600000
frame rd CLIENT_W * CLIENT_H
CMM_DATA = $
end virtual

start:
        cld
        and     rsp, -16
        mov     r12, rdi
        lea     rsi, [cmm_initial]
        lea     rdi, [cmm_rw]
        mov     ecx, cmm_initial_end - cmm_initial
        rep movsb
        mov     rdi, r12
        call    cmm_entry
        xor     edi, edi
        mov     eax, SYS_EXIT
        syscall
        ud2

; Return the scan code or pointer flags above the text byte or coordinates.
wait_input:
        mov     edi, EVENT_MASK
        mov     rsi, EVENT_FOREVER
        mov     eax, SYS_WAIT_EVENT
        syscall
        test    eax, EVENT_KEY
        jz      .pointer
        mov     eax, SYS_READ_KEY
        syscall
        movzx   eax, al
        jmp     .pack
.pointer:
        mov     edi, POLL_CLIENT
        mov     eax, SYS_POLL
        syscall
        mov     eax, eax
        bts     rax, 63
.pack:
        shl     rdx, 32
        or      rax, rdx
        ret

decimal_text:
        mov     eax, esi
        jmp     format_decimal

include '../common/fileio.inc'
include '../common/canvas.inc'
include 'core.inc'
