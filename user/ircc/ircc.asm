; Native IRC client for the KolibriOS desktop.
use64
APP_BASE = 0x100400000
org APP_BASE
        db 'K64APP01'
        dd 24, start - APP_BASE
        dq 0

WINDOW_CLIENT_WIDTH = 760
WINDOW_CLIENT_HEIGHT = 414
TEXT_UNICODE_UTF8 = 1
include '../common/window.inc'
include '../common/events.inc'
include '../common/system.inc'
include '../common/screen.inc'
include '../common/network.inc'
DNS_HEADER = 12
REPLY_LIMIT = 1
virtual at 0x100600000
frame         rd CLIENT_W * CLIENT_H
hostname      rb 256
query         rb 272
query_length  rd 1
answer        rb NET_UDP_PAYLOAD
addresses     rd 1
reply_count   rd 1
config        rb NET_CONFIG_SIZE
align 16
irc_bss = $
end virtual

start:
        cld
        and     rsp, -16
        mov     r12, rdi
        set_native_caption caption
        mov     edi, SYSTEM_WINDOW_PLACE
        mov     esi, CLIENT_W or (CLIENT_H shl 16)
        mov     edx, 132 or (125 shl 16)
        xor     r10d, r10d
        mov     eax, SYS_SYSTEM
        syscall
        mov     rdi, r12
        call    irc_main
        xor     edi, edi
        mov     eax, SYS_EXIT
        syscall

irc_text:
        jmp     draw_text
irc_box:
        xchg    ecx, r8d
        jmp     fill_box
memset:
        mov     r8, rdi
        mov     eax, esi
        mov     rcx, rdx
        rep     stosb
        mov     rax, r8
        ret
memcpy:
        mov     rax, rdi
        mov     rcx, rdx
        rep     movsb
        ret
include '../common/native-calls.inc'
include '../common/canvas.inc'
font = video_font
include '../common/dns-resolve.inc'
include 'core.inc'
caption db 'IRC client'
.end:
