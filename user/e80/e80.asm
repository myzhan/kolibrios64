; SPDX-License-Identifier: GPL-2.0-or-later
use64
include '../common/process.inc'
APP_BASE = 0x100400000
org APP_BASE
        db 'K64APP01'
        dd 24, start - APP_BASE
        dq PROCESS_IMAGE_LONG_ARGUMENTS
WINDOW_CLIENT_WIDTH = 536
WINDOW_CLIENT_HEIGHT = 428
include '../common/window.inc'
include '../common/events.inc'
include '../common/screen.inc'
include '../common/system.inc'

FILE_DIALOG_FILTERED = 1
dialog_filter db 'sna',0
virtual at 0x100600000
frame rd CLIENT_W * CLIENT_H
include '../common/dialog-storage.inc'
align 16
e80_bss = $
end virtual

start:
        cld
        mov     r12,rdi
        set_native_caption caption
        mov     eax,SYS_SYSTEM
        mov     edi,SYSTEM_WINDOW_PLACE
        mov     esi,CLIENT_W or (CLIENT_H shl 16)
        mov     edx,244 or (144 shl 16)
        xor     r10d,r10d
        syscall
        mov     rdi,r12
        and     rsp,-16
        call    e80_main
        mov     edi,eax
        mov     eax,SYS_EXIT
        syscall

e80_picker:
        sub     rsp,8
        call    poll_file_dialog
        add     rsp,8
        test    eax,eax
        jz      .out
        lea     rax,[dialog_path]
.out:
        ret

include '../common/keyboard-layout.inc'
e80_key_event:
        mov     edi,SYSTEM_READ_KEY_EVENT
        mov     eax,SYS_SYSTEM
        syscall
        mov     eax,edx
        shl     eax,8
        jz      .done
        and     r9d,INPUT_ACTIVITY_NUM
        or      eax,r9d
.done:
        ret
include '../keyzxtst/key_read.inc'

e80_text:
        jmp     draw_text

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

caption db 'e80 v0.5.1',0
.end:

e80_rom:
        file '48.rom'
include '../common/native-calls.inc'
font = video_font
include '../common/canvas.inc'
include '../common/open-dialog.inc'
include 'core.inc'
