; python3 tools/cmm64.py user/diff/diff.cmm --emit asm -o user/diff/core.inc
use64
APP_BASE = 0x100400000
org APP_BASE
        db 'K64APP01'
        dd 24, start - APP_BASE
        dq PROCESS_IMAGE_LONG_ARGUMENTS

include '../common/window.inc'
include '../common/events.inc'
include '../common/process.inc'

virtual at 0x100600000
frame rd CLIENT_W * CLIENT_H
include '../common/dialog-storage.inc'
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

; diff_gui.h OpenDialog_start. Wait for Files and reap it before the
; other field can reuse the private reader and path.
choose_file:
        push    rbx
        xor     ebx,ebx
        call    open_file_dialog
        test    rax,rax
        js      .done
.poll:
        call    poll_file_dialog
        test    eax,eax
        jz      .check
        lea     rbx,[dialog_path]
.check:
        mov     r10,[dialog_pid]
        test    r10,r10
        jz      .closed
        mov     edi,EVENT_CHILD_EXIT
        mov     rdx,[dialog_reader]
        test    rdx,rdx
        jz      .wait
        or      edi,EVENT_PIPE_READ
.wait:
        mov     rsi,EVENT_FOREVER
        mov     eax,SYS_WAIT_EVENT
        syscall
        test    rax,rax
        jns     .poll
        jmp     .done
.closed:
        mov     rax,rbx
.done:
        pop     rbx
        ret

include '../common/open-dialog.inc'
include '../common/fileio.inc'
include '../common/canvas.inc'
include '../common/native-calls.inc'
font = video_font
cmm_call = native_call
include 'core.inc'
