; SPDX-License-Identifier: GPL-2.0-only
use64
APP_BASE = 0x100400000
org APP_BASE
        db 'K64APP01'
        dd 24, start - APP_BASE
        dq 0

WINDOW_CLIENT_WIDTH = 640
WINDOW_CLIENT_HEIGHT = 384
DNS_HEADER = 12
REPLY_LIMIT = 1
include '../common/window.inc'
include '../common/system.inc'
include '../common/screen.inc'
include '../common/events.inc'
include '../common/network.inc'

virtual at 0x100600000
frame        rd CLIENT_W * CLIENT_H
hostname     rb 254
config       rb NET_CONFIG_SIZE
query        rb 272
query_length rd 1
answer       rb NET_UDP_PAYLOAD
addresses    rd REPLY_LIMIT
reply_count  rd 1
des_keys     rd 32
align 16
vnc_bss = $
end virtual

start:
        cld
        mov     r12,rdi
        set_native_caption caption
        mov     eax,SYS_SYSTEM
        mov     edi,SYSTEM_WINDOW_PLACE
        mov     esi,CLIENT_W or (CLIENT_H shl 16)
        mov     edx,192 or (144 shl 16)
        xor     r10d,r10d
        syscall
        mov     rdi,r12
        and     rsp,-16
        call    vnc_main
        mov     edi,eax
        mov     eax,SYS_EXIT
        syscall
        ud2

pointer_event:
        mov     edi,POLL_CLIENT
        mov     eax,SYS_POLL
        syscall
        mov     eax,eax
        shl     rdx,32
        or      rax,rdx
        ret

; RDI = two challenge blocks, RSI = a zero-padded eight-byte password.
vnc_encrypt:
        push    rbx
        push    rbp
        push    r12
        mov     r12,rdi
        xor     eax,eax
        mov     ecx,8
.byte:
        movzx   edx,byte [rsi]
        inc     rsi
        mov     r8d,8
.bit:
        shr     edx,1
        adc     rax,rax
        dec     r8d
        jnz     .bit
        loop    .byte
        mov     edx,eax
        shr     rax,32
        mov     ebx,eax
        lea     rdi,[des_keys]
        call    DES_create_keys
        mov     ebx,[r12]
        mov     edx,[r12+4]
        call    encrypt_DES
        mov     [r12],ebx
        mov     [r12+4],edx
        mov     ebx,[r12+8]
        mov     edx,[r12+12]
        call    encrypt_DES
        mov     [r12+8],ebx
        mov     [r12+12],edx
        lea     rdi,[des_keys]
        xor     eax,eax
        mov     ecx,32
        rep     stosd
        pop     r12
        pop     rbp
        pop     rbx
        ret

memmove:
        mov     rax,rdi
        cmp     rdi,rsi
        jbe     memcpy
        mov     rcx,rdx
        jrcxz   .done
        lea     rdi,[rdi+rcx-1]
        lea     rsi,[rsi+rcx-1]
        std
        rep     movsb
        cld
.done:
        ret

caption db 'VNC Viewer'
.end:

include '../common/native-calls.inc'
font = video_font
include '../common/canvas.inc'
include '../common/dns-resolve.inc'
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

include 'des.inc'

INFLATE_ZLIB = 1
INFLATE_BLOCK_EVENTS = 1
include '../common/inflate.inc'

inflate_source_byte:
        cmp     dword [zr_available],0
        je      .empty
        mov     rdx,[zr_input]
        movzx   eax,byte [rdx]
        inc     rdx
        mov     [zr_input],rdx
        dec     dword [zr_available]
        ret
.empty:
        mov     eax,-1
        ret

virtual at vnc_bss
        inflate_storage
zr_input     rq 1
zr_available rd 1
        align 16
vnc_client_bss = $
end virtual

include 'core.inc'
