; SPDX-License-Identifier: GPL-3.0-or-later
use64
include '../common/process.inc'
APP_BASE = 0x100400000
org APP_BASE
        db 'K64APP01'
        dd 24, start - APP_BASE
        dq PROCESS_IMAGE_LONG_ARGUMENTS

start:
        cld
        and     rsp, -16
        call    kmatrix_main
        mov     edi, eax
        xor     eax, eax
        syscall
        ud2

; System V argument order on entry, native syscall order on return.
native_call:
        mov     rax, rdi
        mov     rdi, rsi
        mov     rsi, rdx
        mov     rdx, rcx
        mov     r10, r8
        mov     r8, r9
        syscall
        ret

; Return the monotonic clock or set the scancode output on a key event.
frame_event:
        mov     r9, rdx
        mov     rax, 15
        syscall
        test    eax, eax
        js      .error
        test    al, 2
        jnz     .pointer
        test    al, 1
        jnz     .key
        mov     rax, rdx
        ret
.key:
        mov     eax, 2
        syscall
        mov     [r9], edx
        xor     eax, eax
        ret
.pointer:
        mov     dword [r9], -1
        xor     eax, eax
.error:
        ret

include 'native.inc'
VIDEO_FONT_BYTES = 1520
include '../../kernel/video/font.inc'
