; Exercise modeled NIC traffic through the native IPv4 ABI, including the watchdog.
use64
include '../../user/common/network.inc'
include '../../user/common/system.inc'
APP_BASE = 0x100400000
org APP_BASE
        db 'K64APP01'
        dd 24,start-APP_BASE
        dq 0

virtual at 0x100600000
info rb NET_INFO_SIZE
end virtual

start:
        mov     r15d,1
        lea     rsi,[config]
        mov     edi,SYSTEM_NET_CONFIG_SET
        call    system
        test    rax,rax
        jnz     fail
        mov     r15d,2
        call    info_read
if ~ defined MODEL_NIC
MODEL_NIC = NET_CARD_RHINE
end if
        cmp     dword [info+NET_INFO_DRIVER],MODEL_NIC
        jne     fail
        cmp     dword [info+NET_INFO_MAC],0x12340002
        jne     fail
        test    byte [info+NET_INFO_FLAGS],NET_FLAG_READY
        jz      fail
        mov     r15d,3
        call    ping
        cmp     eax,NET_PING_REPLY
        jne     fail
        mov     r15d,4
        call    ping
        cmp     eax,NET_PING_TIMEOUT
        jne     fail
if MODEL_NIC = NET_CARD_R6040 | MODEL_NIC = NET_CARD_FORCEDETH | MODEL_NIC = NET_CARD_AR81XX
        xor     edi,edi
        mov     esi,350                ; the TX watchdog runs for six seconds
        mov     eax,15
        syscall
end if
        mov     r15d,5
        mov     ebx,4
.before_flap:
        call    ping
        cmp     eax,NET_PING_REPLY
        jne     fail
        dec     ebx
        jnz     .before_flap
        mov     r15d,6
        mov     ebx,NET_FLAG_LINK_DOWN
        call    await_link
        mov     r15d,7
        xor     ebx,ebx
        call    await_link
        mov     r15d,8
        mov     ebx,20
.wrap:
        call    ping
        cmp     eax,NET_PING_REPLY
        jne     fail
        dec     ebx
        jnz     .wrap
        mov     r15d,9
        call    info_read
; The ARP mapping is shared until carrier recovery invalidates it.
; Resolve initially and after the explicit link flap. The watchdog
; also cycles carrier on controllers that mark the link down on reset.
if MODEL_NIC = NET_CARD_AR81XX
EXPECTED_RX = 160 + 2 + 25              ; initial RX burst, ARP and echoes
else if MODEL_NIC = NET_CARD_RHINE | MODEL_NIC = NET_CARD_FORCEDETH
EXPECTED_RX = 2 + 25
else
EXPECTED_RX = 3 + 25
end if
        cmp     qword [info+NET_INFO_RX],EXPECTED_RX
        jne     fail
        xor     edi,edi
        jmp     exit

await_link:
        mov     r14d,240
.try:
        call    info_read
        mov     eax,dword [info+NET_INFO_FLAGS]
        and     eax,NET_FLAG_LINK_DOWN
        cmp     eax,ebx
        je      .ok
        call    wait_tick
        dec     r14d
        jnz     .try
        jmp     fail
.ok:
        ret

ping:
        mov     esi,0x0100090a
        mov     edi,SYSTEM_NET_PING
        call    system
        test    rax,rax
        jnz     fail
        mov     r13d,220
.wait:
        call    wait_tick
        mov     edi,SYSTEM_NET_RESULT
        call    system
        cmp     eax,NET_PING_PENDING
        jne     .finished
        dec     r13d
        jnz     .wait
        jmp     fail
.finished:
        ret

wait_tick:
        xor     edi,edi
        mov     esi,2
        mov     eax,15
        syscall
        ret

info_read:
        lea     rsi,[info]
        mov     edi,SYSTEM_NET_INFO
system:
        mov     eax,13
        syscall
        ret

fail:
        mov     edi,r15d
exit:
        xor     eax,eax
        syscall
        ud2

config dd 0x0200090a,0x00ffffff,0,0
