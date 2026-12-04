; Native monophonic MIDI player for the PC speaker.
use64
APP_BASE = 0x100400000
org APP_BASE
        db 'K64APP01'
        dd 24, start - APP_BASE
        dq 0
WINDOW_CLIENT_WIDTH = 440
WINDOW_CLIENT_HEIGHT = 300
include '../common/window.inc'
include '../common/events.inc'
include '../common/system.inc'
include '../common/screen.inc'
include '../common/dirent.inc'
TEXT_UNICODE_UTF8 = 1

virtual at 0x100600000
frame       rd CLIENT_W * CLIENT_H
dialog_pid  rq 1
dialog_arg  rb 32
dialog_path rb 128
align 16
midamp_bss = $
end virtual

start:
        cld
        and     rsp, -16
        mov     r12, rdi
        set_native_caption caption
        mov     edi, SYSTEM_WINDOW_PLACE
        mov     esi, CLIENT_W or (CLIENT_H shl 16)
        mov     edx, 160 or (143 shl 16)
        xor     r10d, r10d
        mov     eax, SYS_SYSTEM
        syscall
        mov     edi, SYSTEM_WINDOW_CLOSE_EVENTS
        mov     esi, 1
        mov     eax, SYS_SYSTEM
        syscall
        mov     rdi, r12
        call    midamp_main
        xor     edi, edi
        mov     eax, SYS_EXIT
        syscall

midamp_text:
        jmp     draw_text
midamp_box:
        xchg    ecx, r8d
        jmp     fill_box
midamp_picker:
        sub     rsp, 8
        call    poll_file_dialog
        add     rsp, 8
        test    eax, eax
        jz      .out
        lea     rax, [dialog_path]
.out:   ret
midamp_picker_pending:
        xor     eax, eax
        cmp     qword [dialog_pid], 0
        setne   al
        ret
midamp_speaker:
        mov     rdx, rsi
        mov     rsi, rdi
        mov     edi, SYSTEM_SPEAKER_SEQUENCE
        mov     r10d, SPEAKER_SEQUENCE_IF_IDLE
        mov     eax, SYS_SYSTEM
        syscall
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
include '../common/native-calls.inc'
include '../common/canvas.inc'
font = video_font
include '../common/fileio.inc'
include '../common/open-dialog.inc'
caption db 'MidAMP'
.end:
include 'core.inc'
if midamp_bss_end > 0x100800000
        err 'MidAMP data exceeds the native application workspace'
end if
