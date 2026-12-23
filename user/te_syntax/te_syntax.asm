; TextEditor syntax file converter. Native port of other/t_edit_synt.
use64
APP_BASE = 0x100400000
org APP_BASE
include '../common/process.inc'
        db 'K64APP01'
        dd 24,start-APP_BASE
        dq PROCESS_IMAGE_LONG_ARGUMENTS
WINDOW_CLIENT_WIDTH = 744
WINDOW_CLIENT_HEIGHT = 452
include '../common/window.inc'
include '../common/keyboard-layout.inc'
include '../common/screen.inc'
include '../common/events.inc'
include '../common/system.inc'
virtual at 0x100600000
frame rd CLIENT_W*CLIENT_H
align 16
syn_bss = $
end virtual
start:
        cld
        and     rsp,-16
        mov     r12,rdi
        set_native_caption title
        mov     edi,SYSTEM_WINDOW_PLACE
        mov     esi,CLIENT_W or CLIENT_H shl 16
        mov     edx,10 or 10 shl 16
        xor     r10d,r10d
        mov     eax,SYS_SYSTEM
        syscall
        mov     edi,SYSTEM_WINDOW_CLOSE_EVENTS
        mov     esi,1
        mov     eax,SYS_SYSTEM
        syscall
        mov     rdi,r12
        call    editor_main
        xor     edi,edi
        xor     eax,eax
        syscall
title db 'TextEditor syntax file converter'
.end:
book file 'book.bgrx'
syntax_key:
        mov     edi,SYSTEM_READ_KEY_EVENT
        mov     eax,SYS_SYSTEM
        syscall
        movzx   eax,al
        shl     edx,8
        or      eax,edx
        shl     r9d,24
        or      eax,r9d
        ret
read_clipboard:
        mov     r10,rdx
        mov     rdx,rsi
        mov     rsi,rdi
        mov     edi,5
        mov     eax,SYS_SYSTEM
        syscall
        test    edx,edx
        jz      .ret
        xor     eax,eax
.ret:   ret
memcpy:
        mov     rax,rdi
        mov     rcx,rdx
        rep movsb
        ret
memset:
        mov     r8,rdi
        mov     rcx,rdx
        mov     eax,esi
        rep stosb
        mov     rax,r8
        ret
include '../common/native-calls.inc'
include '../common/fileio.inc'
include '../common/text.inc'
font = video_font
include 'core.inc'
include '../kpack/decode.inc'
assert kp_decode_end <= 0x1007e0000
