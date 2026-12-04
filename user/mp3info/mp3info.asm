; Native MP3 Info shell and filesystem-picker glue.
use64
APP_BASE = 0x100400000
org APP_BASE
        db 'K64APP01'
        dd 24, start-APP_BASE
        dq 0

WINDOW_CLIENT_WIDTH = 608
WINDOW_CLIENT_HEIGHT = 290
include '../common/window.inc'
include '../common/events.inc'
include '../common/screen.inc'
include '../common/system.inc'
include '../common/decimal.inc'

virtual at 0x100600000
frame       rd CLIENT_W * CLIENT_H
dialog_pid  rq 1
dialog_arg  rb 32
dialog_path rb 128
align 16
mp3info_bss = $
end virtual
pixels = frame

start:
        cld
        mov     rbx, rdi
        set_native_caption caption
        mov     edi, SYSTEM_WINDOW_PLACE
        mov     esi, CLIENT_W or (CLIENT_H shl 16)
        mov     edx, 220 or (228 shl 16)
        xor     r10d, r10d
        mov     eax, SYS_SYSTEM
        syscall
        test    rax, rax
        jnz     .exit
        and     rsp, -16
        mov     rdi, rbx
        call    mp3info_main
.exit:
        xor     edi, edi
        mov     eax, SYS_EXIT
        syscall
        ud2

picked_file:
        sub     rsp, 8
        call    poll_file_dialog
        add     rsp, 8
        test    eax, eax
        jz      .out
        lea     rax, [dialog_path]
.out:
        ret

picker_open:
        xor     eax, eax
        cmp     qword [dialog_pid], 0
        setne   al
        ret

memcpy:
        mov     rax, rdi
        mov     rcx, rdx
        rep     movsb
        ret

memset:
        mov     r8, rdi
        mov     eax, esi
        mov     rcx, rdx
        rep     stosb
        mov     rax, r8
        ret

caption db 'MP3 Info 0.7'
.end:
include '../common/open-dialog.inc'
include '../common/native-calls.inc'
TEXT_CP866 = 1
include '../common/text.inc'
font = video_font
include 'core.inc'
