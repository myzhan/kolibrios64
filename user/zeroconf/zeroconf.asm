; SPDX-License-Identifier: GPL-3.0-or-later
; Native port of KolibriOS programs/network/zeroconf/zeroconf.asm
; by hidnplayr and Derpenguin (C) KolibriOS team 2010-2016.
; One selected NIC. DHCP, lease renewal, fixed DNS and link-local ARP
; probing belong to the network stack, shared with boot and NetCfg.
use64
APP_BASE = 0x100400000
org APP_BASE
        db 'K64APP01'
        dd 24,start-APP_BASE
        dq 0

include '../common/window.inc'
include '../common/events.inc'
include '../common/system.inc'
include '../common/screen.inc'
include '../common/network.inc'
include '../common/notify.inc'
include '../common/shared-memory.inc'

SYS_PROCESS = 10
STOP = 1
RELOAD = 2
FIRST = 0
OFFLINE = 1
CONFIGURE = 2
WAIT_IP = 3
ONLINE = 4

virtual at 0x100600000
info rb NET_INFO_SIZE
last_mac rq 1
last_driver rd 1
conflicts rw 1
phase rd 1
end virtual

start:
        cld
        mov     rbx,rdi
        mov     edi,SYSTEM_WINDOW_VISIBLE
        xor     esi,esi
        mov     eax,SYS_SYSTEM
        syscall
        xor     ebp,ebp
        cmp     byte [rbx],0
        je      .create
        mov     eax,[rbx]
        or      eax,0x20202020
        cmp     eax,'stop'
        jne     .reload
        cmp     byte [rbx+4],0
        jne     quit
        mov     ebp,STOP
        jmp     .request
.reload:
        cmp     eax,'relo'
        jne     quit
        mov     ax,[rbx+4]
        or      ax,0x2020
        cmp     ax,'ad'
        jne     quit
        cmp     byte [rbx+6],0
        jne     quit
        mov     ebp,RELOAD
.request:
        mov     edx,PROCESS_NAMED_REGION_WRITE
        xor     r10d,r10d
        call    region
        test    rax,rax
        js      .absent
        cmp     rdx,4
        jb      quit
        lock or dword [rax],ebp
        jmp     quit
.absent:
        cmp     ebp,STOP
        je      quit
.create:
        ; Exclusive creation also prevents duplicate notifications. The
        ; named control word is released when the last mapping goes away.
        mov     edx,PROCESS_NAMED_REGION_CREATE or PROCESS_NAMED_REGION_WRITE
        mov     r10d,4
        call    region
        test    rax,rax
        js      quit
        mov     r15,rax
        cmp     ebp,RELOAD
        jne     mainloop
        mov     dword [phase],CONFIGURE
mainloop:
        xor     eax,eax
        xchg    dword [r15],eax
        test    eax,STOP
        jnz     quit
        test    eax,RELOAD
        jz      .read
        mov     dword [phase],CONFIGURE
.read:
        mov     edi,SYSTEM_NET_INFO
        lea     rsi,[info]
        mov     eax,SYS_SYSTEM
        syscall
        test    rax,rax
        js      sleep
        mov     eax,dword [info+NET_INFO_FLAGS]
        and     eax,NET_FLAG_READY or NET_FLAG_LINK_DOWN
        cmp     eax,NET_FLAG_READY
        jne     link_down

        ; A failover can change the MAC without a sampled link-down.
        mov     rax,qword [info+NET_INFO_MAC]
        shl     rax,16
        mov     ecx,dword [info+NET_INFO_DRIVER]
        mov     edx,[phase]
        cmp     edx,CONFIGURE
        jbe     .link_up
        cmp     rax,[last_mac]
        jne     .changed
        cmp     ecx,[last_driver]
        je      maintain_link
.changed:
        mov     edx,CONFIGURE
.link_up:
        mov     [last_mac],rax
        mov     [last_driver],ecx
        mov     ax,word [info+NET_INFO_CONFLICTS]
        mov     [conflicts],ax
        cmp     edx,FIRST
        je      .adopt
        ; Only a carrier return, a different adapter or an explicit
        ; reload reapplies NETWORK.INI. Don't disturb a lease at launch.
        mov     dword [phase],CONFIGURE
        mov     edi,SYSTEM_NET_RECONFIGURE
        mov     eax,SYS_SYSTEM
        syscall
        cmp     rax,-12
        je      sleep
        mov     dword [phase],WAIT_IP
        jmp     sleep
.adopt:
        mov     dword [phase],WAIT_IP
maintain_link:
        mov     ax,word [info+NET_INFO_CONFLICTS]
        cmp     ax,[conflicts]
        je      .address
        mov     [conflicts],ax
        lea     rsi,[str_conflict]
        call    notify
.address:
        cmp     dword [info+NET_INFO_IPV4],0
        je      .no_address
        cmp     dword [phase],ONLINE
        je      sleep
        mov     edi,SYSTEM_NET_DHCP_STATUS
        mov     eax,SYS_SYSTEM
        syscall
        cmp     eax,DHCP_DISCOVER
        je      sleep
        cmp     eax,DHCP_REQUEST
        je      sleep
        cmp     eax,DHCP_LINK_PROBE
        je      sleep
        mov     dword [phase],ONLINE
        lea     rsi,[str_connected]
        call    notify
        jmp     sleep
.no_address:
        mov     dword [phase],WAIT_IP
        jmp     sleep

link_down:
        mov     eax,OFFLINE
        xchg    eax,[phase]
        cmp     eax,ONLINE
        jne     sleep
        lea     rsi,[str_disconnected]
        call    notify
sleep:
        xor     edi,edi
        mov     esi,EVENT_TICKS_PER_SECOND/4
        mov     eax,SYS_WAIT_EVENT
        syscall
        jmp     mainloop

region:
        mov     edi,PROCESS_NAMED_REGION_OPEN
        lea     rsi,[service_name]
        mov     eax,SYS_PROCESS
        syscall
        ret
notify:
        mov     edi,SYSTEM_NOTICE_POST
        mov     eax,SYS_SYSTEM
        syscall
        ret
quit:
        xor     edi,edi
        mov     eax,SYS_EXIT
        syscall
        ud2

service_name db 'zeroconf.control',0
include 'messages.inc'
