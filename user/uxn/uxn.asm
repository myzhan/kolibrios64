; SPDX-License-Identifier: MPL-2.0
use64
include '../common/process.inc'
APP_BASE = 0x100400000
org APP_BASE
        db 'K64APP01'
        dd 24, start - APP_BASE
        dq PROCESS_IMAGE_LONG_ARGUMENTS
WINDOW_CLIENT_WIDTH = 512
WINDOW_CLIENT_HEIGHT = 320
include '../common/window.inc'
include '../common/events.inc'
include '../common/screen.inc'
include '../common/system.inc'

FILE_DIALOG_FILTERED = 1
dialog_filter db 'rom',0
virtual at 0x100600000
frame rd CLIENT_W * CLIENT_H
include '../common/dialog-storage.inc'
align 16
uxn_bss = $
end virtual

start:
        cld
        mov     r12,rdi
        set_native_caption caption
        and     rsp,-16
        mov     rdi,r12
        call    uxn_main
        mov     edi,eax
        mov     eax,SYS_EXIT
        syscall
        ud2

uxn_picker:
        sub     rsp,8
        call    poll_file_dialog
        add     rsp,8
        test    eax,eax
        jz      .out
        lea     rax,[dialog_path]
.out:
        ret

uxn_pointer:
        mov     edi,POLL_CLIENT
        mov     eax,SYS_POLL
        syscall
        shl     rdx,32
        or      rax,rdx
        ret

uxn_blit:
        mov     r10d,esi
        mov     r8d,edx
        mov     esi,CLIENT_X
        mov     edx,CLIENT_Y
        mov     eax,SYS_BLIT
        syscall
        ret

memcpy:
        mov     rax,rdi
        mov     rcx,rdx
        rep     movsb
        ret
memset:
        mov     r8,rdi
        mov     eax,esi
        mov     rcx,rdx
        rep     stosb
        mov     rax,r8
        ret

caption db 'UXN',0
.end:

include '../common/native-calls.inc'
font = video_font
include '../common/canvas.inc'
include '../common/open-dialog.inc'
include 'core.inc'
