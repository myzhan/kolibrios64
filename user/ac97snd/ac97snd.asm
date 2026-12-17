; AC97snd native app entry, Files picker and freestanding C primitives.
use64
include '../common/process.inc'
APP_BASE = 0x100400000
org APP_BASE
        db 'K64APP01'
        dd 24, start - APP_BASE
        dq PROCESS_IMAGE_LONG_ARGUMENTS

WINDOW_CLIENT_WIDTH = 480
WINDOW_CLIENT_HEIGHT = 360
include '../common/window.inc'
include '../common/events.inc'
include '../common/screen.inc'
include '../common/system.inc'
include '../common/decimal.inc'

FILE_DIALOG_LONG = 1
FILE_DIALOG_FILTERED = 1
if defined LISTPLAY_APP
dialog_filter db 'lap,m3u,m3u8',0
else
dialog_filter db 'mp3,mp2,wav,xm,m3u,m3u8',0
end if
virtual at 0x100600000
frame       rd CLIENT_W * CLIENT_H
dialog_pid  rq 1
dialog_reader rq 1
dialog_arg  rb 32 + 256
dialog_path rb PROCESS_PATH_BYTES
align 16
ac97snd_bss = $
end virtual
pixels = frame

start:
        cld
        and     rsp, -16
if defined LISTPLAY_APP
        mov     esi, 1
else
        xor     esi, esi
end if
        call    ac97snd_main
        mov     edi, eax
        mov     eax, SYS_EXIT
        syscall
        ud2

; SysV wrappers for native pipe operations that use a second return value
; or the fifth syscall argument.
create_pipe:
        mov     r9, rdi
        mov     eax, 10
        mov     edi, PROCESS_PIPE_CREATE
        syscall
        test    rax, rax
        js      .out
        mov     [r9], rax
        mov     [r9 + 8], rdx
        xor     eax, eax
.out:
        ret

pipe_io:
        mov     eax, 10
        mov     r10, rcx
        mov     r8d, PROCESS_PIPE_NONBLOCK
        syscall
        ret

picked_file:
        sub     rsp, 8
        call    poll_file_dialog
        add     rsp, 8
        test    eax, eax
        jz      .out
        lea     rax, [dialog_path]
.out:
        ret

picker_process:
        mov     rax, [dialog_pid]
        ret

memmove:
        mov     rax, rdi
        cmp     rdi, rsi
        jbe     memcpy
        test    rdx, rdx
        jz      .out
.backward:
        dec     rdx
        mov     cl, [rsi + rdx]
        mov     [rdi + rdx], cl
        jnz     .backward
.out:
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

memcmp:
        xor     eax, eax
        mov     rcx, rdx
        repe    cmpsb
        je      .equal
        movzx   eax, byte [rdi - 1]
        movzx   ecx, byte [rsi - 1]
        sub     eax, ecx
.equal:
        ret

; Split x into integer and fractional parts for the x87 base-two operation.
exp2f:
        sub     rsp, 8
        movss   [rsp], xmm0
        fld     dword [rsp]
        fld     st0
        frndint
        fxch    st1
        fsub    st0, st1
        f2xm1
        fld1
        faddp   st1, st0
        fscale
        fstp    st1
        fstp    dword [rsp]
        movss   xmm0, [rsp]
        add     rsp, 8
        ret

log2f:
        sub     rsp, 8
        movss   [rsp], xmm0
        fld1
        fld     dword [rsp]
        fyl2x
        fstp    dword [rsp]
        movss   xmm0, [rsp]
        add     rsp, 8
        ret

include '../common/open-dialog.inc'
include '../common/native-calls.inc'
if defined LISTPLAY_APP
TEXT_CYRILLIC_UTF8 = 1
else
TEXT_CP866 = 1
end if
include '../common/text.inc'
font = video_font
include 'core.inc'
