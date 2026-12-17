; SPDX-License-Identifier: GPL-2.0-only
; Native Synergy client. DNS and transport follow the K64 VNC viewer.
use64
APP_BASE = 0x100400000
org APP_BASE
        db 'K64APP01'
        dd 24,start-APP_BASE
        dq 0
WINDOW_CLIENT_WIDTH = 608
WINDOW_CLIENT_HEIGHT = 300
DNS_HEADER = 12
REPLY_LIMIT = 1
include '../common/window.inc'
include '../common/system.inc'
include '../common/screen.inc'
include '../common/events.inc'
include '../common/network.inc'
include '../common/input-session.inc'

virtual at 0x100600000
frame        rd CLIENT_W * CLIENT_H
hostname     rb 254
config       rb NET_CONFIG_SIZE
query        rb 272
query_length rd 1
answer       rb NET_UDP_PAYLOAD
addresses    rd REPLY_LIMIT
reply_count  rd 1
align 16
synergy_bss = $
end virtual

start:
        cld
        and     rsp,-16
        set_native_caption caption
        mov     eax,SYS_SYSTEM
        mov     edi,SYSTEM_WINDOW_PLACE
        mov     esi,CLIENT_W or (CLIENT_H shl 16)
        mov     edx,112 or (106 shl 16)
        xor     r10d,r10d
        syscall
        test    rax,rax
        js      .exit
        call    synergy_main
.exit:
        xor     edi,edi
        mov     eax,SYS_EXIT
        syscall
        ud2
caption db 'Synergy client'
.end:

input_session:
        mov     r10,rdx
        mov     rdx,rsi
        mov     rsi,rdi
        mov     edi,SYSTEM_INPUT_SESSION
        mov     eax,SYS_SYSTEM
        syscall
        ret

include '../common/native-calls.inc'
font = video_font
include '../common/canvas.inc'
include '../common/dns-resolve.inc'
include '../common/fileio.inc'

; All stream compaction moves are toward the start of the same array.
memcpy:
        mov     rax,rdi
        mov     rcx,rdx
        rep     movsb
        ret
include 'core.inc'
