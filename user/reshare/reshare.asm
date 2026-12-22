; python3 tools/cmm64.py user/reshare/reshare.cmm --emit asm -o user/reshare/core.inc
; SPDX-License-Identifier: GPL-2.0-only
; Native Shared Resources viewer and background publisher.
use64
APP_BASE = 0x100400000
org APP_BASE
        db 'K64APP01'
        dd 24, start - APP_BASE
        dq 0

WINDOW_CLIENT_WIDTH = 768
WINDOW_CLIENT_HEIGHT = 558
include '../common/window.inc'
include '../common/screen.inc'
include '../common/events.inc'
include '../common/system.inc'
include '../common/process.inc'
include '../common/shared-memory.inc'

SYS_PROCESS = 10
INFLATE_ZLIB = 1
include '../common/inflate.inc'

virtual at 0x100600000
frame           rd CLIENT_W * CLIENT_H
packed_ptr      rq 1
packed_end      rq 1
inflate_storage
CMM_DATA = ($ + 15) and -16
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

cmm_call:
        mov     rax, rdi
        mov     rdi, rsi
        mov     rsi, rdx
        mov     rdx, rcx
        mov     r10, r8
        syscall
        ret

; SysV key, creation size (zero for read), actual size out.
region_open:
        push    rdx
        mov     r10, rsi
        mov     rsi, rdi
        xor     edx, edx
        test    r10, r10
        jz      .open
        mov     edx, PROCESS_REGION_CREATE or PROCESS_REGION_WRITE
.open:
        mov     edi, PROCESS_REGION_OPEN
        mov     eax, SYS_PROCESS
        syscall
        pop     rcx
        mov     [rcx], edx
        ret

read_scan:
        mov     eax, SYS_READ_KEY
        syscall
        mov     eax, edx
        ret
poll_client:
        mov     edi, POLL_CLIENT
        mov     eax, SYS_POLL
        syscall
        mov     eax, eax
        shl     rdx, 32
        or      rax, rdx
        ret

; Inflate the embedded BGRA stream directly into its shared mapping.
unpack_icons:
        push    r14
        push    r15
        mov     r14, rdi
        mov     r15d, esi
        test    edx, edx
        lea     rax, [icons32_packed]
        lea     rdx, [icons32_packed_end]
        jz      .decode
        lea     rax, [icons18_packed]
        lea     rdx, [icons18_packed_end]
.decode:
        call    decode
        pop     r15
        pop     r14
        ret
decode:
        mov     [packed_ptr], rax
        mov     [packed_end], rdx
        call    inflate_start
        test    eax, eax
        jnz     .bad
.next:
        call    inflate_next
        test    eax, eax
        js      .bad
        mov     [r14], al
        inc     r14
        dec     r15d
        jnz     .next
        call    inflate_next
        cmp     eax, -2
        jne     .bad
        xor     eax, eax
        ret
.bad:
        mov     eax, -1
        ret

inflate_source_byte:
        mov     rdx, [packed_ptr]
        cmp     rdx, [packed_end]
        jae     .end
        movzx   eax, byte [rdx]
        inc     rdx
        mov     [packed_ptr], rdx
        ret
.end:
        mov     eax, -1
        ret

include '../common/canvas.inc'
include 'view.inc'
include 'core.inc'

icons32_packed:
        file 'assets/icons32.bgra.z'
icons32_packed_end:
icons18_packed:
        file 'assets/icons18.bgra.z'
icons18_packed_end:
