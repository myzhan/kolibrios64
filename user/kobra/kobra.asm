; SPDX-License-Identifier: GPL-3.0-or-later
use64
APP_BASE = 0x100400000
org APP_BASE
        db 'K64APP01'
        dd 24,start-APP_BASE
        dq 0
include '../common/console.inc'
include '../common/process.inc'
include '../common/events.inc'
include '../common/system.inc'
include '../common/shared-memory.inc'
include '../common/kobra.inc'
include '../common/screen.inc'

start:
        mov     edi,SYSTEM_WINDOW_VISIBLE
        xor     esi,esi
        mov     eax,SYS_SYSTEM
        syscall
        cld
        and     rsp,-16
        mov     edi,PROCESS_SELF
        mov     eax,SYS_PROCESS
        syscall
        mov     rbx,rax
        mov     edi,PROCESS_REGION_OPEN
        mov     rsi,KOBRA_KEY
        mov     edx,PROCESS_REGION_CREATE or PROCESS_REGION_WRITE
        mov     r10d,KOBRA_SIZE
        mov     eax,SYS_PROCESS
        syscall
        mov     edi,1
        test    rax,rax
        js      .exit
        mov     r12,rax
        mov     edi,PROCESS_REGION_OPEN
        mov     rsi,KOBRA_THREAD_KEY
        mov     edx,PROCESS_REGION_CREATE or PROCESS_REGION_WRITE
        mov     r10d,KOBRA_THREAD_BYTES
        mov     eax,SYS_PROCESS
        syscall
        mov     edi,1
        test    rax,rax
        js      .exit
        mov     r13,rax
        mov     edi,PROCESS_THREAD_SELF
        mov     eax,SYS_PROCESS
        syscall
        mov     rcx,rax
        mov     rdx,r12
        mov     rdi,r13
        mov     rsi,rbx
        call    broker
        xor     edi,edi
.exit:
        xor     eax,eax
        syscall

send_ipc:
        mov     r10,rdx
        mov     rdx,rsi
        mov     rsi,rdi
        mov     edi,6
        bt      rsi,PROCESS_THREAD_TAG
        jnc     .send
        mov     edi,PROCESS_THREAD_SEND
.send:
        mov     eax,SYS_PROCESS
        syscall
        ret
receive_ipc:
        mov     r9d,edx
        mov     r8,rsi
        mov     rsi,rdi
        mov     edx,128
        mov     edi,r9d
        mov     eax,SYS_PROCESS
        syscall
        mov     [r8],rdx
        ret
wait_ipc:
        mov     rsi,rdi
        mov     edi,EVENT_MESSAGE or EVENT_THREAD_MESSAGE
        mov     eax,SYS_WAIT_EVENT
        syscall
        ret
thread_owner:
        mov     rsi,rdi
        mov     edi,PROCESS_THREAD_OWNER
        mov     eax,SYS_PROCESS
        syscall
        ret
processes:
        mov     rsi,rdi
        mov     edx,SYSTEM_MAX_PROCESSES*SYSTEM_PROCESS_SIZE
        mov     edi,SYSTEM_PROCESSES
        mov     eax,SYS_SYSTEM
        syscall
        ret
kobra_bss = 0x100600000
include 'core.inc'
