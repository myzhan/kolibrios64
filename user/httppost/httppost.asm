; SPDX-License-Identifier: GPL-2.0-only
use64
include '../common/process.inc'
APP_BASE = 0x100400000
org APP_BASE
include 'imports.inc'
entry:
        cld
        and     rsp,-16
        call    post_main
        mov     edi,eax
        xor     eax,eax
        syscall
include '../inputbox/native.inc'
blit:
        mov     r8d,edx
        mov     r10d,esi
        mov     esi,CLIENT_X
        mov     edx,CLIENT_Y
        mov     eax,SYS_BLIT
        syscall
        ret
text_to:
        mov     r9,rdi
        mov     r10,rcx
        xor     r8d,r8d
        mov     edi,159
        mov     eax,13
        syscall
        ret
app_data = 0x100600000
include 'core.inc'
