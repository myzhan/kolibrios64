; SPDX-License-Identifier: GPL-2.0-only
use64
include '../common/process.inc'
APP_BASE = 0x100400000
org APP_BASE
include 'imports.inc'
entry:
        cld
        and rsp,-16
if defined PLAIN_GET
        xor esi,esi
else
        mov esi,1
end if
        call download_main
        mov edi,eax
        xor eax,eax
        syscall
include '../inputbox/native.inc'
include '../common/decimal.inc'
INFLATE_ZLIB = 1
include '../common/inflate.inc'
virtual at 0x100600000
        include '../common/dialog-storage.inc'
        inflate_storage
        align 16
        app_data = $
end virtual
include '../common/open-dialog.inc'
; A source refill can happen at any point in the bit reader.
inflate_source_byte:
        push rbp
        mov rbp,rsp
        and rsp,-16
        call next_byte
        mov rsp,rbp
        pop rbp
        ret
blit:
        mov r8d,edx
        mov r10d,esi
        mov esi,CLIENT_X
        mov edx,CLIENT_Y
        mov eax,SYS_BLIT
        syscall
        ret
text_to:
        mov r9,rdi
        mov r10,rcx
        xor r8d,r8d
        mov edi,159
        mov eax,13
        syscall
        ret
pointer:
        mov edi,POLL_CLIENT
        mov eax,SYS_POLL
        syscall
        test edx,POLL_PRESS
        jnz .pressed
        mov eax,-1
.pressed:
        ret
include 'core.inc'
