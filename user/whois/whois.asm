; Native counterpart to the KolibriOS WHOIS client.
use64
include '../common/process.inc'
APP_BASE = 0x100400000
org APP_BASE
        db 'K64APP01'
        dd 24, start - APP_BASE
        dq PROCESS_IMAGE_LONG_ARGUMENTS

include '../common/system.inc'
include '../common/network.inc'
include '../common/events.inc'
include '../common/window.inc'
DNS_HEADER = 12
REPLY_LIMIT = 1

virtual at 0x100600000
hostname     rb 254
query        rb 272
answer       rb NET_UDP_PAYLOAD
config       rb NET_CONFIG_SIZE
addresses    rd REPLY_LIMIT
reply_count  rd 1
query_length rd 1
align 16
whois_bss = $
end virtual

start:
        cld
        and     rsp, -16
        call    whois_main
        mov     edi, eax
        mov     eax, SYS_EXIT
        syscall

native_call:
        mov     rax, rdi
        mov     rdi, rsi
        mov     rsi, rdx
        mov     rdx, rcx
        mov     r10, r8
        syscall
        ret

clock_ticks:
        xor     edi, edi
        xor     esi, esi
        mov     eax, SYS_WAIT_EVENT
        syscall
        mov     rax, rdx
        ret

include '../common/dns-resolve.inc'
include 'core.inc'
