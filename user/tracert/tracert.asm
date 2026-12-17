; Native counterpart to the KolibriOS UDP trace route utility.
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
trace_bss = $
end virtual

start:
        cld
        and     rsp, -16
        call    tracert_main
        mov     edi, eax
        xor     eax, eax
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

trace_result:
        mov     rsi, rdi
        mov     edi, SYSTEM_NET_RESULT
        mov     eax, SYS_SYSTEM
        syscall
        mov     [rsi], rdx
        mov     [rsi + 8], r8
        mov     [rsi + 16], r9
        ret

; SysV: request, length, resolver IPv4.
ptr_send:
        mov     r10d, edx
        mov     edx, esi
        mov     rsi, rdi
        mov     r8d, 53
        mov     edi, SYSTEM_NET_UDP_SEND
        jmp     system

; SysV: receive buffer, capacity, source IPv4/port pair.
ptr_recv:
        mov     r9, rdx
        mov     edx, esi
        mov     rsi, rdi
        mov     edi, SYSTEM_NET_UDP_RECV
        mov     eax, SYS_SYSTEM
        syscall
        mov     [r9], edx
        mov     [r9 + 4], r8d
        ret

include '../common/dns-resolve.inc'
include 'core.inc'
